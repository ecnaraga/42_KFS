#include "../lib.h"

const char *uitoa(unsigned int value, char *str, int base)
{
	int i = 0;
	do {
		int digit = value % base;
		str[i++] = (digit < 10) ? '0' + digit : 'a' + (digit - 10);
		value /= base;
	} while (value);

	str[i] = '\0';

	return reverse(str);
}