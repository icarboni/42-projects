#include "ft_strlowcase.c"
#include <stdio.h>

int	main(void)
{
	int c;
	char str[] = "PROVA";
	ft_strlowcase(str);

	c = 0;
	while (str[c] != '\0')
	{
		printf("%c", str[c]);
		c++;
	}
	return (0);
}
