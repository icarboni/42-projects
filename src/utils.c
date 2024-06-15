/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 20:16:29 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 00:46:37 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	ft_strchars_i(const char *s, char *set)
{
	int				i;

	i = 0;
	if (!s)
		return (-1);
	while (s[i] != '\0')
	{
        // if(ft_strchr(set, s[i]))
		if (s[i] == *set)
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_strjoin_nofree(char *str1, char *str2)
{
	ft_printf("ft_strjoin_nofree\n");
	char			*dest;
	unsigned int	slen;

	if (!str2)
	{
		str2 = malloc(sizeof(char) * 1);
		str2[0] = '\0';
	}
	if (!str1 || !str2)
		return (0);
	slen = ft_strlen(str1) + ft_strlen(str2);
	dest = malloc(sizeof(char) * (slen + 1));
	if (!dest)
		return (0);
	ft_memcpy(dest, str1, ft_strlen(str1) + 1);
	ft_strlcat(dest, str2, slen + 1);
	return (dest);
}

char **ft_print_matrix(char **matrix)
{
	int i;

	i = 0;
	while (matrix[i])
	{
		ft_printf("----- matrix[%d]: %s\n", i, matrix[i]);
		i++;
	}
	return (matrix);
}