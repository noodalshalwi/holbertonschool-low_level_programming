# Recursion

This project contains exercises about recursion in C.

## Task 0: _puts_recursion

A function that prints a string followed by a new line using recursion.

The function prints one character at a time and calls itself with the next character until it reaches the null terminator.

## Task 1: _print_rev_recursion

A function that prints a string in reverse using recursion.

The function first reaches the end of the string, then prints each character while the recursive calls return.

## Task 2: _strlen_recursion

A function that returns the length of a string using recursion.

The function returns zero at the null terminator and adds one for each preceding character.

## Task 3: factorial

A function that returns the factorial of a given number using recursion.

The function returns -1 for negative numbers, 1 for zero, and multiplies the number by the factorial of the previous number.

## Task 4: _pow_recursion

A function that returns the value of x raised to the power of y using recursion.

The function returns -1 if the exponent is negative and 1 if the exponent is zero.

## Task 5: _sqrt_recursion

A function that returns the natural square root of a number using recursion.

The function returns -1 if the number is negative or does not have a natural square root.

## Task 6: is_prime_number

A function that checks whether an integer is a prime number using recursion.

The function returns 1 if the number is prime and 0 otherwise. Numbers less than 2 are not prime.

## Task 7: is_palindrome

An advanced function that checks whether a string is a palindrome using recursion.

The function returns 1 if the string reads the same forward and backward, and 0 otherwise. An empty string is considered a palindrome.

## Task 8: wildcmp

An advanced function that compares two strings using recursion.

The second string can contain the wildcard character '*', which can represent any sequence of characters, including an empty string. The function returns 1 if the strings can be considered identical and 0 otherwise.
