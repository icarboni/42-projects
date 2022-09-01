#include <stdio.h>
#include <unistd.h>
#include "ft_strncpy.c"

int	main(void)
{
	char	source[] = "Source txt";
	char	dest[6];
	unsigned int	n = 3;


	ft_strncpy(dest, source, n);

	write(1, dest, 6);
	return (0);
}
