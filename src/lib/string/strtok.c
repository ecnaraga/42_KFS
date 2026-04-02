#include "../lib.h"

char *strtok(char *str, const char *delim)
{
	static char *last = 0;

	if (str != 0) {
		last = str;
	} else if (last == 0) {
		return 0;
	}

	while (*last) {
		const char *d = delim;
		short is_delim = 0;

		while (*d) {
			if (*last == *d) {
				is_delim = 1;
				break;
			}
			d++;
		}

		if (!is_delim) {
			break;
		}

		last++;
	}

	if (*last == '\0') {
		return 0;
	}

	char *token = last;

	while (*last) {
		const char *d = delim;
		short is_delim = 0;

		while (*d) {
			if (*last == *d) {
				is_delim = 1;
				break;
			}
			d++;
		}

		if (is_delim) {
			*last = '\0';
			last++;
			return token;
		}

		last++;
	}

	return token;
}
