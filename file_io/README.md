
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
