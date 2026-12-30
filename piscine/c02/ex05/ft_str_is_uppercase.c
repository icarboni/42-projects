/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_is_uppercase.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/15 16:18:12 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/15 20:09:45 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	ft_str_is_uppercase(char *str)
{
	int	c;

	c = 0;
	if (str[0] == '\0')
	{
		return (1);
	}
	else
	{
		while (str[c] != '\0')
		{
			if (!(str[c] >= 65 && str[c] <= 90))
			{
				return (0);
			}
			c++;
		}
		return (1);
	}
}
