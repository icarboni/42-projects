#include "ft_div_mod.c"
#include <stdio.h>

int main(void) {

    int a = 10;
    int b = 5; 
    int div = 0;
    int mod = 0;
    ft_div_mod(a, b, &div, &mod);
    printf("%d %d", div, mod);
    return 0;   
}
