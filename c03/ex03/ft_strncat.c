/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/18 01:33:07 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/19 22:56:35 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

char	*ft_strncat(char *dest, char *src, unsigned int nb)
{
	int				c1;
	unsigned int	c2;

	c1 = 0;
	c2 = 0;
	while (dest[c1] != '\0')
	{
		c1++;
	}
	while (src[c2] != '\0' && c2 < nb)
	{
		dest[c1] = src[c2];
		c1++;
		c2++;
	}
	dest[c1] = '\0';
	return (dest);
}
