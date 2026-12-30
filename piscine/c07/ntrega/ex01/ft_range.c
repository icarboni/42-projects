/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_range.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/25 18:36:48 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 19:13:42 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int	*ft_range(int min, int max)
{
	int	*a;
	int	range;
	int	c;

	c = 0;
	if (min >= max)
		return (0);
	range = max - min;
	a = (int *)malloc(range * sizeof(int));
	if (!a)
		return (0);
	while (c < range)
	{
		a[c] = min + c;
		c++;
	}
	return (a);
}
