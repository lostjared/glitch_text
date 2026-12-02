# glitch_text

Nine C++ command-line tools for text effects, conversion, and playback:

- `twist-app` continuously shuffles words and alternates uppercase and lowercase characters.
- `scramble` shuffles the interior letters of each word while preserving its first and last letters.
- `rev-text` reverses the entire input, including spaces, punctuation, and newlines.
- `switch-case` alternates uppercase and lowercase letters in one pass, preserving input order and whitespace.
- `to-hex` encodes input bytes as hexadecimal tokens or a C++ byte array.
- `unhex-text` decodes hexadecimal tokens back into text.
- `output-text` continuously repeats input with a configurable output delay.
- `skip-space` collapses runs of spaces, tabs, and line endings to a single space.
- `shuffle-text` shuffles the order of words once.

## Build

Requirements:

- CMake 3.13 or newer.
- A C++20 compiler and standard library with support for C++ ranges and `std::format` (`<format>`).
- A build tool supported by your CMake generator, such as Make, Ninja, or
  Visual Studio's MSBuild.

Run these commands from the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

`CMakeLists.txt` sets C++20 as required, disables compiler-specific language
extensions, and defines these executable targets:

| Target / executable | Source | Purpose |
| --- | --- | --- |
| `twist-app` | `twist-app.cpp` | Continuously shuffle words and alternate character case. |
| `scramble` | `scramble.cpp` | Shuffle each word's interior letters once. |
| `rev-text` | `rev.cpp` | Reverse the entire input once. |
| `switch-case` | `switch_case.cpp` | Alternate letter case once without shuffling. |
| `to-hex` | `tohex.cpp` | Encode bytes as hexadecimal tokens or a C++ array. |
| `unhex-text` | `unhex.cpp` | Decode whitespace-separated hexadecimal tokens. |
| `output-text` | `output-text.cpp` | Repeat the input continuously with a delay. |
| `skip-space` | `skip.cpp` | Collapse runs of spaces, tabs, and line endings. |
| `shuffle-text` | `shuffle.cpp` | Shuffle word order once. |

To build just one program, add `--target NAME` to the build command, using any
target from the table. For example:

```sh
cmake --build build --config Release --target to-hex
```

The examples below use a single-configuration
build, which places the executables in `build/`. With a multi-configuration
generator such as Visual Studio, use `build/Release/twist-app.exe`,
`build/Release/scramble.exe`, `build/Release/rev-text.exe`, and
`build/Release/switch-case.exe` instead.
`CMAKE_BUILD_TYPE` selects Release for
single-configuration generators; `--config Release` selects it for
multi-configuration generators.

To choose a compiler explicitly, use a fresh build directory, for example:

```sh
cmake -S . -B build-clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release
cmake --build build-clang --config Release
```

## Install and uninstall

