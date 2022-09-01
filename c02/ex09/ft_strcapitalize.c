/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcapitalize.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/08/15 17:51:12 by icarboni          #+#    #+#             */
/*   Updated: 2022/08/29 12:42:36 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

char	*ft_strlowcase(char *str)
{
	int	c;

	c = 0;
	while (str[c] != '\0')
	{
		while (str[c] >= 'A' && str[c] <= 'Z')
		{
			str[c] += 32;
		}
		c++;
	}
	return (str);
}

char	*ft_strcapitalize(char *str)
{
	int	c;

	c = 0;
	ft_strlowcase(str);
	while (str[c] != '\0')
	{
		if (((str[c] >= 'a') && (str[c] <= 'z')))
		{
			if (!((str[c - 1] >= 'a') && (str[c - 1] <= 'z'))
				&& !((str[c - 1] >= 'A') && (str[c - 1] <= 'Z'))
				&& !((str[c - 1] >= '0') && (str[c - 1] <= '9')))
			str[c] -= 32;
		}
		c++;
	}
	return (str);
}
