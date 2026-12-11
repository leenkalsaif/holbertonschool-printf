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
