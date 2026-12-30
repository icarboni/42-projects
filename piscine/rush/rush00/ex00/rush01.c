/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush01.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/14 16:39:57 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/14 18:04:02 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	rush(int x, int y);
void	ft_putchar(char c);

int	g_x;
int	g_y;

void	rowprint(char c1, char c2, char c3)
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
			rowprint ('/', '*', '\\');
		}
		else if (row == (g_y - 1))
		{
			rowprint ('\\', '*', '/');
		}
		else
		{
			rowprint('*', ' ', '*');
		}
		row++;
	}
}

void	rush(int x, int y)
{
	int	row;

	g_x = x;
	g_y = y;
	row = 0;
	if (x == 0 || y == 0)
	{
		ft_putchar('\n');
	}
	else
	{
		rowcheck();
	}
}
