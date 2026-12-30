#include "ft_strlcat.c"
#include <stdio.h>
#include <string.h>

int	main(void)
{
	//char src[20];
  	//char dest[20];
	//char str3[20];
	//
  	//strcpy (str1,"To be ");
	//strcpy (str3,"or not to be");
  	//ft_strncat (str1, str3, 2);

	//printf("strlcat: ");
	//puts(strlcat(str2, str3, 2));
	//printf("result: ");
  	//puts (str1);
  	//return 0;

	char first[] = "aaa";
    char last[] = "";
    int r;
	int ro;
    int size = 1;
    char buffer[size];
	char buffer2[size];

    strcpy(buffer,first);
	strcpy(buffer2,first);

    r = strlcat(buffer,last,size);
	ro = ft_strlcat(buffer2,last,size);

	printf("Value returned original: %d\n",r);
    puts(buffer);
	
    printf("Value returned ex05: %d\n",ro);
	puts(buffer2);
    
    return(0);
}