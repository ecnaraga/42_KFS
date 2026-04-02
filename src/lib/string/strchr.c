#include "../lib.h"

char *strchr(const char *str, int c)
{
	while (*str) {
		if (*str == c) {
			return (char *)str;
		}
		str++;
	}
	return c == '\0' ? (char *)str : 0;
}
