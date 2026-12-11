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
