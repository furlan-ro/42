minishell — custom shell

Overview

`minishell` is a simplified shell that parses commands, runs builtins, handles redirections, and connects commands with pipes. The project is mostly about getting parsing and process control right.

Build

```bash
make
```

Usage

```bash
./minishell
```

Once it starts, try simple commands, pipes, redirections, and environment variable expansion.

Notes

- List the supported builtins directly in the README.
- Explain how signals are handled during interactive use.
- Add a couple of concrete command examples so the behaviour is easy to verify.

Author: Rodrigo Furlan Silva
