#include "ft_strcapitalize.c"
#include <stdio.h>

int	main(void)
{
	int c;
	char str[] = "salut, comment tu vas ? 42mots quarante-deux; cinquante+et+un";

	ft_strcapitalize(str);
	c = 0;
	while (str[c] != '\0')
	{
		printf("%c", str[c]);
		c++;
	}
	return (0);
}

