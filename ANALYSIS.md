
# AI-Assisted Code Review: _printf

## Task 0: Codebase Confirmation and Global Understanding

I am analyzing my own `_printf` implementation (`leenkalsaif/holbertonschool-printf`).

### Architecture

```
_printf()                      parses the format string, keeps the count
 |- ordinary char ----------->  _putchar() --> write(1, &c, 1)
 `- '%x' --> handle_specifier()
              |- c, %  ------>  _putchar()
              |- s     ------>  print_string() --> _putchar()
              |- d, i  ------>  print_number() --> _putchar()
              `- unknown ---->  prints '%' and the character
```

### Components

| File | Responsibility |
|---|---|
| `main.h` | Include guard, `<stdarg.h>` and prototypes |
| `_printf.c` | NULL check, `va_start`/`va_end`, main loop, error handling, character count |
| `helpers.c` | Output, string and integer conversion, specifier dispatch |
| `README.md` | Usage, supported specifiers, compile command, authors |

### Design points

- There is no buffering: each character costs one `write` system call.
- There is no heap allocation.
- `handle_specifier` receives a `va_list *`, so all calls advance the same list.
- `print_number` negates as `unsigned int`, so `INT_MIN` does not overflow.
- A failed write returns `-1` up to `_printf`.

### Limitations and constraints

- Only `c`, `s`, `d`, `i` and `%` are supported, with no flags, width, precision or length modifiers.
- Compiled with `-Wall -Werror -Wextra -pedantic -std=gnu89`.

## Task 1: Focus Area Selection

**Selected focus area:** Error Handling & Edge Cases

**Why it is relevant:** `printf` cannot fully verify its format string and arguments at run time. A missing argument or a wrong type causes undefined behavior, and writing to standard output can fail. My implementation has to make explicit decisions about a NULL format, a NULL string, a trailing `%`, unknown specifiers, `INT_MIN` and failed `write` calls. Some follow common library behavior and others are limitations, so they test whether an AI reviewer can tell a real bug from undefined behavior or a design choice.

**What I will examine in depth:**

- `_printf("abc%")` prints `abc` and then returns `-1`.
- `"%5d"` leaves its argument unused, which can shift the arguments for later specifiers.
- An interrupted `write` is not retried.
- `count` is an `int` with no overflow check.
- `"(null)"` is an implementation choice that the C standard does not guarantee.
