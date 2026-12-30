#include "ft_strjoin.c"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void	ft_putstr(char *str)
{
	while (str[0] != '\0')
	{
		write(1, str, 1);
		str++;
	}
}

int	main(void)
{
	char **strs;
	char *s1 = "hola";
	char *s2 = "que";
	char *s3 = "tal";
	char* sep = "?";
	char *res;

	strs = (char **)malloc(3 * sizeof(char*));
	strs[0] = s1;
	strs[1] = s2;
	strs[2] = s3;
	res = ft_strjoin(3, strs, sep);
	ft_putstr(res);
	return (0);
}
