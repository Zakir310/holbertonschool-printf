#include <stdio.h>
#include <limits.h>
#include "../main.h"

/**
 * main - compares _printf with the real printf (tasks 0 and 1)
 *
 * Return: Always 0
 */
int main(void)
{
	int len;
	int len2;
	char *empty;

	empty = NULL;
	len = _printf("Let's try to printf a simple sentence.\n");
	len2 = printf("Let's try to printf a simple sentence.\n");
	printf("Return: %d %d\n", len, len2);
	len = _printf("Character:[%c]\n", 'H');
	len2 = printf("Character:[%c]\n", 'H');
	printf("Return: %d %d\n", len, len2);
	len = _printf("String:[%s] [%s]\n", "I am a string !", empty);
	len2 = printf("String:[%s] [%s]\n", "I am a string !", empty);
	printf("Return: %d %d\n", len, len2);
	len = _printf("Percent:[%%]\n");
	len2 = printf("Percent:[%%]\n");
	printf("Return: %d %d\n", len, len2);
	len = _printf("Positive:[%d] [%i]\n", 98, 0);
	len2 = printf("Positive:[%d] [%i]\n", 98, 0);
	printf("Return: %d %d\n", len, len2);
	len = _printf("Negative:[%d]\n", -762534);
	len2 = printf("Negative:[%d]\n", -762534);
	printf("Return: %d %d\n", len, len2);
	len = _printf("Limits:[%d] [%i]\n", INT_MAX, INT_MIN);
	len2 = printf("Limits:[%d] [%i]\n", INT_MAX, INT_MIN);
	printf("Return: %d %d\n", len, len2);
	len = _printf("Mix:[%c %s %d%%]\n", 'Z', "ok", -5);
	len2 = printf("Mix:[%c %s %d%%]\n", 'Z', "ok", -5);
	printf("Return: %d %d\n", len, len2);
	return (0);
}
