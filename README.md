*This project has been created as part of the 42 curriculum by dalinein.*
 
# ft_printf
 
## Description
 
`ft_printf` is a recreation of the C standard library function `printf()`.
The goal of the project is to learn how variadic functions work in C (`stdarg.h`) and how to split a larger problem into small, reusable functions.
 
The function has this prototype:
 
```c
int	ft_printf(const char *format, ...);
```
 
It writes the formatted output to the standard output using `write` and returns the total number of characters printed, or `-1` if a `write` call fails.
The buffer management of the original `printf()` is not implemented, as required by the subject.
 
### Supported conversions
 
| Conversion | Description |
|------------|-------------|
| `%c` | A single character |
| `%s` | A string (prints `(null)` if the pointer is `NULL`) |
| `%p` | A pointer in hexadecimal, prefixed with `0x` (prints `(nil)` for `NULL`) |
| `%d` / `%i` | A signed decimal integer |
| `%u` | An unsigned decimal integer |
| `%x` | An unsigned integer in lowercase hexadecimal |
| `%X` | An unsigned integer in uppercase hexadecimal |
| `%%` | A percent sign |
 
### Project structure
 
| File | Role |
|------|------|
| `ft_printf.h` | Header with all prototypes |
| `printf_src/ft_printf.c` | Main function, reads the format string and dispatches conversions |
| `printf_src/ft_printf_char.c` | `%c` and `%%` |
| `printf_src/ft_printf_string.c` | `%s` |
| `printf_src/ft_printf_number.c` | `%d` and `%i` |
| `printf_src/ft_printf_unsigned.c` | `%u` |
| `printf_src/ft_printf_hex.c` | `%x` and `%X` |
| `printf_src/ft_printf_pointer.c` | `%p` |
 
## Instructions
 
### Compilation
 
From the root of the repository:
 
```bash
make
```
 
This compiles the sources with `cc -Wall -Wextra -Werror` and creates the static library `libftprintf.a` at the root using `ar rcs`.
 
| Command | Effect |
|---------|--------|
| `make` / `make all` | Builds `libftprintf.a` |
| `make clean` | Removes the object files |
| `make fclean` | Removes the object files and the library |
| `make re` | Rebuilds everything from scratch |
 
### Usage
 
Include the header in your code and link the library when compiling:
 
```c
#include "ft_printf.h"
 
int	main(void)
{
	ft_printf("Hello %s! Number: %d\n", "World", 42);
	return (0);
}
```
 
```bash
cc main.c libftprintf.a -o test
./test
```
 
## Algorithm and data structures
 
### Algorithm
 
`ft_printf` walks through the format string once, from left to right, using an index `i`:
 
1. If the current character is not `%`, it is written as it is.
2. If it is `%` and another character follows, that next character selects the conversion. The matching helper function is called and the index moves past both characters.
3. If `%` is the very last character of the string, it is treated as a normal character, so the function never reads past the end of the string.
4. Every helper returns the number of characters it wrote. `ft_printf` adds them to a running total, which it returns at the end.
5. If any helper returns `-1` (a failed `write`), `ft_printf` calls `va_end` and returns `-1` immediately.
### Justification of the choices
 
- **One pass over the string, one function per conversion.** Each conversion is isolated in its own file. This keeps every function short (Norm-friendly) and makes the code extensible: supporting a new conversion means writing one helper and adding one `else if` in `ft_handle_format`.
- **Recursion for numbers.** Digits of a number come out from the least significant one (`n % 10`), but they must be printed from the most significant one. Recursion solves this without any buffer or `malloc`: the function first prints `n / 10`, then prints `n % 10`. The same idea is used for base 16 (`n / 16`, `n % 16`).
- **`long` in `%d`.** `-INT_MIN` does not fit in an `int`. Storing the value in a `long` before negating it makes `INT_MIN` work correctly.
- **`unsigned long long` for `%p`.** It is large enough to hold any pointer value on a 64-bit system. `NULL` is handled separately and prints `(nil)`, like `printf` does on Linux.
- **`va_list *` between functions.** The `va_list` is passed by pointer to the helper functions, so every `va_arg` call advances the same list. Passing a `va_list` by value to another function is not reliable.
- **Return values checked everywhere.** Each `write` result is checked. This keeps the returned count correct and propagates errors up to `ft_printf`.
- **No dynamic memory.** No `malloc` is used, so there is nothing to free and no possible leak.
### Data structures
 
No complex data structure is needed. The project uses:
 
- a `va_list` to iterate over the variable arguments,
- an integer index to move through the format string,
- integer counters to accumulate the number of printed characters.
The format string is processed one character at a time, so these are enough.
 
## Resources
 
- 42 `ft_printf` subject.
- `printf(3)` manual: https://man7.org/linux/man-pages/man3/printf.3.html
- `stdarg(3)` manual: https://man7.org/linux/man-pages/man3/stdarg.3.html
- `write(2)` manual: https://man7.org/linux/man-pages/man2/write.2.html
- Variadic functions in C: https://en.cppreference.com/w/c/variadic
### How AI was used
 
AI was used as a support tool for learning, debugging and reviewing. The functions were written by me.
 
- **Debugging `%p`:** helped me understand why `NULL` printed `0x0` instead of `(nil)`.
- **Hexadecimal:** helped me understand how base 16 conversion works and how to print lowercase and uppercase digits for `%x` and `%X`.
- **Code review:** reviewed my files and pointed out that `ft_printf("hello %")` could read past the end of the format string, which I then fixed myself in `ft_process_format`.
- **Error handling:** pointed out that the return value of `write` was not checked in most helper functions and showed the pattern on `ft_printf_number`. I applied and adapted the same pattern to the other helpers.
- **Explanations:** explained concepts such as `va_list *`, why `long` is needed for `INT_MIN`, and how the returned character count works in the recursion.
- **Tests:** helped me understand the problems reported by external testers.
- **README:** helped me organize and format this file.