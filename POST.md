# What Can AI Really Catch in a C Code Review? An Analysis of a Simplified `printf` Implementation

## 1. Introduction

As part of my AI-Assisted Code Review project, I examined a simplified implementation of the C standard library's `printf` function, developed as a Holberton School project.

The implementation, named `_printf`, produces formatted output using a format string and variadic arguments. It supports five conversion forms: `%c`, `%s`, `%d`, `%i`, and `%%`.

The project consists of three main implementation files:

- `_printf.c`: Handles format-string parsing, variadic argument initialization, and character counting.
- `helpers.c`: Contains the output, string, integer-conversion, and specifier-handling functions.
- `main.h`: Defines the function prototypes and includes the required header.

I used ChatGPT to conduct a static code review of the implementation. The purpose was not to automatically improve the code, but to evaluate how effectively AI could identify technical issues, explain potential risks, and recognize limitations in a low-level C program.

I then independently examined the generated feedback to determine which findings were accurate, incomplete, theoretical, or potentially misleading.

## 2. Focus Area: Error Handling & Edge Cases

My selected focus area was **Error Handling & Edge Cases**.

I selected this area because low-level C programming requires careful handling of invalid inputs, pointers, system-call failures, and undefined behavior.

In a simplified `printf` implementation, several situations require particular attention:

- A NULL format string.
- An incomplete format specifier, such as a trailing `%`.
- Unsupported conversion characters.
- NULL or invalid string pointers.
- Integer boundary values, particularly `INT_MIN`.
- Failed output operations using `write`.
- Potential integer overflow in the character counter.

These cases are useful for evaluating whether an AI reviewer can distinguish an actual implementation issue from an intentional design decision or a theoretical limitation.

I also wanted to examine whether the AI could explain the consequences of unusual input, rather than simply identify the relevant lines of code.

## 3. AI Prompt

I used ChatGPT as the AI code reviewer. I supplied the project source code, header, README, and compilation requirements.

The following is the exact prompt used for the review, reproduced from `AI_PROMPT.md`:

```text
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
```

The prompt explicitly restricted the AI to reviewing the code. It was not asked to rewrite, optimize, or fix the implementation.

## 4. Summary of AI Feedback

The AI produced 19 findings covering the structure, behavior, safety, and efficiency of the implementation.

The main observations can be grouped into four areas.

**Code structure and readability**

The AI recognized that the implementation separates the main formatting function from helper functions. It also identified the limited header interface and the use of conditional statements to dispatch conversion specifiers.

**Logical correctness**

The review recognized the supported conversion specifiers and the sequential processing of the format string. It also discussed how the implementation handles unsupported specifiers.

**Memory safety and low-level concerns**

The AI identified the dependency on valid pointers and compatible variadic argument types. It also examined the use of `va_start` and `va_end`, integer conversion, and the absence of dynamic memory allocation.

**Error handling and efficiency**

The AI identified the NULL format check, incomplete format strings, error propagation from output functions, and possible integer overflow. It also noted that writing one character at a time introduces system-call overhead.

Overall, the review provided a useful overview of the implementation and identified several areas that deserved closer investigation.

## 5. Critical Evaluation

I evaluated the AI's findings by comparing them with the actual source code. I did not automatically accept every observation as correct.

The following cases were particularly important to my selected focus area.

### NULL format string

In `_printf.c`, the implementation checks whether the format pointer is NULL before accessing it:

```c
if (format == 0)
    return (-1);
```

I agree with the AI's assessment. This is a useful defensive check because it prevents the function from attempting to read through a NULL pointer.

### Incomplete format specifier

The implementation checks whether the format string ends immediately after a `%`.

For example:

```c
_printf("abc%");
```

The function prints `abc`, detects the incomplete conversion, and returns `-1`.

The check itself is safe because the parser reads the terminating null character within the format string. However, the characters already printed remain in the output.

This demonstrates an important distinction: detecting an error does not necessarily prevent partial output.

### Unsupported format specifiers

The implementation prints `%` followed by the unsupported character without consuming a variadic argument.

Consider:

```c
_printf("%5d %d", 10, 20);
```

This implementation does not support field width. It treats `%5` as an unknown sequence, prints `%5`, and then prints `d` as an ordinary character. The following `%d` consumes the first integer argument, `10`, rather than `20`.

The AI identified the behavior of unknown specifiers, but its explanation did not sufficiently emphasize how this affects subsequent argument consumption.

This was one of the most useful examples of why a code reviewer should examine the consequences of a behavior, not just identify the relevant code.

### NULL string argument

