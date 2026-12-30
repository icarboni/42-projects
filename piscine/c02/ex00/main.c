#include <stdio.h>
#include <unistd.h>
#include "ft_strcpy.c"

int	main(void)
{
	char	source[5] = "prova";
	char	dest[5] = "aaaaa";
	ft_strcpy(dest, source);
	
	write(1, dest, 5);
}
