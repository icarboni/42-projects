/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/22 20:36:06 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/27 12:56:56 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <limits.h>

int	ft_strcmp(char *s1, char *s2)
{
	int	c;

	c = 0;
	while (s1[c] == s2[c] && s1[c] != '\0' && s2[c] != '\0')
	{
		c++;
	}
	return (s1[c] - s2[c]);
}

int	ft_strlen(char *str)
{
	int	c;

	c = 0;
	while (str[c] != '\0' && (str[c] >= '0' && str[c] <= '9'))
		c++;
	return (c);
}

int	ft_move_pointer(char **str)
{
	int	c;

	c = 0;
	while (*str[0] == ' '
		|| (*str[0] >= 9 && *str[0] <= 13))
	{
		(*str)++;
	}
	while (*str[0] == '+' || *str[0] == '-')
	{
		if (*str[0] == '-')
			c++;
		(*str)++;
	}
	return (c);
}

int	ft_exp(int n)
{
	int	e;

	e = 1;
	while (n > 0)
	{
		e = e * 10;
		n--;
	}
	return (e);
}

int	ft_atoi(char *str)
{
	int	len;
	int	less;
	int	num;
	int	n;
	int	i;

	num = 0;
	i = 0;
	less = ft_move_pointer(&str);
	len = ft_strlen(str);
	if ((less % 2 != 0) && !ft_strcmp("2147483648", str))
		num = -2147483648;
	else
	{
		while (str[i] != '\0' && (str[i] >= '0' && str[i] <= '9'))
		{
			n = str[i] - '0';
			len--;
			num = num + (ft_exp(len) * n);
			i++;
		}
		if (less % 2 != 0)
			num = num * (-1);
	}
	return (num);
}