Choose an install prefix when configuring, then build and install:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build --config Release
cmake --build build --config Release --target install
```

This installs all nine executables into the prefix's `bin` directory by default. Add that directory to your `PATH` to run the tools from
anywhere. Set `CMAKE_INSTALL_BINDIR` at configure time to change the binary
directory. On Windows, choose a writable prefix such as `C:/Tools/glitch_text`.
System-wide prefixes may require elevated permissions for installation and
uninstallation.

Uninstall using the same build directory:

```sh
cmake --build build --config Release --target uninstall
```

The uninstall target removes files recorded in `build/install_manifest.txt`,
leaves directories and unrelated files in place, and skips files already
removed. Keep the build directory and manifest until you uninstall. The manifest
records the most recent installation from that build directory. Both targets
support CMake's `DESTDIR` staging on Unix; use the same `DESTDIR` when uninstalling
a staged installation.

## Usage

All tools read standard input, rather than accepting filenames as arguments. Use
redirection (`< input.txt`) or a pipe to supply text and `> output.txt` to save
output. All tools except `skip-space` buffer the entire input and wait for
end-of-file before producing output. `skip-space` processes input as it arrives,
subject to normal output buffering.

`twist-app` and `output-text` repeat continuously; press **Ctrl+C** to stop them.
The other tools make one pass and exit. When entering text interactively, signal
end-of-file with **Ctrl+D** on Unix-like systems or **Ctrl+Z**, then **Enter**, in
a Windows console.

The shell examples use executables in `build/`. After installation, you can omit
`./build/` if the install directory is on your `PATH`.

### Alternating case and shuffled words

```text
twist-app --upper DELAY
twist-app --lower DELAY
```

| Argument | Meaning |
| --- | --- |
| `--upper` | Start the first shuffled pass with an uppercase character. |
| `--lower` | Start the first shuffled pass with a lowercase character. |
| `DELAY` | Nonnegative integer delay in microseconds after each output chunk of up to 16 bytes. Use `0` for no intentional delay. |

In a Unix-like shell:

```sh
printf '%s\n' 'Hello world from glitch text' | ./build/twist-app --upper 50000
./build/twist-app --lower 100000 < input.txt
```

In PowerShell (Visual Studio build):

```powershell
'Hello world from glitch text' | .\build\Release\twist-app.exe --upper 50000
Get-Content -Raw input.txt | .\build\Release\twist-app.exe --lower 100000
```

The program repeatedly shuffles the words and prints them with alternating
letter case. Press **Ctrl+C** to stop it.

- Each pass joins the shuffled words with spaces, including a trailing space.
- Case alternates only after alphabetic characters; spaces and digits do not
  advance the pattern. For example, a pass ordered as `hello world` with
  `--upper` produces `HeLlO wOrLd `.
- The starting case flips after every pass.
- Output continues without added newlines, so the terminal wraps the stream.

### Scrambled letters

`scramble` takes no arguments and prints one pass, preserving word order:

```sh
printf '%s\n' 'Hello world from glitch text' | ./build/scramble
./build/scramble < input.txt
```

In PowerShell (Visual Studio build):

```powershell
'Hello world from glitch text' | .\build\Release\scramble.exe
Get-Content -Raw input.txt | .\build\Release\scramble.exe
```

Words are runs of letters and digits. Words shorter than four characters are
unchanged. For longer words, only the interior characters are shuffled; word
length and the first and last characters are preserved. A shuffle can leave a
word unchanged. Output includes a space after each word and a final newline.

### Reversed text (`rev-text`)

The program in `rev.cpp` is built as `rev-text`. It takes no arguments and reads
text from standard input, rather than accepting a filename as an argument:

```sh
cmake --build build --config Release --target rev-text
printf '%s' 'Hello world!' | ./build/rev-text
# Output: !dlrow olleH
./build/rev-text < input.txt > reversed.txt
```

In PowerShell (Visual Studio build):

```powershell
'Hello world!' | .\build\Release\rev-text.exe
Get-Content -Raw input.txt | .\build\Release\rev-text.exe
```

`rev-text` reverses the entire input once, then exits. It preserves all input
bytes, including numbers, punctuation, and whitespace, but reverses their order.
For multiple lines, this reverses both the order of the lines and the contents
of each line. A trailing input newline moves to the beginning of the output;
no newline is added. The Unix example uses `printf '%s'` to avoid a trailing
input newline; PowerShell's string pipeline adds a line ending.

The reversal operates on bytes, so use ASCII text: UTF-8 characters can be
broken by reversing their bytes. The executable name `rev-text` also distinguishes
it from the Unix `rev` utility, which reverses each line separately.

### Alternating case once (`switch-case`)

`switch-case` takes exactly one argument: `--upper` to start with uppercase or
`--lower` to start with lowercase. It reads standard input, alternates character
case once, then exits:

```sh
cmake --build build --config Release --target switch-case
printf '%s' 'Hello world!' | ./build/switch-case --upper
# Output: HeLlO wOrLd!
printf '%s' 'Hello world!' | ./build/switch-case --lower
# Output: hElLo WoRlD!
./build/switch-case --upper < input.txt > alternating.txt
```

In PowerShell (Visual Studio build):

```powershell
'Hello world!' | .\build\Release\switch-case.exe --upper
Get-Content -Raw input.txt | .\build\Release\switch-case.exe --lower
```

The program preserves character order, spaces, punctuation, numbers, and newlines.
Only alphabetic characters advance the case alternation; spaces, punctuation,
numbers, and line breaks leave the pattern unchanged. The pattern continues
across line breaks. It adds no newline. Missing, extra, or
unrecognized arguments print usage information to standard error and exit with
a failure status.

### Hexadecimal encoding (`to-hex`)

```text
to-hex [--cpp]
```

With no arguments, `to-hex` prints each input byte as an uppercase hexadecimal
token prefixed by `0x`, followed by a space. It adds no newline:

```sh
printf '%s' 'Hi!' | ./build/to-hex
# Output: 0x48 0x69 0x21 (with a trailing space)
./build/to-hex < input.txt > encoded.txt
```

Use `--cpp` to generate a `std::array<unsigned char, N>` declaration named `arr`,
including an extra terminating zero byte and a final newline:

```sh
printf '%s' 'Hi!' | ./build/to-hex --cpp
# Output: std::array<unsigned char, 4> arr {0x48,0x69,0x21,0x0};
```

Include `<array>` in the C++ file where you use the generated declaration. The
array size counts input bytes plus the terminator, rather than Unicode characters.

### Hexadecimal decoding (`unhex-text`)

`unhex-text` takes no arguments. Supply whitespace-separated hexadecimal tokens
with a `0x` or `0X` prefix:

```sh
printf '%s' '0x48 0x69 0x21' | ./build/unhex-text
# Output: Hi! (followed by a newline)
./build/unhex-text < encoded.txt > decoded.txt
printf '%s' 'Hello world!' | ./build/to-hex | ./build/unhex-text
```

Each token should represent a single byte (`0x00` through `0xFF`). Tokens without
an expected prefix are skipped; malformed hexadecimal values can print errors
to standard error. The decoder always adds a final newline, so a round trip
through `to-hex` and `unhex-text` adds one newline to the original input.
Use the default `to-hex` output for decoding: `unhex-text` does not parse the
commas, braces, or declaration produced by `to-hex --cpp`.

### Repeating text (`output-text`)

```text
output-text DELAY
```

`DELAY` is a nonnegative integer in microseconds. After reading all input,
`output-text` repeatedly writes it unchanged in chunks of up to 16 bytes,
flushing each chunk and sleeping for the requested delay after each chunk.
Use `0` for no intentional delay; `50000` is 50 milliseconds per chunk.

```sh
printf '%s\n' 'Hello world!' | ./build/output-text 50000
./build/output-text 100000 < input.txt
```

Press **Ctrl+C** to stop playback. No separators or newlines are added between
repetitions; include a newline in the input if you want each repetition on its
own line. Even with empty input, the program keeps running until interrupted.
Missing, extra, negative, or invalid delay arguments cause a failure exit.

### Collapsing whitespace (`skip-space`)

`skip-space` takes no arguments. It replaces each consecutive run of spaces,
tabs, carriage returns, and newlines with one ordinary space:

```sh
printf 'Hello   world!\n\tNext line.\n' | ./build/skip-space
# Output: Hello world! Next line. (with a trailing space)
./build/skip-space < input.txt > compact.txt
```

Letters, digits, and punctuation are preserved. Leading and trailing whitespace
runs become leading and trailing spaces; they are not trimmed. Other whitespace
bytes, such as vertical tabs and form feeds, pass through unchanged. The tool
adds no newline and does not buffer the entire input in memory.

### Shuffling words once (`shuffle-text`)

`shuffle-text` takes no arguments. It reads all input, splits it into runs of
letters and digits, and randomly shuffles those words once:

```sh
printf '%s' 'one two three 123' | ./build/shuffle-text
# Possible output: three 123 one two (with a trailing space and newline)
./build/shuffle-text < input.txt > shuffled.txt
```

Characters within each word stay in order. Punctuation and original whitespace
are discarded, each output word is followed by a space, and nonempty input
produces a final newline. A shuffle may leave the original order unchanged.

### Combining scrambling and alternating case

With `scramble` and `twist-app` on your `PATH`, pipe a file through both tools:

```sh
cat file.txt | scramble | twist-app --upper 1000
```

`twist-app` avoids conflicting with the shell keyword `case`.

`scramble` shuffles each word's interior letters once, then `twist-app` continuously
shuffles the resulting words and alternates their case, starting with uppercase.
The delay is 1,000 microseconds (1 millisecond) after each output chunk of up to
16 bytes. Press **Ctrl+C** to stop.

To use the executables directly from a single-configuration build:

```sh
cat file.txt | ./build/scramble | ./build/twist-app --upper 1000
```

### More pipelines

These combinations make one pass and exit:

```sh
# Shuffle words, then alternate letter case.
./build/shuffle-text < input.txt | ./build/switch-case --upper

