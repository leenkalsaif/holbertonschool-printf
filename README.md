# _printf

A simplified version of the C `printf` function (Holberton School project).

## Prototype
`int _printf(const char *format, ....);`

Returns the number of characters printed, or -1 on error.

## Supported specifiers
- `%c`: a single character
- `%s`: a string
- `%d`, `%i`: a signed integer
- `%%`: a percent sign

## Compilation
`gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c`

## Authors
- Leen Alsaif
- Mohammed Alasmari
