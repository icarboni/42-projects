#include "ft_str_is_numeric.c"
#include <stdio.h>

int	main(void)
{
	char str[] = "1234a45";
	printf("%d", ft_str_is_numeric(str));

	return (0);
}

