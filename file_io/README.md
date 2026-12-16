# File I/O

## Task 0: read_textfile

A function that reads a text file and prints a specified number of letters to the POSIX standard output.

## Task 1: create_file

A function that creates a file and writes text content into it.

The function creates files with permissions rw-------, truncates existing files, and returns 1 on success or -1 on failure. If the text content is NULL, an empty file is created.

## Task 2: append_text_to_file

A function that appends text to the end of an existing file.

The function returns 1 on success or -1 on failure. It does not create a file if it does not exist. If the text content is NULL, the function does not append anything.
