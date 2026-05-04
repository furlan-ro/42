push_swap — stack sorting challenge

Overview

`push_swap` takes a list of integers and prints the stack operations needed to sort them. The project is mainly about choosing a sorting strategy that stays efficient while using only the allowed moves.

Project structure

- `commands/` contains the operations that manipulate the stacks.
- `srcs/` contains the parsing and sorting logic.
- `libft/` and `ft_printf/` are local support libraries used by the project.

Build

```bash
make
```

Usage

```bash
./push_swap 3 2 1 42
```

The program prints the sequence of operations required to sort the values.

Notes

- Validate the input handling carefully, especially duplicates and invalid numbers.
- Show the strategy used in the README if you want to document the sorting approach clearly.
- Keep a few small examples in the README so the output is easy to check by hand.

Author: Rodrigo Furlan Silva
