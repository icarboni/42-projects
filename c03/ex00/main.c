#include "ft_strcmp.c"
#include <stdio.h>
#include <string.h>

int	main(void)
{
	char str1[] = "ab";
	char str2[] = "abb";

	int x = ft_strcmp(str1, str2);
	printf("strcmp: %d\n", strcmp(str1, str2));
	printf("result: %d", x);
	return (0);
}
