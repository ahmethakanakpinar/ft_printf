*This project has been created as part of the 42 curriculum by aakpinar.*

# ft_printf

## Description

`ft_printf` is a re-implementation of the `printf()` function of the C standard
library, built as a static library: `libftprintf.a`.

The goal of the project is to learn how variadic functions work in C, and how
to produce formatted output using only the `write()` system call. The prototype
is the same as the one of `printf()`:

```c
int	ft_printf(const char *format, ...);
```

It returns the number of characters printed, or `-1` if an error occurs.

### Mandatory part

| Conversion | Prints |
|---|---|
| `%c` | a single character |
| `%s` | a string |
| `%p` | a `void *` pointer in hexadecimal, with the `0x` prefix |
| `%d`, `%i` | a signed integer in base 10 |
| `%u` | an unsigned integer in base 10 |
| `%x`, `%X` | an unsigned integer in base 16, lowercase / uppercase |
| `%%` | a percent sign |

### Bonus part

The minimum field width and the flags `-`, `0`, `.`, `#`, `+` and ` ` (space),
in any combination, with every conversion.

| Flag | Effect |
|---|---|
| width | minimum number of characters; the output is padded with spaces |
| `-` | left-justify the output inside the field |
| `0` | pad numbers with zeros instead of spaces |
| `.precision` | minimum number of digits for numbers, maximum number of characters for strings |
| `#` | write `0x` / `0X` before a non-zero `%x` / `%X` |
| `+` | always write a sign before a signed number |
| ` ` | write a space before a non-negative signed number |

The behaviour follows the GNU C library (Linux): for example, a NULL string
prints `(null)` and a NULL pointer prints `(nil)`.

## Instructions

Compile with `make` (the compiler is `cc`, with `-Wall -Wextra -Werror`):

```sh
make          # libftprintf.a, mandatory part
make bonus    # libftprintf.a, bonus part (flags, width and precision)
make clean    # remove the object files
make fclean   # remove the object files and the library
make re       # fclean, then make
```

Both versions build the same `libftprintf.a` with the same `ft_printf()`
prototype, so a program uses them in the same way:

```c
#include "ft_printf.h"

int	main(void)
{
	int	count;

	count = ft_printf("Hello %s! %d in hex is %x.\n", "world", 255, 255);
	ft_printf("%d characters were printed.\n", count);
	return (0);
}
```

```sh
make
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o main
./main
```

```
Hello world! 255 in hex is ff.
31 characters were printed.
```

After `make bonus`, the flags work too:
`ft_printf("[%5d] [%-5d] [%05d] [%.3s] [%#x] [%+d]\n", 42, 42, 42, "hello", 255, 42)`
prints `[   42] [42   ] [00042] [hel] [0xff] [+42]`.

## Algorithm and data structure

### Data structure

Everything one call needs is kept in a single structure, `t_print`, declared
on the stack of `ft_printf()`:

| Field | Meaning |
|---|---|
| `args` | the `va_list` of the variadic arguments |
| `count` | the number of characters written so far: the return value |
| `error` | set to 1 if `write()` fails or the format ends in the middle of a conversion |
| `minus`, `zero`, `hash`, `space`, `plus` | bonus: the flags of the current conversion (0 or 1) |
| `width` | bonus: the minimum field width |
| `precision` | bonus: the precision, or -1 when there is none |

Every function receives a pointer to this structure. This keeps the code
simple:

- all the functions can take their arguments from the same `va_list`: it is
  passed by pointer, which is portable (using a `va_list` again after passing
  it by value to a function that reads it is not);
- no function has to return or add up a number of characters: the count is
  updated in a single place;
- every function stays within the Norm's limit of four parameters.

### Algorithm

`ft_printf()` reads the format string once, from left to right:

1. An ordinary character is written as it is.
2. A `%` starts a conversion. In the bonus part, the flags, the width and the
   precision are first read into `t_print`. They are reset at every `%`, and a
   repeated flag only sets the same field again.
3. The conversion character selects the function that prints the next
   argument, taken with `va_arg()`.
4. An unknown conversion character is printed as it is, like `printf()` does.

All the output goes through one function, `ft_put_char()`, which calls
`write(1, &c, 1)`. On success it increments `count`; on failure it sets
`error`, and `ft_printf()` returns `-1`.

Numbers are printed by one recursive function: it first prints `n / base`,
then the last digit, `base[n % base]`. The base is given as a string
(`"0123456789"`, `"0123456789abcdef"` or `"0123456789ABCDEF"`), so the same
function prints `%d`, `%i`, `%u`, `%x`, `%X` and `%p`. `%d` and `%i` copy the
`int` into a `long` first, so that `INT_MIN` can be made positive without an
overflow.

In the bonus part, every number is printed in the same layout:

```
[spaces][prefix][zeros][digits][spaces]
```

- the prefix is the sign (`-`, `+` or a space) and/or the `0x` / `0X` marker;
- the number of zeros comes from the precision or, without a precision, from
  the `0` flag and the width;
- the rest of the width is filled with spaces, on the left, or on the right
  with the `-` flag.

Strings and characters follow the same idea, padded with spaces only.

### Why this design

- **No memory allocation.** The output is written directly, character by
  character, so nothing is allocated and nothing can leak. The subject asks not
  to implement the buffer of the original `printf()`, so writing directly is
  the natural choice; the cost is one `write()` call per character.
- **One pass, no intermediate string.** Nothing has to be built before it is
  printed: the padding is computed from the number of digits.
- **Easy to extend.** A new conversion, for example `%o` (octal), only needs
  one more `else if` in the function that dispatches the conversions, with the
  base `"01234567"`.
- **Separate bonus files.** As the subject requires, the bonus part lives in
  `*_bonus.c` files and `ft_printf_bonus.h`. Each bonus file mirrors a
  mandatory file, with the flag handling added, so both versions can be
  compared side by side.

## Resources

- `man 3 printf`: the reference behaviour of every conversion and flag
- `man 3 stdarg`: `va_start`, `va_arg`, `va_copy` and `va_end`
- [cppreference: printf, fprintf, sprintf, snprintf](https://en.cppreference.com/w/c/io/fprintf)
- [cppreference: Variadic functions](https://en.cppreference.com/w/c/variadic)
- [The GNU C Library: Formatted Output](https://www.gnu.org/software/libc/manual/html_node/Formatted-Output.html)
- [The GNU C Library: Variadic Functions](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html)

### AI usage

- I used AI for support while writing this README.
- For the bonus part, I researched with AI the topics I needed to learn in
  depth, down to their finest details and the theory behind them.
- I got help from AI to test the project.
