*This project has been created as part of the 42 curriculum by jialum.*

# ft_printf

## Description

`ft_printf` is a recreation of the C library function `printf()`, built as the static library `libftprintf.a`. The goal is to learn how variadic functions work.

```c
int	ft_printf(const char *str, ...);
```

It prints to standard output and returns the number of characters printed.

| Conversion | Output |
|---|---|
| `%c` | a single character |
| `%s` | a string. (`(null)` if NULL) |
| `%p` | a pointer address in hexadecimal. (`(nil)` if NULL) |
| `%d`, `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x`, `%X` | lowercase or uppercase hexadecimal |
| `%%` | a percent sign |

## Instructions

Build the library:

```bash
make
```

Other rules: `make clean`, `make fclean`, `make re`.

Include the header and link the library:

```c
#include "ft_printf.h"
```

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a
```

## Algorithm and data structure

`ft_printf` reads the format string one character at a time. A normal character is printed directly. After a `%`, the next character is passed to `ft_convert`, which fetches the matching argument with `va_arg` and calls the helper for that type. Every helper returns the number of characters it printed, and `ft_printf` adds these up. If a helper returns a negative result, a `write` has failed, so `ft_printf` stops and returns `-1`.

Numbers are printed recursively: the function calls itself with the number divided by the base, then prints the remainder. This outputs the digits in the right order without a temporary buffer or `malloc`. Hexadecimal digits are looked up in a string, so the same function handles lowercase and uppercase.

The only special data structure is `va_list`, which keeps track of the position in the variable arguments. A pointer to it is passed to `ft_convert` so both functions share that position. No other structure is needed because each conversion is printed as soon as it is read.

This design is easy to extend: a new conversion needs one helper and one condition in `ft_convert`.

## Resources

- `man 3 printf`
- `man 3 stdarg`
- [Variadic functions (cppreference)](https://en.cppreference.com/w/c/variadic)
- [GNU Make manual](https://www.gnu.org/software/make/manual/)

### AI usage

Claude (an AI assistant) was used:

- as a tutor to explain variadic functions, hexadecimal and pointers
- to give hints, code skeletons and some direct answers for the print helpers, `ft_convert` and `ft_printf`
- to help read compile errors
- to write the Makefile and the draft of this README