# Collapse whitespace, then encode the result as hex tokens.
./build/skip-space < input.txt | ./build/to-hex > compact.hex
```

Keep a continuously repeating tool at the end of a pipeline. Tools that wait
for end-of-file cannot process an upstream `twist-app` or `output-text` stream
until that stream ends.

## Input handling

- `twist-app`, `scramble`, and `shuffle-text` treat runs of letters and digits
  as words. Punctuation and whitespace separate words and are omitted.
- `twist-app` exits without output when it finds no words. `scramble` always
  prints a final newline, even for empty input. `shuffle-text` emits nothing for
  empty input, but emits a newline for nonempty input containing no words.
- `rev-text` reverses every input byte. `switch-case` preserves byte order and
  whitespace while alternating case only on letters.
- Word splitting and case conversion use byte-based C/C++ character operations.
  Use ASCII text for these effects; they are not Unicode-aware. Reversing UTF-8
  bytes can break characters.
- `to-hex` encodes bytes, including whitespace and non-ASCII data. With empty
  input it emits nothing in default mode, or a one-element zero-terminated array
  with `--cpp`. `unhex-text` always appends a newline, even for empty input.
- `output-text` repeats input bytes unchanged and runs even for empty input.
  `skip-space` emits nothing for empty input.

## Clean

```sh
cmake --build build --target clean
```

This removes compiled build outputs while keeping the CMake configuration.

## License

[BSD 2-Clause](LICENSE), copyright (c) 2026 Jared Bruni.
