*This project has been created as part of the 42 curriculum by yaozhou.*

# ft_printf

## Description

**ft_printf** is a custom C implementation of the standard `printf()` function that formats and prints data to standard output (`fd = 1`), returning the total number of characters written (or `-1` on error).

Instead of allocating temporary heap buffers to assemble formatted output, this implementation streams characters directly to `stdout` via `write()`. It uses `stdarg.h` variadic macros (`va_start`, `va_arg`, `va_end`) to traverse arguments sequentially and dispatches each conversion specifier to dedicated recursive or iterative output helpers—achieving **O(1) space overhead** with zero dynamic memory allocations.

### Supported Conversions
* **`%c`** — Prints a single character (`unsigned char`).
* **`%s`** — Prints a null-terminated string (outputs `"(null)"` if `NULL`).
* **`%p`** — Prints a `void *` pointer address in lowercase hexadecimal prefixed with `0x` (outputs `"(nil)"` if `0`/`NULL`).
* **`%d` / `%i`** — Prints a signed decimal integer (`int`).
* **`%u`** — Prints an unsigned decimal integer (`unsigned int`).
* **`%x`** — Prints an unsigned integer in lowercase hexadecimal (`0-9a-f`).
* **`%X`** — Prints an unsigned integer in uppercase hexadecimal (`0-9A-F`).
* **`%%`** — Prints a literal percent sign (`%`).

---

## Project Structure

* `ft_printf.h` — Function prototypes and standard includes (`<stdarg.h>`, `<unistd.h>`).
* `ft_printf.c` — Core format string parser (`ft_printf`) and conversion dispatcher (`ft_checkcursor`).
* `ft_writestr.c` — String output handler (`ft_writestr`) with `NULL` safety.
* `ft_writenbr.c` — Recursive signed/unsigned base-10 integer printer (`ft_writenbr`).
* `ft_writehex.c` — Recursive base-16 printers (`ft_writehexlo`, `ft_writehexup`) and pointer address formatter (`ft_writehexadr`).
* `Makefile` — Build automation generating the static library `libftprintf.a` with automatic header dependency tracking (`-MMD -MP`).

---

## Instructions

### Compilation

Run `make` in the root directory to compile the source files and archive them into `libftprintf.a`:

```bash
make
```

Available Makefile targets:
* `make` / `make all` — Compiles object files and creates `libftprintf.a`.
* `make clean` — Removes object (`.o`) and dependency (`.d`) files.
* `make fclean` — Removes object files, dependency files, `libftprintf.a`, and the `test` binary.
* `make re` — Performs a full recompile (`fclean` followed by `all`).
* `make test` — Compiles `.test.c`, if it exists, linked against `libftprintf.a` into a `test` binary.

To link `libftprintf.a` manually with your own `main.c`:

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o my_program
```

### Usage Example

```c
#include "ft_printf.h"

int	main(void)
{
	int	count;

	count = ft_printf("Hello %s! Hex: %x | Ptr: %p | Num: %d%%\n",
			"42", 255, &count, -42);
	ft_printf("Total characters printed: %d\n", count);
	return (0);
}
```

---

## Algorithm Overview

1. **Parse (`ft_printf`):** Iterates character-by-character through the format string `s`. Standard characters are written immediately via `write(1, s, 1)`.
2. **Dispatch (`ft_checkcursor`):** Whenever `%` is encountered, the next character is matched against supported specifiers (`c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, `%`). Unrecognized specifiers or `write()` failures immediately clean up `va_list` and return `-1`.
3. **Convert & Stream (`ft_write*`):** Numeric and pointer helpers recursively divide the value by the target base (`10` or `16`), indexing directly into lookup strings (`"0123456789"`, `"0123456789abcdef"`, `"0123456789ABCDEF"`) to output digits in most-significant-first order while accumulating and propagating the total byte count.

---

## Resources

* `man 3 printf` / `man 3 stdarg` / `man 2 write`
* 42 `ft_printf` Subject PDF & Norminette v3 documentation
* AI was used to format `README.md`.
