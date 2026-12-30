/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/18 17:16:48 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/19 23:06:39 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

unsigned int	ft_strlcat(char *dest, char *src, unsigned int size)
{
	unsigned int	l1;
	unsigned int	l2;
	unsigned int	c3;
	unsigned int	c4;

	l1 = ft_strlen(dest);
	l2 = ft_strlen(src);
	c3 = 0;
	c4 = l1;
	if (size == 0 || size <= l1)
	{
		return (l2 + size);
	}
	while ((c4 < (size - 1)) && c3 < l2)
	{
		dest[c4] = src[c3];
		c3++;
		c4++;
	}
	dest[c4] = '\0';
	return (l1 + l2);
}
