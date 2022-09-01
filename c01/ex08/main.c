#include "ft_sort_int_tab.c"
#include <stdio.h>

int main(void)
{
    int c = 0;
    int a[] = {0, 2 ,4, 7, 5, 9, 5, 1, 8};
    ft_sort_int_tab(a, 9);

    while (c <9)
	{
        printf("%d", a[c]);
		c++;
	}
}
