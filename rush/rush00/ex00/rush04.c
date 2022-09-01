/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush04.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/13 13:25:42 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/14 18:06:43 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	rush(int x, int y);
void	ft_putchar(char c);
int	g_x; //columnas
int	g_y; //lineas

void	row_print(char c1, char c2, char c3)
{
	int	column;

	column = 0;
	ft_putchar(c1);
	column++;
	while (column < (g_x - 1))
	{
		ft_putchar(c2);
		column++;
	}
	if (g_x > 1)
	{
		ft_putchar(c3);
	}
	ft_putchar('\n');
}

void	rowcheck(void)
{
	int	row;

	row = 0;
	while (row < g_y)
	{
		if (row == 0)
		{
			row_print ('A', 'B', 'C');
		}
		else if (row == (g_y - 1))
		{
			row_print ('C', 'B', 'A');
		}
		else
		{
			row_print('B', ' ', 'B');
		}
		row++;
	}
}

void	rush(int x, int y)
{
	g_x = x;
	g_y = y;
	if (x == 0 || y == 0)
	{
		return ;
	}
	else
	{
		rowcheck();
	}
}
