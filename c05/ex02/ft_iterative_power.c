/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_iterative_power.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/29 13:31:37 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/30 11:42:05 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_iterative_power(int nb, int power)
{
	int	e;

	if (power == 0 && nb == 0)
		return (1);
	if (power < 0)
		return (0);
	e = 1;
	while (power > 0)
	{
		e = e * nb;
		power--;
	}
	return (e);
}
