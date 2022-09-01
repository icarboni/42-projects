#include "ft_strupcase.c"
#include <stdio.h>

int	main(void)
{
	int c;
	char str[] = "prova";
	//char str2[] = 
	ft_strupcase(str);

	c = 0;
	while (str[c] != '\0')
	{
		printf("%c", str[c]);
		c++;
	}
	return (0);
}
