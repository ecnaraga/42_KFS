#include "../lib.h"

char *strrchr(const char *str, int c)
{
	const char *last = 0;
	while (*str) {
		if (*str == c) {
			last = str;
		}
		str++;
	}
	if (c == '\0') {
		return (char *)str;
	}
	return (char *)last;
}
