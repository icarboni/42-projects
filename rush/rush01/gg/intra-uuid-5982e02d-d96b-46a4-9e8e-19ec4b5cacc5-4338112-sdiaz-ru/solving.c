#include <stdio.h>
#include <stdlib.h>


int ft_not_double(int** output, int row, int col, int n, int num)
{
	///int	num;
	//int	row;
	//int col;
	int x;

	x = 0;
	//num = output[row][col];
	//row = position[0];
	///col = position[1];
	//printf("num: %d, row: %d, col: %d\n", num, row, col);
	while (x < n)
	{
		if (output[row][x] == num)
			return 0;
		x++;
	}
	x = 0;
	while (x < n)
	{
		if (output[x][col] == num)
			return 0;
		x++;
	}
	return 1;
}

int ft_solve(int** input, int** output, int row, int col, int n)
{
	int	num;
	//int	row;
	//int	col;
	//int	next_pos[2];


	//row = position[0];
	//col = position[1];
	num = 1;
	
	if (row == n - 1 && col == n)
		return 1;
	if (col == n)
	{
		row++;
		col = 0;
	}
	//next_pos[0] = row;
	//next_pos[1] = col + 1;
	if (output[row][col] > 0)
		return ft_solve(input, output, row, col + 1, n);
	while (num <= n)
	{
		//printf("num: %d, row: %d, col: %d\n", num, row, col);
		//ft_print_view(input, output , n);
		if (ft_not_double(output, row, col, n, num))
		{
			output[row][col] = num;
			if (ft_solve(input, output, row, col + 1, n))
				return 1;
		}
		//else
		//	output[row][col] = 0;
		num++;
	}
	output[row][col] = 0;
	return 0;
}

int ft_solving(int** input, int** output, int n)
{
	int position[2];

	position[0] = 0;
	position[1] = 0;
	if (ft_solve(input, output, 0, 0, n))
		ft_print_view(input, output , n);
	else
		return (0);
	return (1);
}


	

