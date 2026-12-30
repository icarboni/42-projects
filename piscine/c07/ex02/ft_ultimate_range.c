/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ultimate_range.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/25 19:06:36 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 20:23:41 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int	ft_ultimate_range(int **range, int min, int max)
{
	int		num;
	int		c;
	int		*buf;

	if (min >= max)
	{
		*range = 0;
		return (0);
	}
	c = 0;
	num = max - min;
	buf = (int *)malloc(num * sizeof(int));
	if (!buf)
	{
		*range = 0;
		return (-1);
	}
	*range = buf;
	while (c < num)
	{
		buf[c] = min + c;
		c++;
	}
	return (num);
}
