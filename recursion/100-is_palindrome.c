#include "main.h"

/**
 * palindrome_length - returns the length of a string
 * @s: string to measure
 *
 * Return: length of the string
 */
int palindrome_length(char *s)
{
	if (*s == '\0')
		return (0);

	return (1 + palindrome_length(s + 1));
}

/**
 * check_palindrome - compares characters from both ends
 * @s: string to check
 * @left: left position
 * @right: right position
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int check_palindrome(char *s, int left, int right)
{
	if (left >= right)
		return (1);

	if (s[left] != s[right])
		return (0);

	return (check_palindrome(s, left + 1, right - 1));
}

/**
 * is_palindrome - checks if a string is a palindrome
 * @s: string to check
 *
 * Return: 1 if palindrome, 0 otherwise
 */
int is_palindrome(char *s)
{
	int length;

	length = palindrome_length(s);

	return (check_palindrome(s, 0, length - 1));
}
