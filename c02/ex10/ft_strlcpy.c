/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/15 18:06:39 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/17 18:43:34 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

unsigned int	ft_strlcpy(char *dest, char *src, unsigned int size)
{
	unsigned int	c;
	int				lenght;

	c = 0;
	lenght = 0;
	while (src[lenght] != '\0')
	{
		lenght++;
	}
	if (size != 0)
	{	
		while (c < (size - 1) && (src[c] != '\0'))
		{
			*(dest + c) = src[c];
			c++;
		}
		*(dest + c) = '\0';
	}
	return (lenght);
}
