/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_recursive_power.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/29 13:35:47 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/30 11:28:11 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_recursive_power(int nb, int power)
{
	int	e;

	e = 1;
	if (power == 0)
		return (1);
	if (power < 0)
		return (0);
	else
		return (nb * (ft_recursive_power(nb, power - 1)));
}
