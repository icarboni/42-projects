# 42 projects

My projects from [42](https://42.fr), a tuition-free programming school where you learn by building projects and reviewing each other's code instead of taking classes.

## Projects

| Project | Language | What it is |
| --- | --- | --- |
| [piscine](piscine) | C, Shell | Exercises from the entry bootcamp (shell and C modules 00 to 07) plus its group projects: printing rectangles, solving a 4x4 grid puzzle, writing numbers as words, and finding the biggest square on a map (BSQ). |
| [libft](libft) | C | A small C library that rewrites common standard functions for strings, memory and characters, with linked-list helpers. |
| [ft_printf](ft_printf) | C | A version of `printf` that handles `%c %s %p %d %i %u %x %X %%`. |
| [get_next_line](get_next_line) | C | A function that returns a file one line at a time. The bonus version reads several files at once. |
| [so_long](so_long) | C | A small 2D game built with the MiniLibX graphics library: collect every item, then reach the exit. It checks that the map is valid and can be finished. |
| [pipex](pipex) | C | Runs two commands joined by a pipe, like `< infile cmd1 \| cmd2 > outfile` in a shell. |
| [push_swap](push_swap) | C | Sorts numbers using two stacks and a limited set of moves, with a radix sort for larger inputs. |
| [philosophers](philosophers) | C | The dining philosophers problem, solved with threads and mutexes. |
| [minishell](minishell) | C | A small Unix shell with pipes, redirections, heredocs, environment variables and built-in commands such as `cd`, `export` and `exit`. Made with Luis Guisado. |
| [cpp](cpp) | C++ | Exercises on C++ basics (modules 00 to 04): classes, memory, operator overloading, inheritance and polymorphism. |
| [net_practice](net_practice) | JSON | Saved answers to 10 levels of an exercise on IP addresses, subnet masks and routing. |
| [bootcamp-pokeapi](bootcamp-pokeapi) | TypeScript | **Unfinished.** A Next.js app meant to generate Pokémon images from a type and an animal. The login and most of its checklist are not complete. |
| [tools/ex-compile](tools/ex-compile) | Shell | A script that compiles and runs a set of numbered exercises, then checks their code style. |
| [tools/42header](tools/42header) | Shell | A script that installs the Vim plugin that adds the 42 file header. It overwrites `~/.zshrc`, so read it before running it. |

## Building a C project

You need `make` and a C compiler. Each project has its own Makefile, for example:

```bash
cd push_swap
make
./push_swap 3 1 2
```

- `libft` and `ft_printf` build a library (`.a` file), not a program.
- `philosophers` builds from `philosophers/philo`.
- `get_next_line` has no Makefile: compile its files together with your own program.
- `so_long` needs macOS, and the graphics library it includes is built for Intel Macs, so it does not link on Apple silicon.
- `minishell` needs the GNU `readline` library, and recent versions of clang stop on warnings in its code.

## History

Each folder was a separate repository. They were merged here with their full commit history, so the original commits, authors and dates are all kept.
