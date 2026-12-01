#include "main.h"
/**
 * _printf - prints text according to a format
 * @format: the text to print, with conversion specifiers
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
			count += _putchar(format[i]);
		else if (format[i + 1] == '\0')
			count = -1;
		else
		{
			i++;
			if (format[i] == 'c')
				count += print_char(&args);
			else if (format[i] == 's')
				count += print_string(&args);
			else if (format[i] == '%')
				count += print_percent(&args);
			else if (format[i] == 'd' || format[i] == 'i')
				count += print_int(&args);
			else
				count += _putchar('%') + _putchar(format[i]);
		}
	}
	va_end(args);
	return (count);
}
