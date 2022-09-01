#include "ft_rev_int_tab.c"
#include <stdio.h>
#include <unistd.h>



int main(void) {

    int c = 0;
    int r = 6;

    int a[] = {1, 5, 3, 4, 4, 8};
    ft_rev_int_tab(a, r);
    while (c < r)
	{
        printf("%d", a[c]);
		c++;
	}
}
