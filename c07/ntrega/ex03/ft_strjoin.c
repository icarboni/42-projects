/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/25 19:48:40 by icarboni          #+#    #+#             */
/*   Updated: 2022/09/01 20:56:39 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	ft_strlen(char *str)
{
	int	c;

	c = 0;
	while (str[c])
	{
		c++;
	}
	return (c);
}

char	*ft_strcpy(char *dest, char *src)
{
	int	c;

	c = 0;
	while (src[c] != '\0')
	{
		dest[c] = src[c];
		c++;
	}
	dest[c] = '\0';
	return (dest);
}

int	ft_final_length(char **strs, int size, int sep_len)
{
	int	tot_len;
	int	i;

	tot_len = 0;
	i = 0;
	while (i < size)
	{
		tot_len += ft_strlen(strs[i]);
		tot_len += sep_len;
		i++;
	}
	tot_len -= sep_len;
	return (tot_len);
}

char	*ft_strjoin(int size, char **strs, char *sep)
{
	int		tot_lenght;
	int		i;
	char	*s;
	char	*res;

	i = 0;
	if (size == 0)
		return ((char *)malloc(sizeof(char)));
	tot_lenght = ft_final_length(strs, size, ft_strlen(sep));
	s = (char *)malloc((tot_lenght + 1) * sizeof(char));
	res = s;
	if (!res)
		return (0);
	while (i < size)
	{
		ft_strcpy(res, strs[i]);
		res += ft_strlen(strs[i]);
		if (i++ < size - 1)
		{
			ft_strcpy(res, sep);
			res += ft_strlen(sep);
		}
	}
	*res = '\0';
	return (s);
}
