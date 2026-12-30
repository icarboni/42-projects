/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/25 15:46:27 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 19:03:13 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	ft_strlen(char *str)
{
	int	c;

	c = 0;
	while (str[c] != '\0')
	{
		c++;
	}
	return (c);
}

char	*ft_strdup(char *src)
{
	char	*res;
	int		len;
	int		c;

	c = 0;
	len = ft_strlen(src);
	res = (char *)malloc((len + 1) * sizeof(char));
	while (src[c] != '\0')
	{
		res[c] = src[c];
		c++;
	}
	res[c] = '\0';
	return (res);
}
