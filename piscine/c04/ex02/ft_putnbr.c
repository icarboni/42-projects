/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/19 21:51:22 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/24 19:34:02 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putstr(char *str)
{
	int	c;

	c = 0;
	while (str[c] != '\0')
	{
		write(1, &str[c], 1);
		c++;
	}
}

int	ft_digits_count(int n)
{
	int	c;

	c = 0;
	while (n > 9)
	{
		n = n / 10;
		c++;
	}
	return (c);
}

int	ft_exp(int d)
{
	int	c;

	c = 1;
	while (d > 0)
	{
		c = c * 10;
		d--;
	}
	return (c);
}

void	ft_putnbr(int nb)
{
	int		d;
	int		t;
	int		e;

	if (nb == 0)
		ft_putchar('0');
	else if (nb == -2147483648)
		write(1, "-2147483648", 11);
	else
	{
		if (nb < 0)
		{
			ft_putchar('-');
			nb = nb * (-1);
		}
		d = ft_digits_count(nb);
		while (d >= 0)
		{
			e = ft_exp(d);
			t = nb / e;
			nb = nb - (e * t);
			ft_putchar(t + 48);
			d--;
		}
	}
}
