#include <stdio.h>

int	ft_check_unsigned_int(char **str)
{
	int	i;

	while (str[0] == ' '
		|| (str[0] >= 9 && str[0] <= 13))
		*(*str)++;
	if (str[0] == '-')
		return (-1);
	if (str[0] == '+')
		*(*str)++;
	if (!(str[0] >= '0' && str[0] <= '9'))
		return (-1);
	i = 0;
	while (str[i] != '\0' && (str[i] >= '0' && str[i] <= '9'))
	{
		i++;
		if (i > 10)
			return (-1);
	}
}

unsigned int	ft_atoi(char *str)
{
	unsigned int	num;
	int	n;
	int	i;

	num = 0;
	i = 0;
	while (str[i] != '\0' && (str[i] >= '0' && str[i] <= '9'))
	{
		n = str[i] - 48;
		if ((i == 10) && (num == 429496729) && (n > 5))
			return (-1);
		else if ((i == 10) && (num > 429496729))
			return (-1);
		num = num * 10;
		num = num + n;
		i++;
	}
	return (num);
}
