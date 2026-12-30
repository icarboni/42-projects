#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "str.c"
#include "input_check.c"
#include "matrix.c"
#include "load.c"
#include "view.c"
#include "solving.c"

int ft_parser_check(int argc, char **argv)
{
	if (!(ft_input_num_check(argc)))
		return (0);
	else if (!(ft_check_16(argv)))
		return (0);
	else if (!(ft_input_check(argv)))
		return (0);
	else return (1);
}

int	main(int argc, char** argv)
{
	int	**input;
	int	**output;
	int	n;
	//char** a;

	//char i1[32] =  "4 3 2 1 1 2 2 2 4 3 2 1 1 2 2 2";
	//char i2[5] = "rush";
	//a = malloc(2*sizeof(int*));
	//a[0] = i2;
	//a[1] = i1;
	n = 4;
	if (!(ft_parser_check(argc, argv)))
		return (-1);
	input = ft_create_input_matrix(argv, n);
	//ft_print_matrix(input, n);
	if (!ft_check_n(input, n) || !ft_check_1(input, n))
		return (-1);

	output = ft_create_output_matrix(n);
	
	if (!(ft_load_all(input, output, n)))
		return (-1);
	//ft_print_matrix(output, n);
	ft_print_view(input, output , n);
	if (!(ft_solving(input, output, n)))
	{
		ft_print_view(input, output , n);
		return (-1);
	}
		
	
	
	return (0);
}
