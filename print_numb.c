#include "main.h"

/**
 * print_int - prints an integer (for %d and %i)
 * @args: the list of arguments
 *
 * Return: number of characters printed
 */
int print_int(va_list *args)
{
	int n = va_arg(*args, int);
	unsigned int num = n, div = 1;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -num;
	}
	while (num / div >= 10)
		div *= 10;
	while (div > 0)
	{
		count += _putchar((num / div) % 10 + '0');
		div /= 10;
	}
	return (count);
}