In `print_string`, the implementation substitutes a NULL string pointer with `"(null)"`.

```c
if (s == 0)
    s = "(null)";
```

This avoids directly dereferencing a NULL pointer in this particular case.

However, it does not validate arbitrary non-NULL pointers. An inaccessible pointer or a string without a terminating null character within its accessible object can still result in invalid memory access.

The substitution is also an implementation choice, not a guarantee of standard C behavior.

### Integer boundary handling

One of the more useful observations concerned how `print_number` handles negative integers.

```c
unsigned int num = n;

if (n < 0)
{
    count++;
    num = -num;
}
```

The conversion to `unsigned int` happens before negation. Unsigned arithmetic is defined modulo the range of the unsigned type, which allows this approach to handle `INT_MIN` without signed integer overflow.

I consider this a technically useful observation because integer boundary cases are easy to overlook when reviewing C code.

### Failed output operations

The `_putchar` function uses:

```c
return (write(1, &c, 1));
```

The helper functions propagate a reported `-1` error to `_printf`.

However, the implementation does not retry an interrupted `write` operation. For example, if `write` fails with `EINTR`, the function returns an error rather than attempting the operation again.

Also, if output has already been produced before a later write fails, that output cannot be reversed.

The AI correctly identified error propagation, but its feedback did not fully explain these consequences.

### Integer counter overflow

The main function stores the total number of printed characters in an `int`:

```c
int i, printed, count = 0;
```

It then accumulates the output count:

```c
count += printed;
```

There is no explicit overflow check. If the accumulated count exceeds the representable range of `int`, signed integer overflow can occur, which is undefined behavior in C.

This is a genuine limitation, even though reaching it would require an exceptionally large amount of output.

### Other findings

Beyond my selected focus area, I also evaluated the AI's observations about the rest of the implementation.

The separation of responsibilities is reasonable for a project of this size, and the use of `va_list *` allows the helper function to advance the same variadic argument list.

The AI was also correct to identify the dependency on compatible argument types. For example, `%d` retrieves an `int`, while `%s` retrieves a `char *`. Supplying an incompatible argument type can cause undefined behavior.

Some observations were more theoretical than practical. The use of an `int` as the string index in `print_string` could cause an overflow for an exceptionally long string, although this is unlikely in normal use. Using `size_t` would be more appropriate for representing string sizes and indices.

The AI also correctly identified that character-by-character output creates system-call overhead. This is an architectural trade-off: the implementation remains simple, but it does not benefit from output buffering.

## 6. Reflection on AI as a Reviewer

This project helped me understand both the value and the limitations of AI-assisted code review.

**Strengths**

AI can quickly inspect multiple source files and identify areas that deserve attention. It can provide a useful starting point for investigating pointer safety, integer boundaries, variadic arguments, and error handling.

It can also explain technical concepts and help organize findings into understandable categories.

**Limitations**

However, the review was not equally detailed in every area. Some findings were descriptive rather than technically deep, and some explanations did not fully explore the consequences of the identified behavior.

The AI also did not consistently distinguish between the behavior of this simplified implementation and the full functionality of standard `printf`.

**Risks in low-level C code**

This distinction is particularly important in C because seemingly small mistakes can lead to undefined behavior, invalid memory access, or incorrect output.

An AI-generated review may identify a possible issue without correctly understanding its conditions, severity, or practical likelihood.

Static inspection also cannot establish every aspect of runtime behavior. Compilation, testing, and further investigation are necessary to verify the implementation.

For this project, I treated the 19 findings as claims that needed independent verification rather than unquestionable conclusions.

I would use AI as a supporting reviewer, but I would not rely on it as the final authority when reviewing low-level systems code.

## 7. Conclusion

The AI-assisted review of my simplified `_printf` implementation provided useful feedback about code structure, logical correctness, memory safety, edge cases, and efficiency.

However, the independent evaluation showed that some findings needed additional explanation or technical clarification.

The most valuable part of the exercise was examining how the implementation behaves in unusual situations, particularly incomplete format strings, unsupported specifiers, integer boundaries, and failed output operations.

My conclusion is that **AI can be a valuable assistant in systems code reviews, but it should not replace human technical judgment**.

It can help identify potential problems and guide further investigation. However, its findings must be checked against the actual source code, language rules, and runtime behavior.

For low-level C programming, I would trust AI to help me ask better questions and find areas worth investigating, but not to make the final decision about whether code is correct or safe.

---

**Project repository:** https://github.com/leenkalsaif/holbertonschool-printf

**AI review documentation:** `AI_PROMPT.md` and `AI_REVIEW.md` in the repository.
