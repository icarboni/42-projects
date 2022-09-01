#include "ft_strstr.c"
#include <stdio.h>
#include <string.h>
#include <unistd.h>


int	main(void)
{
	char str1[] = "This is a simple string";
	char str2[] = "This is a simple string";
  	char * str_or = strstr (str1, "simple");
	char * str_ex = ft_strstr (str2, "simple");
	printf("strstr: ");
  	puts (str_or);
	printf("result: ");
	puts (str_ex);
  	return 0;
}
