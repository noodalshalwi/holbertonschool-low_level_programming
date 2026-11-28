#include "variadic_functions.h"
#include <stdio.h>

/**
 * print_strings - prints strings separated by a string, followed by a new line
 * @separator: string printed between strings
 * @n: number of string arguments passed to the function
 *
 * Return: Nothing.
 */
void print_strings(const char *separator, const unsigned int n, ...)
{
	va_list args;
	unsigned int i;
	char *str;

	va_start(args, n);

	for (i = 0; i < n; i++)
	{
		if (i > 0 && separator != NULL)
			printf("%s", separator);

		str = va_arg(args, char *);
		if (str == NULL)
			printf("(nil)");
		else
			printf("%s", str);
	}

	va_end(args);
	printf("\n");
}
