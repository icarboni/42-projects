#include "ft_strdup.c"
#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
 
int main(void)
{
		char* str;
    	str = ft_strdup("");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("hello 42");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("SNTVXWqib2PofNm2hQclqCsLruZGLuvmmR");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("jSuGAMzQMwhcSDfjz5rdvUr9UB0VoEsbP34dL5GKY");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("gZjFHNKfPQR8I3DNFxmcJB3OPxNZ6ZCAnFs5B0PBXTk8no");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("2r2ueZqYdkChwTwXiWziBPGuNUmM");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("DeR1xqbaFFoBCsKfUi6YsPDq5NZkgAa");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("4uD7XWisa7U6UTjAO0W3PmOR1JkPvuYJhNnQ81j9nucfYMQjD");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("OM0gIBOtOXjPgDVAs");
        printf("%s\n", str);
        free(str);
        str = ft_strdup("jzRCPq8r8Iy37P197l2kdbOnRMjg");
        printf("%s\n", str);
        free(str);
	return (0);
}
