*This project has been created as part of the 42 curriculum by meivanov.*

# ft_printf

> Because ft_putnbr() and ft_putstr() aren't enough

## Description

**ft_printf** is a re-implementation of the C standard library function `printf()`, built as a static library (`libftprintf.a`). The goal of the project is to learn how **variadic functions** work in C (`va_list`, `va_start`, `va_arg`, `va_end`) and how to structure code so that it stays readable and easy to extend.

The prototype is:

```c
int ft_printf(const char *format, ...);
```

Like the original, it writes the formatted string to standard output and returns the number of characters printed. It does **not** reproduce the buffer management of the real `printf()`: every piece of output is sent straight to `write()`.

### Supported conversions

| Specifier | Output |
|-----------|--------|
| `%c` | a single character |
| `%s` | a string (`(null)` if the pointer is `NULL`) |
| `%p` | a `void *` pointer in hexadecimal, prefixed with `0x` (`(nil)` if `NULL`) |
| `%d` | a signed decimal integer |
| `%i` | a signed integer in base 10 |
| `%u` | an unsigned decimal integer |
| `%x` | an unsigned integer in lowercase hexadecimal |
| `%X` | an unsigned integer in uppercase hexadecimal |
| `%%` | a literal percent sign |

### Allowed external functions

`malloc`, `free`, `write`, `va_start`, `va_arg`, `va_copy`, `va_end`.

## Instructions

### Compilation

The library is built with `cc` and the flags `-Wall -Wextra -Werror`, and archived with `ar` (never `libtool`). `libftprintf.a` is created at the root of the repository.

```bash
make        # build libftprintf.a
make clean  # remove object files
make fclean # remove object files and libftprintf.a
make re     # fclean + make
```

The Makefile does not relink if nothing has changed.

### Usage

A main to test can be found at the bottom of the ft_printf.c - simply remove the comments and compile.

Alternatively, can also test with your own main.c on a separate file as per instructions below: 

Include the header and link the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Hello %s, you are number %d (0x%x)\n", "42", 42, 42);
	ft_printf("printed %d characters\n", len);
	return (0);
}
```

```bash
cc main.c -L. -lftprintf -o test
./test
```

### Testing

Output can be compared against the real `printf()` on the same inputs. Return values should match as well as the text. Edge cases worth checking:

- `%c` with `0`
- `%s` with `NULL`
- `%p` with `NULL`
- `%d` / `%i` with `INT_MIN` and `INT_MAX`
- `%u` with `UINT_MAX` and with a negative `int` passed in
- `%x` / `%X` with `0` and with `UINT_MAX`
- `%%` and a lone `%` at the end of the format string

## Algorithm and data structures

### Algorithm

`ft_printf` makes a **single linear pass** over the format string:

1. Initialize a `va_list` with `va_start`, and a counter for the number of bytes written.
2. Walk the string character by character.
   - A regular character is written immediately with `write()`, and the counter is incremented.
   - On `%`, read the next character (the specifier) and **dispatch** to the matching handler (`c`, `s`, `p`, `d`/`i`, `u`, `x`/`X`, `%`). The handler fetches its argument with `va_arg` and returns how many bytes it wrote.
3. Add each handler's return value to the counter.
4. Close the list with `va_end` and return the counter.

Numbers are printed with a small **recursive base-conversion** routine: it divides the value by the base until it fits in one digit, then prints digits on the way back up, so no intermediate buffer (and no `malloc`) is needed. The same routine serves `%d`, `%i`, `%u` (base 10) and `%x`, `%X`, `%p` (base 16), with only the digit set (`0123456789abcdef` or `0123456789ABCDEF`) changing. Signed values are handled by printing the sign first and converting to an unsigned type, which also makes `INT_MIN` safe, since `-INT_MIN` would overflow an `int`.

### Why this approach

- **Linear scan + dispatch**: the format string is read exactly once, so time is O(n) in the length of the output and no state is carried between conversions. Adding a new specifier means adding one handler and one dispatch case, with no change to the main loop. This follows the subject's advice to write well-structured, extensible code.
- **No buffer**: the subject forbids reimplementing the buffer management of the original `printf()`. Writing directly with `write()` keeps the code simple and lets the return value be a plain counter, at the cost of more system calls.
- **No custom data structure**: the mandatory conversions need no per-conversion state beyond the `va_list` and the running counter, so adding a struct would only add complexity. Handlers return the number of bytes written instead of using shared global state, so the function is re-entrant and contains no global variables.
- **Recursive digit printing**: it avoids both `malloc`/`free` (no leak risk) and a fixed-size array whose length would depend on the base and type width.

## Resources

### References

- `man 3 printf` and `man 3 stdarg`: behavior of the original function and of variadic arguments
- `man 2 write`
- The C standard (ISO/IEC 9899), section on formatted output functions
- The 42 subject for ft_printf (version 12.1)
- Tripouille's printfTester, for comparing output with libc: https://github.com/Tripouille/printfTester
- [Meri Vanguelova resources] https://github.com/merimirela/Meri-Vanguelova-Pdf-Resources/blob/main/ft_printf%20variadic%20functions%20guide.pdf
- [Meri Vanguelova github] https://github.com/merimirela/Printf/blob/main/ft_printf.c
- [Variadic Functions] https://www.computerworld.com/article/1391967/variadic-functions.html

### Use of AI

- generating of guides such as the [Variadic Functions]
- This README was drafted with the help of an AI assistant (Claude), then reviewed and adjusted by me to match my implementation.
- AI was used to find public reference repositories and testers to compare my output against.
