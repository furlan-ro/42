get_next_line — line-by-line file reading

Overview

`get_next_line()` reads a file descriptor one line at a time and returns the next available line on each call. The project is about buffered input, dynamic memory, and handling the end of file without losing data.

What this project covers

- Reading text from files or standard input in small chunks.
- Preserving leftover data between calls.
- Handling empty files, partial reads, and the final line without a trailing newline.

Build

```bash
make
```

Usage

Include `get_next_line.h` in your project and call `get_next_line(fd)` until it returns `NULL`. The implementation in this folder is set up to be reused in later 42 projects.

Notes

- Test with different buffer sizes if the subject requires it.
- Check the behaviour with more than one file descriptor when you implement the bonus version.
- Run memory checks to make sure each returned line is freed correctly by the caller.

Author: Rodrigo Furlan Silva
