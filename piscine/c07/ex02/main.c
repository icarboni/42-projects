#include "ft_ultimate_range.c"
#include <stdio.h>

int	main(void)
{
	int *range;
	int min = -6;
	int max = 16;
	int k = 0;
    int c = 0;

	k = ft_ultimate_range(&range, min, max);
	printf("%d\n", k);
    if (k == 0)
        printf("0\n");
	else{
        while (c < (max - min))
		{
			printf("%d  ", range[c]);
			c++;
		}
    }	

	return (0);
}
