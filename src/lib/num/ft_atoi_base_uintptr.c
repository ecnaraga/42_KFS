#include "../lib.h"

static int	ft_position(char c, char *base)
{
	int	i;

	i = -1;
	while (base[++i])
	{
		if (c == base[i])
			return (i);
	}
	return (-1);
}

uint32_t	ft_atoi_base_uintptr(char *str, uint8_t *err, uint16_t *i)
{
	char *base = "0123456789abcdef";
	uint32_t	nb = 0;
	int	digit = 0;
	int tmp;

	if (str[*i])
	{
		while (str[*i] == ' ' || (str[*i] >= '\t' && str[*i] <= '\r'))
			(*i)++;
		if (str[*i] == '0' && str[*i + 1] && str[*i + 1] == 'x')
			(*i) += 2;
		else {
			*err = 1;
			return (0);
		}
		while (str[*i] == '0')
			(*i)++;
		while (1)
		{
			tmp = ft_position(str[*i], base);
			if (tmp == -1) {
				if (str[*i] == 0 || str[*i] == ' ')
					break;
				*err = 1;
				return (0);
			}
			nb = nb * 16 + tmp;
			(*i)++;
			digit++;
		}
		if (digit > 6) {
			*err = 1;
			return (0);
		}
	}
	return (nb);
}