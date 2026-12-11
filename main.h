#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

int _printf(const char *format, ...);
int _putchar(char c);
int print_string(char *s);
int print_number(int n);
int handle_specifier(char specifier, va_list *args);

#endif /* MAIN_H */
