#include "ft_strlcpy.c"
#include <stdio.h>
#include <unistd.h>

int	main(void)
{
	char	source[] = "Prova source";
	char	dest[6];
	unsigned int	n = 3;

	ft_strlcpy(dest, source, n);
	write(1, dest, 6);
	return (0);
}
