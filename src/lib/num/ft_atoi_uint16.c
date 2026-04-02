#include "../lib.h"

uint16_t	ft_atoi_uint16(char *str, uint8_t *err)
{
	uint32_t	nb = 0;
	int	digit = 0;

	if (*str)
	{
		while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
			str++;
		if (!(*str)) {
			*err = 1;
			return (0);
		}
		while (*str == '0')
			str++;
		while (*str)
		{
			if (*str >= '0' && *str <= '9')
				nb = nb * 10 + *str - 48;
			else {
				while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
					str++;
				if (*str != 0) {
					*err = 1;
					return (0);
				}
				return (nb);
			}
			str++;
			digit++;
		}
		if (digit > 10 || nb > 2147483647) {
			*err = 1;
			return (0);
		}
	}
	else
		*err = 1;
	return (nb);
}
