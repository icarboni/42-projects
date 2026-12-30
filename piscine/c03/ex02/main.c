#include "ft_strcat.c"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int	main(void)
{
	char	src[] = "tes";
	int		c;
	char 	dest1[10];
	char 	dest2[10];

	c = 0;
	strncpy(dest1, "prova", 6);
	strncpy(dest2, "prova", 6);

	printf("strcat:\n");
	strcat(dest1, src);
	while (dest1[c] != '\0')
	{
		printf("%c", dest1[c]);
		c++;
	}
	printf("\n");
	c = 0;
	printf("result:\n");
	ft_strcat(dest2, src);
	while (dest2[c] != '\0')
	{
		printf("%c", dest2[c]);
		c++;
	}
}

