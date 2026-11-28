#include "variadic_functions.h"
#include <stdio.h>

/**
 * print_char - prints a char from va_list
 * @args: variadic argument list
 * @sep: separator string before value
 *
 * Return: Nothing.
 */
static void print_char(va_list args, char *sep)
{
	printf("%s%c", sep, va_arg(args, int));
}

/**
 * print_int - prints an int from va_list
 * @args: variadic argument list
 * @sep: separator string before value
 *
 * Return: Nothing.
 */
static void print_int(va_list args, char *sep)
{
	printf("%s%d", sep, va_arg(args, int));
}

/**
 * print_float - prints a float from va_list
 * @args: variadic argument list
 * @sep: separator string before value
 *
 * Return: Nothing.
 */
static void print_float(va_list args, char *sep)
{
	printf("%s%f", sep, va_arg(args, double));
}

/**
 * print_str - prints a string from va_list, or (nil) if NULL
 * @args: variadic argument list
 * @sep: separator string before value
 *
 * Return: Nothing.
 */
static void print_str(va_list args, char *sep)
{
	char *str;

	str = va_arg(args, char *);
	if (str == NULL)
	{
		printf("%s(nil)", sep);
		return;
	}
	printf("%s%s", sep, str);
}

/**
 * print_all - prints anything according to format string
 * @format: list of argument types (c, i, f, s)
 *
 * Return: Nothing.
 */
void print_all(const char * const format, ...)
{
	va_list args;
	unsigned int i;
	unsigned int j;
	char *sep;

	void (*funcs[4])(va_list, char *) = {
		print_char, print_int, print_float, print_str
	};

	i = 0;
	sep = "";
	va_start(args, format);

	while (format != NULL && format[i] != '\0')
	{
		j = 0;
		while (j < 4)
		{
			if (format[i] == "cifs"[j])
			{
				funcs[j](args, sep);
				sep = ", ";
			}
			j++;
		}
		i++;
	}

	va_end(args);
	printf("\n");
}
