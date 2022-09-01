#include "ft_swap.c"
#include <stdio.h>

int main(void) {

    int i1 = 1;
    int i2 = 2; 
    ft_swap(&i1, &i2);
    printf("%d %d", i1, i2);
    return 0;   
}
