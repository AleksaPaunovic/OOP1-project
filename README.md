# OOP1-project
# Command Line Interpreter (C++)

A simplified command line interpreter written in C++, built as a university project for the Object-Oriented Programming 1 course at the School of Electrical Engineering, University of Belgrade (ETF). It reads commands from the console, executes them, and supports redirection, pipes, and batch processing, similar to a real OS shell.

## Features

- Interactive prompt (default `$`, customizable with the `prompt` command)
- Redirection of input (`<`) and output (`>` to overwrite, `>>` to append)
- Pipes (`|`) that connect the output of one command to the input of the next
- Batch execution of command files
- Lexical, syntax, and semantic error reporting, including the position of invalid characters
- Designed for extension with new commands and options

## Supported commands

| Command | Description |
|---|---|
| `echo` | Passes its input to its output unchanged |
| `prompt` | Changes the command prompt |
| `time` | Prints the current time |
| `date` | Prints the current date |
| `touch` | Creates an empty file |
| `truncate` | Clears the contents of a file |
| `rm` | Deletes a file |
| `wc -w / -c` | Counts words or characters |
| `tr` | Replaces or removes occurrences of a string |
| `head -nN` | Prints the first N lines |
| `batch` | Runs commands from a file |

## Examples

```
$ wc -w "Lorem ipsum dolor sit amet"
5

$ time | tr -":" "." | wc -c > time.txt
```

## Design

- **Commands** form a class hierarchy with a common `Command` interface (`execute()`). `OutputCommand` adds an output stream; `FileCommand` covers file operations (`touch`, `truncate`, `rm`, `batch`); `DateTimeCommand` is the base for `date` and `time`; `TextCommand` is the base for commands that process text (`echo`, `wc`, `tr`, `head`).
- **Arguments** are abstracted behind an `Argument` class with `getText()`, so a command doesn't care where its input comes from. Implementations: `LiteralArgument` (quoted text), `FileArgument` (a file), `ConsoleArgument` (keyboard until EOF), and `StringstreamArgument` (the output of the previous command in a pipe).
- **Parser** tokenizes the line, splits it on `|`, resolves `<`, `>`, and `>>` redirections, and creates the matching command objects. Syntax, semantic, and unknown-command errors are reported through `ProgramException`.
- **Batch** execution reuses the same `Parser`, so a batch file behaves like console input.
- **Reader** abstracts line input (`ConsoleReader`, `FileReader`) and limits a line to 512 characters.

## Build and run

Requires a C++17 compiler (the code uses `<filesystem>`).

```
g++ -std=c++17 -o cli *.cpp
./cli
```

Alternatively, open the project in Visual Studio or CLion and run it. Exit the program with EOF (Ctrl+Z, then Enter, on Windows, or Ctrl+D on Linux).
