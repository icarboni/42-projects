#include "ft_strncmp.c"
#include <stdio.h>
#include <string.h>

int	main(void)
{
	char str1[] = "aa";
	char str2[] = "aab";
	int n = 3;

	int x = ft_strncmp(str1, str2, n);
	printf("strncmp: %d\n", strncmp(str1, str2, n));
	printf("result: %d", x);
	return (0);
}

