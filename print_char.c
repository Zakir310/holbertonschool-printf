#include "main.h"

/**
 * print_char - Prints a character
 * @args: Pointer to the arguments list
 *
 * Return: 1 if successful
 */
int print_char(va_list *args)
{
	char c;

	c = va_arg(*args, int);
	write(1, &c, 1);

	return (1);
}
