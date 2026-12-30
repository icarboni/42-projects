#include "ft_str_is_printable.c"
#include <stdio.h>

int	main(void)
{
	char str[] = "PROVA/ vgg";
	printf("%d", ft_str_is_printable(str));
	return (0);
}
