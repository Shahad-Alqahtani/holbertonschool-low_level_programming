
# File I/O

## Task 0: Tread lightly, she is near

Implemented read_textfile() to read a text file and print its contents
to POSIX standard output using open(), read(), write(), and close().

The function returns the actual number of bytes successfully read
and printed, or 0 if an error occurs.

## Task 1: Under the snow

Implemented create_file() to create a file and write text content
using open(), write(), and close().

The function creates files with permissions rw------- (0600),
truncates existing files, and supports NULL text content.
It returns 1 on success and -1 on failure.

## Task 2: Speak gently, she can hear

Implemented append_text_to_file() to append text to an existing file
using open(), write(), and close().

The function does not create a missing file and supports NULL text
content. It returns 1 on success and -1 on failure.

## Task 3: cp

Implemented a program that copies the contents of one file to another
using open(), read(), write(), and close().

The program reads 1024 bytes at a time and handles the required
error codes for arguments, reading, writing, and closing.
Created files use permissions 0664.
