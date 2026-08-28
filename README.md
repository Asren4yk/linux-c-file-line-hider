# Linux C File Line Hider

A lightweight command-line utility written in C for Linux that hides and restores individual lines in text files without modifying the original file.

The program creates separate output files for hidden and restored content, making the original file safe from modification.

## Features

- Hide a specific line in a text file
- Restore a hidden line
- Preserve the original file
- Create separate `.hidden` and `.restored` output files
- Validate line numbers
- Handle file access and output errors
- Command-line interface
- Modular C source structure
- Makefile-based build system
- GCC compilation
- No external dependencies

## How It Works

When a line is hidden, the program creates a new file with the `.hidden` suffix.

The selected line is replaced with a `[HIDDEN]` marker while the original line is stored immediately after it.

Example:

Original file:

```text
Line 1
Line 2
Line 3
