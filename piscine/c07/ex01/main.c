#include "ft_range.c"
#include <stdio.h>

int	main(void)
{
	int	*a;
	int min = -4;
	int max = 20;
	int c = 0;

	a = ft_range(min, max);
	if (a == 0)
		printf("0\n");
	else
	{
		while (c < (max - min))
		{
			printf("%d  ", a[c]);
			c++;
		}
	}
	return (0);
}
