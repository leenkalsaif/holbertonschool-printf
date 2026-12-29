Tool: ChatGPT (model: GPT-6)

Date: 29 December 2026

Input: AI_PROMPT.md attached

Message sent: "Follow the instructions in the attached file."

C Code Review – Simplified _printf

Overall assessment The project is well structured for a simplified implementation of printf. It separates format parsing, character output, string handling, and integer conversion into individual functions.

The implementation is generally correct for its documented supported specifiers. Code review summary Code structure and readability Good

Logical correctness Good

Memory safety Minor concerns

Edge cases Some limitations

Efficiency Room for improvement

Static review of the supplied code. No compilation or runtime testing performed. Source: Attached AI_PROMPT.md. AI_PROMPT.md

Code structure and readability Finding 1 – Good separation of responsibilities

Positive High confidence

File: _printf.c, helpers.c Functions: _printf, _putchar, print_string, print_number, handle_specifier

Each function has a clearly defined responsibility:

_printf: Processes the format string.
_putchar: Writes a single character.
print_string: Prints strings.
print_number: Prints signed integers.
handle_specifier: Dispatches conversion specifiers. Why it matters: This separation improves readability, maintainability, and independent testing. Finding 2 – Consistent documentation

Positive High confidence

File: All C source files Functions: All functions

The functions include documentation describing their purpose, parameters, and return values.

Why it matters: This makes the implementation easier to understand and maintain. Finding 3 – Limited header interface

Positive High confidence

File: main.h

The header contains an include guard and the necessary function declarations.

Why it matters: This supports consistent function declarations across translation units. 3. Logical correctness Finding 4 – Correct format-string processing

Positive High confidence

File: _printf.c Function: _printf

The function correctly distinguishes ordinary characters from conversion specifiers and maintains the number of printed characters.

Why it matters: This is the central behavior expected from the simplified formatter. Finding 5 – Correct supported specifiers

Positive High confidence

File: helpers.c Function: handle_specifier

The implementation handles all documented specifiers. Specifier Behavior Status %c Character Correct %s String Correct %d Signed integer Correct %i Signed integer Correct %% Percent sign Correct Finding 6 – Error propagation

Positive High confidence

File: _printf.c Function: _printf

The function checks whether a helper returns -1 and terminates with an error.

Why it matters: Output failures are propagated to the caller rather than silently ignored. 4. Memory safety and low-level concerns Finding 7 – Correct variadic argument cleanup

Positive High confidence

File: _printf.c Function: _printf

Every return path after va_start includes a corresponding va_end.

Why it matters: This follows the required lifecycle of a va_list. Finding 8 – Variadic argument type dependency

Concern High confidence

File: helpers.c Function: handle_specifier

The function retrieves arguments using va_arg with specific types.

If the caller supplies an incompatible argument type, undefined behavior can occur.

Why it matters: Variadic functions cannot generally verify argument types at runtime. This is an inherent limitation of the interface. Finding 9 – Invalid string pointers

Concern High confidence

File: helpers.c Function: print_string

The function handles null pointers but assumes that all non-null pointers reference valid, null-terminated strings.

An invalid or unterminated string could cause an out-of-bounds memory read.

Why it matters: A null check alone cannot guarantee memory safety. Finding 10 – Integer magnitude handling

Positive High confidence

File: helpers.c Function: print_number

The function uses an unsigned integer to represent the magnitude of negative numbers.

Why it matters: This avoids directly negating the minimum signed integer, which would otherwise cause signed integer overflow. 5. Edge cases and undefined behavior Finding 11 – Character count overflow

Concern High confidence

File: _printf.c Function: _printf

The total character count is stored in an int.

If the output exceeds INT_MAX, the addition may cause signed integer overflow.

Why it matters: Signed integer overflow is undefined behavior in C. Finding 12 – String index overflow

Concern High confidence

File: helpers.c Function: print_string

The string index is stored as an int.

An exceptionally long string could exceed the representable range of the index.

Why it matters: This creates a theoretical overflow risk. Finding 13 – Incomplete format specifier

Positive High confidence

File: _printf.c Function: _printf

A trailing % is detected, and the function returns -1.

Why it matters: This prevents the parser from reading beyond the format string while looking for a conversion specifier. Finding 14 – Unknown specifiers

Behavior difference High confidence

File: helpers.c Function: handle_specifier

Unknown specifiers are printed literally with the preceding %.

Why it matters: This is a defined behavior in the project, but it should not be assumed to match standard printf behavior for invalid conversion specifications. Finding 15 – Null string handling

Positive High confidence

File: helpers.c Function: print_string

A null string pointer is replaced with "(null)".

Why it matters: This prevents direct dereferencing of a null pointer. Edge-case summary Test case Expected behavior Empty format string Returns 0 Null format pointer Returns -1 Trailing % Returns -1 Null string pointer Prints (null) Integer zero Prints 0 Negative integer Prints sign and magnitude INT_MIN Handled correctly Unknown specifier Printed literally Output failure Returns -1 These are expected behaviors based on static inspection, not executed test results. 6. Efficiency and architectural decisions Finding 16 – Character-by-character output

Concern High confidence

File: helpers.c Functions: _putchar, print_string, print_number

Each character is written using a separate write() system call.

Why it matters: Frequent system calls introduce overhead, especially when printing long strings. Finding 17 – Linear format parsing

Positive High confidence

File: _printf.c Function: _printf

The format string is processed sequentially.

Why it matters: The parsing approach is simple and has linear time complexity with respect to the format-string length, excluding the work of printing arguments. Finding 18 – Integer conversion without dynamic allocation

Positive High confidence

File: helpers.c Function: print_number

Integer conversion uses arithmetic operations and local variables rather than dynamically allocated memory.

Why it matters: This keeps memory usage small and avoids allocation-related failures. Finding 19 – Conditional dispatch

Architectural limitation High confidence

File: helpers.c Function: handle_specifier

Specifier dispatch is implemented through sequential conditional statements.

Why it matters: This is readable for the current small set of supported specifiers, but the function would become larger as more conversion types are introduced. 7. Overall findings Category Assessment Structure Good Readability Good Logical correctness Good Memory management Good Error handling Good Edge-case handling Mostly good Efficiency Moderate Scalability Limited 8. Final verdict The implementation is a solid simplified printf project. Its strongest aspects are modularity, consistent documentation, correct variadic argument handling, and integer conversion.

The main concerns are:

System-call overhead from character-by-character output.
Potential integer overflow for exceptionally large outputs.
Dependence on valid variadic argument types and string pointers.
Limited scalability as additional format specifiers are introduced. Overall confidence: High for static code analysis.

The review is based exclusively on the supplied code. No code was rewritten, optimized, or modified, as requested.

