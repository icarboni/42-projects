/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_split.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lguisado <lguisado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/17 11:32:51 by icarboni          #+#    #+#             */
/*   Updated: 2024/07/02 00:56:54 by lguisado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static int	*ft_init_counters(int size)
{
	int		i;
	int		*counter;

	i = 0;
	counter = malloc(size * sizeof(int));
	while (i < size)
	{
		counter[i] = 0;
		i++;
	}
	return (counter);
}

static int	ft_count_words(const char *s, int i[2])
{
	int		*q;

	q = ft_init_counters(2);
	while (s[i[0]] != '\0')
	{
		if (s[i[0]] != ' ')
		{
			i[1]++;
			while ((s[i[0]] != ' ' || q[0]) && s[i[0]] != '\0')
			{
				if (!q[1] && (s[i[0]] == '\"' || s[i[0]] == '\''))
					q[1] = s[i[0]];
				q[0] = (q[0] + (s[i[0]] == q[1])) % 2;
				q[1] *= q[0] != 0;
				i[0]++;
			}
			if (q[0])
				return (free(q), -1);
		}
		else
			i[0]++;
	}
	free(q);
	return (i[1]);
}

static char	**ft_fill_array(char **aux, char const *s)
{
	int		*q;
	int		*i;

	q = ft_init_counters(2);
	i = ft_init_counters(3);
	while (s[i[0]])
	{
		while (s[i[0]] == ' ')
			i[0]++;
		i[1] = i[0];
		while ((s[i[0]] != ' ' || q[0] || q[1]) && s[i[0]])
		{
			q[0] = (q[0] + (!q[1] && s[i[0]] == '\'')) % 2;
			q[1] = (q[1] + (!q[0] && s[i[0]] == '\"')) % 2;
			i[0]++;
		}
		if (i[1] >= (int) ft_strlen(s))
			aux[i[2]++] = "\0";
		else
			aux[i[2]++] = ft_substr(s, i[1], i[0] - i[1]);
	}
	free(q);
	free(i);
	return (aux);
}

char	**ft_cmd_split(char const *str)
{
	char	**aux;
	int		nwords;
	int		*counts;

	counts = ft_init_counters(2);
	if (!str)
		return (free(counts), NULL);
	nwords = ft_count_words(str, counts);
	if (nwords == -1)
		return (free(counts), NULL);
	aux = malloc((nwords + 1) * sizeof(char *));
	if (aux == NULL)
		return (free(counts), NULL);
	aux = ft_fill_array(aux, str);
	aux[nwords] = NULL;
	free(counts);
	return (aux);
}
