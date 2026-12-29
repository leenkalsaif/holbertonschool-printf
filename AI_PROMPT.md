Act as a code reviewer for the C project below, a simplified
implementation of printf, compiled with:
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c

Review the entire codebase and give feedback on:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

For each finding, name the file and function, explain why it matters,
and state how confident you are.

Review only. Do not rewrite, optimize or fix the code.

## main.h

~~~~
#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

int _printf(const char *format, ...);
int _putchar(char c);
int print_string(char *s);
int print_number(int n);
int handle_specifier(char specifier, va_list *args);

#endif /* MAIN_H */

~~~~

## _printf.c

~~~~
#include "main.h"

/**
 * _printf - produces output according to a format
 * @format: string holding text and conversion specifiers
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, printed, count = 0;

	if (format == 0)
		return (-1);

	va_start(args, format);
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			printed = _putchar(format[i]);
		}
		else
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			printed = handle_specifier(format[i], &args);
		}
		if (printed == -1)
		{
			va_end(args);
			return (-1);
		}
		count += printed;
	}
	va_end(args);

	return (count);
}

~~~~

## helpers.c

~~~~
#include <unistd.h>
#include "main.h"

/**
 * _putchar - writes a character to stdout
 * @c: character to write
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_string - writes a string to stdout
 * @s: string to write
 *
 * Return: number of characters written, or -1 on error
 */
int print_string(char *s)
{
	int i;

	if (s == 0)
		s = "(null)";

	for (i = 0; s[i] != '\0'; i++)
	{
		if (_putchar(s[i]) == -1)
			return (-1);
	}

	return (i);
}

/**
 * print_number - writes a signed integer to stdout
 * @n: number to write
 *
 * Return: number of characters printed, or -1 on error
 */
int print_number(int n)
{
	unsigned int num = n, divisor = 1;
	int count = 0;

	if (n < 0)
	{
		if (_putchar('-') == -1)
			return (-1);
		count++;
		num = -num;
	}

	while (num / divisor > 9)
		divisor *= 10;

	while (divisor > 0)
	{
		if (_putchar((num / divisor) % 10 + '0') == -1)
			return (-1);
		count++;
		divisor /= 10;
	}

	return (count);
}

/**
 * handle_specifier - prints the argument that matches a specifier
 * @specifier: character found after '%'
 * @args: pointer to the argument list
 *
 * Return: number of characters printed, or -1 on error
 */
int handle_specifier(char specifier, va_list *args)
{
	if (specifier == 'c')
		return (_putchar(va_arg(*args, int)));

	if (specifier == 's')
		return (print_string(va_arg(*args, char *)));

	if (specifier == 'd' || specifier == 'i')
		return (print_number(va_arg(*args, int)));

	if (specifier == '%')
		return (_putchar('%'));

	/* unknown specifier: print it as it is, like printf */
	if (_putchar('%') == -1 || _putchar(specifier) == -1)
		return (-1);

	return (2);
}

~~~~

## README.md

~~~~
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

~~~~
