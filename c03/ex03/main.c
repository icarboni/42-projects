#include "ft_strncat.c"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int	main(void)
{
	char str1[20];
  	char str2[20];
	char str3[20];
	
  	strcpy (str1,"to be");
 	strcpy (str2,"to be");
	strcpy (str3,"or not");

	
  	ft_strncat (str1, str3, 2);

	printf("strncat: ");
	puts(strncat(str2, str3, 2));
	printf("result: ");
  	puts (str1);
  	return 0;
}
