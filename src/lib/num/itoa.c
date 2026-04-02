#include "../lib.h"

const char *itoa(int value, char *str, int base)
{
	int is_negative = 0;
	if (value < 0 && base == 10) {
		is_negative = 1;
		value = -value;
	}

	int i = 0;
	do {
		int digit = value % base;
		str[i++] = (digit < 10) ? '0' + digit : 'a' + (digit - 10);
		value /= base;
	} while (value);

	if (is_negative) {
		str[i++] = '-';
	}

	str[i] = '\0';

	return reverse(str);
}
