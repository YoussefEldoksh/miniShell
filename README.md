# MiniShell - A Lightweight Unix Shell Implementation

A custom shell implementation written in C++ that supports basic Unix command execution with pipes, I/O redirection, and background process management. This project is designed for educational purposes to understand shell internals.

## Table of Contents

- [Features](#features)
- [Project Structure](#project-structure)
- [Building](#building)
- [Usage](#usage)
- [Supported Commands & Features](#supported-commands--features)
- [Testing](#testing)
- [Examples](#examples)

---

## Features

✅ **Command Execution** - Execute Unix commands and programs  
✅ **Piping** - Chain multiple commands with pipes (`|`)  
✅ **I/O Redirection** - Redirect output (`>`), append to files (`>>`), redirect input (`<`)  
✅ **Error Redirection** - Redirect stderr (error output)  
✅ **Background Processes** - Run commands in the background with `&`  
✅ **Command Tokenization** - Parse and tokenize user input  
✅ **Interactive Prompt** - User-friendly shell prompt (`myshell>`)  

---

## Project Structure

```
minishell/
├── command.cc            # Command execution logic
├── command.h             # Command struct definitions
├── tokenizer.cc          # Input tokenization implementation
├── tokenizer.h           # Tokenizer interface
├── Makefile             # Build configuration
├── myshell              # Compiled executable (generated after build)
├── log.txt              # Application logs
├── README.md            # This file
├── run_all_and_sum.sh   # Test runner script
└── testcases/           # Test suite
    ├── basic_ls_al.sh
    ├── echo_hello_os_lab.sh
    ├── redirect_create_output1.sh
    ├── cat_input_output1.sh
    ├── append_and_grep_line.sh
    ├── count_ls_wc.sh
    ├── background_sleep2.sh
    ├── cd_up_message.sh
    ├── stderr_redirection.sh
    ├── pwd_test.sh
    └── log_file_linecount.sh
```

### Key Components

**command.h / command.cc**
- `SimpleCommand` struct: Represents a single command with its arguments
- `Command` struct: Represents a complete command with pipes, redirections, and background flag
- Handles command parsing, printing, and execution
- Manages file descriptors for I/O redirection

**tokenizer.h / tokenizer.cc**
- `Token` struct: Represents a parsed token with type and value
- `TokenType` enum: Defines token types (COMMAND, ARGUMENT, REDIRECT, PIPE, etc.)
- `tokenize()` function: Converts user input into a token stream

---

## Building

### Prerequisites
- g++ compiler
- Linux environment
- Standard Unix development tools

### Compile

```bash
cd /home/doksh/minishell
make
```

This will compile `command.cc` and `tokenizer.cc` into an executable called `myshell`.

### Clean Build

```bash
make clean
```

Removes the compiled `myshell` executable and object files.

---

## Usage

### Start the Shell

```bash
./myshell
```

You'll see a prompt:
```
myshell>
```

### Run Commands

Type any Unix command and press Enter:

```bash
myshell> ls -la
myshell> pwd
myshell> echo "Hello, World!"
myshell> exit
```

### Exit the Shell

```bash
myshell> exit
```

---

## Supported Commands & Features

### Basic Command Execution

Execute any command available in your system:

```bash
myshell> ls
myshell> pwd
myshell> whoami
myshell> date
```

### Output Redirection

Redirect command output to a file (overwrites existing file):

```bash
myshell> ls -al > output.txt
myshell> echo "Hello" > file.txt
```

### Append Output

Append command output to a file (keeps existing content):

```bash
myshell> ls -al >> output.txt
myshell> echo "World" >> file.txt
```

### Input Redirection

Read input from a file:

```bash
myshell> cat < input.txt
myshell> sort < data.txt
```

### Piping

Chain multiple commands together:

```bash
myshell> ls -al | grep myshell
myshell> cat file.txt | wc -l
myshell> ls | head -5
myshell> ps aux | grep bash
```

Multiple pipes:

```bash
myshell> cat file.txt | grep pattern | wc -l
myshell> ls -la | grep "\.cc" | wc -l
```

### Background Processes

Run commands in the background with `&`:

```bash
myshell> sleep 10 &
myshell> find / > results.txt &
```

The shell returns to the prompt immediately while the process runs in the background.

### Error Redirection

Redirect error output (stderr):

```bash
myshell> command_that_fails 2> error.log
myshell> ls nonexistent 2> errors.txt
```

### Combined Redirection

Redirect both stdout and stderr:

```bash
myshell> command > output.txt 2> errors.txt
myshell> ls -la > results.txt 2>&1
```

---

## Testing

### Run Individual Tests

Each test file in `testcases/` can be run independently:

```bash
cd testcases
bash basic_ls_al.sh
bash echo_hello_os_lab.sh
bash redirect_create_output1.sh
```

Each test returns a score:
- **2** = Test passed
- **0** = Test failed

### Run All Tests

Execute the complete test suite:

```bash
./run_all_and_sum.sh
```

This runs all tests in the correct order (respecting dependencies) and displays a total score.

### Available Tests

| Test | Purpose | Score |
|------|---------|-------|
| `basic_ls_al.sh` | Verify shell runs and `ls -al` works | 2 |
| `echo_hello_os_lab.sh` | Test echo command | 2 |
| `redirect_create_output1.sh` | Test output redirection (`>`) | 2 |
| `cat_input_output1.sh` | Test input from redirected file | 2 |
| `append_and_grep_line.sh` | Test append redirection (`>>`) and grep | 2 |
| `count_ls_wc.sh` | Test piping with `wc` | 2 |
| `background_sleep2.sh` | Test background processes (`&`) | 2 |
| `cd_up_message.sh` | Test `cd` command and messaging | 2 |
| `stderr_redirection.sh` | Test stderr redirection | 2 |
| `pwd_test.sh` | Test `pwd` command | 2 |
| `log_file_linecount.sh` | Test logging and line counting | 2 |

**Maximum Score: 22 points**

### Example Test Output

```bash
$ ./run_all_and_sum.sh
basic_ls_al.sh -> 2
echo_hello_os_lab.sh -> 2
redirect_create_output1.sh -> 2
cat_input_output1.sh -> 2
append_and_grep_line.sh -> 2
count_ls_wc.sh -> 2
background_sleep2.sh -> 2
cd_up_message.sh -> 2
stderr_redirection.sh -> 2
pwd_test.sh -> 2
log_file_linecount.sh -> 2
TOTAL=22
```

---

## Examples

### Example 1: List Files and Find a Specific File

```bash
myshell> ls -la | grep "\.cc"
-rw-r--r-- 1 user group  2048 Jan 15 10:30 command.cc
-rw-r--r-- 1 user group  1024 Jan 15 10:30 tokenizer.cc
```

### Example 2: Save Command Output to a File

```bash
myshell> ls -la > directory_listing.txt
myshell> cat directory_listing.txt | head -5
total 48
drwxr-xr-x 3 user group 4096 Jan 15 10:30 .
drwxr-xr-x 5 user group 4096 Jan 15 10:20 ..
```

### Example 3: Count Lines in Multiple Files

```bash
myshell> cat command.cc | wc -l
562
myshell> cat tokenizer.cc | wc -l
150
```

### Example 4: Background Processing and Logging

```bash
myshell> ls -la > output.txt &
myshell> sleep 2
myshell> cat output.txt | grep myshell
-rwxr-xr-x 1 user group 8192 Jan 15 10:35 myshell
```

### Example 5: Complex Pipeline

```bash
myshell> cat /etc/passwd | grep bash | wc -l
2
myshell> ps aux | grep myshell | grep -v grep
user   12345  0.0  0.1  ...  ./myshell
```

---

## Implementation Details

### Tokenization Process

The tokenizer converts user input into a stream of tokens:
- **TOKEN_COMMAND** - Command name
- **TOKEN_ARGUMENT** - Command argument
- **TOKEN_REDIRECT** - Output redirection (`>`)
- **TOKEN_APPEND** - Append to file (`>>`)
- **TOKEN_INPUT** - Input redirection (`<`)
- **TOKEN_PIPE** - Pipe operator (`|`)
- **TOKEN_BACKGROUND** - Background process (`&`)
- **TOKEN_EOF** - End of input

### Command Execution

1. User input is tokenized
2. Tokens are parsed into Command and SimpleCommand structures
3. Commands are executed in sequence or in parallel (with pipes)
4. I/O redirection and background flags are applied

### Process Management

- Uses `fork()` and `exec()` for process creation
- Uses `waitpid()` for process synchronization
- Handles background processes with non-blocking waits

---

## Troubleshooting

### Command Not Found

Ensure the command exists on your system and is in your PATH:
```bash
myshell> which command_name
```

### Permission Denied

Make sure you have execute permissions:
```bash
myshell> ls -la script.sh
# If not executable, exit and run: chmod +x script.sh
```

### Build Failures

Clean and rebuild:
```bash
make clean
make
```

### Tests Failing

Check that `myshell` is compiled and in the repository root:
```bash
ls -la myshell
```

---

## Known Limitations

- Limited glob expansion support
- No history or autocomplete
- No job control beyond basic background processes
- Simple error handling

---

## License

This project is provided as-is for educational purposes.

---

## Author

Youssef Eldoksh

---

## Changelog

**Version 1.0** - Initial release with core shell functionality

