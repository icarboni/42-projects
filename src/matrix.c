/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lguisado <lguisado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 23:32:09 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 13:36:36 by lguisado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

void	ft_free_matrix(char ***m)
{
	ft_printf("ft_free_matrix\n");
	int	i;

	i = 0;
	while (m && m[0] && m[0][i])
	{
        printf("LLEGAMOS\n");
		// free(m[0][i]);
		i++;
	}
    printf("LLEGAMOS SIIIIII\n");
	if (m)
	{
		free(m[0]);
		*m = NULL;
	}
}

int	ft_matrixlen(char **m)
{
	ft_printf("ft_matrixlen\n");
	int	i;

	i = 0;
	while (m && m[i])
		i++;
	return (i);
}

char	**ft_extend_matrix(char **in, char *newstr)
{
	ft_printf("ft_extend_matrix\n");
	char	**out;
	int		len;
	int		i;

	i = -1;
	out = NULL;
	if (!newstr)
		return (in);
	len = ft_matrixlen(in);
	out = malloc(sizeof(char *) * (len + 2));
	out[len + 1] = NULL;
	if (!out)
		return (in);
	while (++i < len)
	{
		out[i] = ft_strdup(in[i]);
		if (!out[i])
		{
			ft_free_matrix(&in);
			ft_free_matrix(&out);
		}
	}
	out[i] = ft_strdup(newstr);
	ft_free_matrix(&in);
	return (out);
}

char	**ft_dup_matrix(char **m)
{
	ft_printf("ft_dup_matrix\n");
	char	**out;
	int		n_rows;
	int		i;

	i = 0;
	n_rows = ft_matrixlen(m);
	out = malloc(sizeof(char *) * (n_rows + 1));
	if (!out)
		return (NULL);
	while (m[i])
	{
		out[i] = ft_strdup(m[i]);
		if (!out[i])
		{
			ft_free_matrix(&out);
			return (NULL);
		}
		i++;
	}
	out[i] = NULL;
	return (out);
}

char	**ft_matrix_replace_in(char ***big, char **small, int n)
{
	ft_printf("ft_matrix_replace_in\n");
	char	**aux;
	int		i[3];

	i[0] = -1;
	i[1] = -1;
	i[2] = -1;
	if (!big || !*big || n < 0 || n >= ft_matrixlen(*big))
		return (NULL);
	aux = ft_calloc(ft_matrixlen(*big) + ft_matrixlen(small), sizeof(char *));
	while (aux && big[0][++i[0]])
	{
		if (i[0] != n)
			aux[++i[2]] = ft_strdup(big[0][i[0]]);
		else
		{
			while (small && small[++i[1]])
				aux[++i[2]] = ft_strdup(small[i[1]]);
		}
	}
	ft_free_matrix(big);
	*big = aux;
	return (*big);
}