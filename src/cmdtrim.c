/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmdtrim.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/28 15:28:36 by aperez-b          #+#    #+#             */
/*   Updated: 2024/06/15 22:35:26 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static int*	ft_init_counters(int size)
{
	int	i;
	int* counter;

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
	ft_printf("ft_count_words cmdtrim\n");
	//int		q[2];

	// q[0] = 0;
	// q[1] = 0;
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
				return (-1);
		}
		else
			i[0]++;
	}
	free(q);
	return (i[1]);
}

static char	**ft_fill_array(char **aux, char const *s)
{
	ft_printf("ft_fill_array  cmdtrim\n");
	int		s_len;
	// int		q[2];

	// q[0] = 0;
	// q[1] = 0;
	int		*q;
	int		*i;
	q = ft_init_counters(2);
	i = ft_init_counters(3);
	s_len = ft_strlen(s);
	while (s[i[0]])
	{
		// tiene sentido? podemos quitar el segundo condicional?
		while (s[i[0]] == ' ' && s[i[0]] != '\0')
			i[0]++;
		i[1] = i[0];
		while ((s[i[0]] != ' ' || q[0] || q[1]) && s[i[0]])
		{
			q[0] = (q[0] + (!q[1] && s[i[0]] == '\'')) % 2;
			q[1] = (q[1] + (!q[0] && s[i[0]] == '\"')) % 2;
			i[0]++;
		}
		if (i[1] >= s_len)
			aux[i[2]++] = "\0";
		else
			aux[i[2]++] = ft_substr(s, i[1], i[0] - i[1]);
	}
	free(q);
	free(i);
	return (aux);
}

char	**ft_cmdtrim(char const *str)
{
	ft_printf("ft_cmdtrim\n");
	char	**aux;   
	int		nwords;
	// int		i[3];
	// int		counts[2];

	// i[0] = 0;
	// i[1] = 0;
	// i[2] = 0;
	// counts[0] = 0;
	// counts[1] = 0;
	int		*counts;
	counts = ft_init_counters(2);
	if (!str)
		return (NULL);
	nwords = ft_count_words(str, counts);
	if (nwords == -1)
		return (NULL);
	aux = malloc((nwords + 1) * sizeof(char *));
	if (aux == NULL)
		return (NULL);
	aux = ft_fill_array(aux, str);
	aux[nwords] = NULL;
	return (aux);
}
