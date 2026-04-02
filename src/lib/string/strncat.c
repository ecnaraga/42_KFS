#include "../lib.h"

char *strncat(char *dest, const char *src, int n)
{
	int i = 0;
	while (dest[i]) {
		i++;
	}
	int j = 0;
	while (j < n && src[j]) {
		dest[i] = src[j];
		i++;
		j++;
	}
	dest[i] = '\0';
	return dest;
}
