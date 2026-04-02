#include "../lib.h"

char *strstr(const char *haystack, const char *needle)
{
	if (*needle == '\0') {
		return (char *)haystack;
	}

	while (*haystack) {
		const char *h = haystack;
		const char *n = needle;

		while (*h == *n && *n) {
			h++;
			n++;
		}

		if (*n == '\0') {
			return (char *)haystack;
		}

		haystack++;
	}

	return 0;
}
