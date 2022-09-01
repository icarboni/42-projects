/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_find_next_prime.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/30 11:22:01 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/31 11:12:58 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_sqrt(int nb)
{
	int	i1;
	int	i2;

	i1 = 1;
	i2 = 0;
	while (nb > 0)
	{
		nb = nb - i1;
		i1 += 2;
		i2++;
	}
	return (i2);
}

int	ft_is_prime(int nb)
{
	int	c;
	int	sqrt;

	c = 2;
	if (nb <= 1)
		return (0);
	else
	{
		sqrt = ft_sqrt(nb);
		while (c <= sqrt)
		{
			if ((nb % c) == 0)
				return (0);
			c++;
		}
		return (1);
	}
}

int	ft_find_next_prime(int nb)
{
	if (nb <= 2)
		return (2);
	else
	{
		while (ft_is_prime(nb) == 0)
		{
			nb++;
		}
		return (nb);
	}
}
