ft_printf — formatted output

Overview

`ft_printf` is a simplified version of `printf(3)` that prints formatted output from a format string and a variadic argument list. The project focuses on parsing, type handling, and writing output with consistent behaviour across the supported conversions.

Supported areas

- Character, string, signed integer, unsigned integer, pointer, and hexadecimal output.
- Format parsing for the specifiers required by the subject.
- Careful handling of null pointers, large values, and empty output cases.

Build

```bash
make
```

Usage

Link the library into another project and call `ft_printf()` the same way you would use `printf()`, but only with the conversions implemented in this version.

Notes

- Keep the output count aligned with the characters written to standard output.
- Check each conversion separately with small test cases before combining flags and widths.
- Reuse the project for later exercises that need formatted logging.

Author: Rodrigo Furlan Silva
