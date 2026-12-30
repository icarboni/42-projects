/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_comb.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/10 15:58:56 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/12 13:21:46 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_comma(void)
{
	ft_putchar(',');
	ft_putchar(' ');
}

void	ft_digits(int i, int j, int k)
{
	ft_putchar(i);
	ft_putchar(j);
	ft_putchar(k);
}

void	ft_print_comb(void)
{
	int	i;
	int	j;
	int	k;

	i = '0';
	while (i < '8')
	{	
		j = i + 1;
		while (j < '9')
		{
			k = j + 1;
			while (k <= '9')
			{
				ft_digits(i, j, k);
				if (i != '7' || j != '8' || k != '9')
				{
					ft_comma();
				}
				k++;
			}
			j++;
		}
		i++;
	}
}
