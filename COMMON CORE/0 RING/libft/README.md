libft — custom C utility library

Overview

`libft` is the first reusable C library from the 42 core. It rebuilds a set of standard helpers for strings, memory, and character handling so they can be reused in later projects.

What is included

- Character checks such as `ft_isalpha`, `ft_isdigit`, and `ft_isalnum`.
- String helpers such as `ft_strlen`, `ft_strncmp`, `ft_strdup`, and `ft_split`.
- Memory helpers such as `ft_memset`, `ft_memcpy`, `ft_memmove`, and `ft_calloc`.
- Small output helpers such as `ft_putchar_fd`, `ft_putstr_fd`, and `ft_putendl_fd`.

Build

```bash
make
```

This creates `libft.a` in the project folder.

Usage

Link the library into another project and include `libft.h` where the functions are needed. The implementation is meant to stay simple and predictable so it can be dropped into future 42 exercises.

Notes

- Keep the code within the subject rules and Norminette limits.
- Check memory handling carefully, especially in allocation and string-splitting functions.
- Use `make clean`, `make fclean`, and `make re` as needed during development.

Author: Rodrigo Furlan Silva
