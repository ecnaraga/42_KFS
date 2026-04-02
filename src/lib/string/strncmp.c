#include "../lib.h"

int strncmp(const char *str1, const char *str2, int n)
{
	int i = 0;

	if (n == 0)
		return (0);
	while ((((char *)str1)[i] != '\0' || ((char *)str2)[i] != '\0')
				&& ((unsigned char *) str1)[i] == ((unsigned char *)str2)[i]
				&& i + 1 < n) {
		i++;
	}
	if (i == n)
		return (0);
	else {
		return (((unsigned char *) str1)[i] - ((unsigned char *)str2)[i]);
	}
}
