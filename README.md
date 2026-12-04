*This project has been created as part of the 42 curriculum by meivanov.*

# ft_printf

## Description

**ft_printf** is a re-implementation of the C function `printf()`, built as a static library (`libftprintf.a`). The goal is to learn how **variadic functions** work in C and how to structure code so that it is readable and easy to extend.

```c
int	ft_printf(const char *format, ...);
```

It writes to standard output and returns the number of characters printed. It does not reproduce the buffer management of the real `printf()`: output goes straight to `write()`.

### Conversions and value ranges

Ranges are for 64-bit Linux (32-bit `int`, 64-bit `long` and pointers).

| Specifier | Argument read as | Range | Output |
|-----------|------------------|-------|--------|
| `%c` | `int`, written as `unsigned char` | 0 to 255 | one byte |
| `%s` | `char *` | null-terminated string | the string, or `(null)` |
| `%p` | `void *` | `0x0` to `0xffffffffffffffff` | `0x` + lowercase hex, or `(nil)` |
| `%d`, `%i` | `int` | -2147483648 to 2147483647 | signed decimal |
| `%u` | `unsigned int` | 0 to 4294967295 | unsigned decimal |
| `%x` | `unsigned int` | 0 to `ffffffff` | lowercase hex |
| `%X` | `unsigned int` | 0 to `FFFFFFFF` | uppercase hex |
| `%%` | none | n/a | `%` |

## Instructions

```bash
make        # build libftprintf.a
make clean  # remove object files
make fclean # remove object files and libftprintf.a
make re     # fclean + make
```

### Testing with `main.c`

The code in `main.c` is commented out. Remove the opening `/*` and closing `*/` around it (keep the 42 header), then run:

```bash
make
cc -Wall -Werror -Wextra -Wno-format-zero-length -Wno-format-overflow main.c -L. -lftprintf -o test
./test
```

The two `-Wno-...` flags are needed only for the test file: it deliberately passes an empty format and a `NULL` string to the real `printf()`, which `-Werror` would otherwise reject. The library itself builds with `-Wall -Wextra -Werror`.

`main.c` prints the result of `printf()` and `ft_printf()` side by side, with both return values.

### Closed output test

The last test checks what happens when `write()` fails. Run the program with standard output closed:

```bash
./test >&-
```

`>&-` is shell syntax that closes file descriptor 1 for this run. The earlier tests produce no visible output. The last test reports on standard error (`stderr`), which is still open:

```
---------- closed output ----------
Return Original : -1
Return ft_printf: -1
```

### Expected results

| Test | Run with | Both return |
|------|----------|-------------|
| Empty format | `./test` | `0` |
| Closed output | `./test >&-` | `-1` |
| Closed output | `./test` | `17` (the text prints normally) |

## Algorithm and data structures

### Algorithm

`ft_printf` makes a single linear pass over the format string:

1. Return `-1` if `format` is `NULL`; otherwise start the `va_list`.
2. Write regular characters one by one.
3. On `%` followed by a character, `ft_format` dispatches to the matching helper, which reads its argument with `va_arg`.
4. Add each helper's return value to the counter.
5. Call `va_end` and return the counter.

No custom data structure is needed: the `va_list` and a counter are the only state. The `va_list` is passed to `ft_format` by address, so every conversion advances the same list. There is no `malloc` and there are no global variables.

Numbers are printed recursively: the value is divided by the base until one digit remains, and digits are written as the calls return.

### The `is_signed_flag` in `ft_putnbr_base`

One function prints signed decimals, unsigned decimals, hexadecimals and pointers. It takes an `unsigned long n`, which is wide enough for every case, plus `int is_signed_flag` to say how to interpret it.

- **Wrap:** for `%d` and `%i`, a negative `int` is converted to `unsigned long` modulo 2^64. For example, `-42` becomes `18446744073709551574`.
- **Unwrap:** `if (is_signed_flag && (long)n < 0)` reads the value as signed again. If it is negative, `-` is written and the function calls itself with `-n`. Unsigned negation gives 2^64 - `n`, which is `42` here.
- **`INT_MIN`:** the negation is done on the unsigned type, so it does not overflow.
- **Flag set to 0:** `%u`, `%x`, `%X` and `%p` are never treated as negative, even for very high pointer values. The recursive calls also pass `0`.

Converting back with `(long)n` is implementation-defined in C; `gcc` and `clang` wrap as described.

### The flags in `ft_put_u_or_hex`

The three unsigned conversions share one helper. Its `flag` selects the digit set and base:

| `flag` | Conversion | Base |
|--------|------------|------|
| `3` | `%u` | 10 |
| `0` | `%x` | 16, lowercase |
| `1` | `%X` | 16, uppercase |

Any other value returns `-1`.

### Handling `write` failures

`write()` can fail, for example when the file descriptor is invalid or closed, the device is full, or a pipe has no reader (which by default ends the program with `SIGPIPE`).

`ft_putchar` returns `-1` unless exactly one byte was written. `ft_putstr`, `ft_putnbr_base` and `ft_putptr` check for this, stop, and pass `-1` back to their caller.

`ft_printf` stops at the first failed write and returns `-1`.

## Resources

### References

- `man 3 printf`, `man 3 stdarg`, `man 2 write`
- [printfTester by Tripouille](https://github.com/Tripouille/printfTester)
- [ft_printf variadic functions guide](https://github.com/merimirela/Meri-Vanguelova-Pdf-Resources/blob/main/ft_printf%20variadic%20functions%20guide.pdf)
- [My ft_printf repository](https://github.com/merimirela/Printf/blob/main/ft_printf.c)
- [Variadic functions article](https://www.computerworld.com/article/1391967/variadic-functions.html)

### Use of AI

AI (Claude) was used to:

- generate study guides on variadic functions;
- learn how to use flags and how to handle errors when printing fails. This was not required by the project; it was a personal learning choice;
- find public reference repositories and testers to compare output against;
- help make this README, which I then reviewed against my implementation;
- find and explain additional key values to test.
