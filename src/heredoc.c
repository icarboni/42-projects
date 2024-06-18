/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 20:49:18 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/18 17:44:42 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

// char *ft_expand_heredoc(char *str)
// {
	
// }

char	*get_here_str(char *limit, char *warn)
{
	char *str1;
	char *str2;
	int is_limit;
;
	str2 = NULL;
	is_limit = 0;
	str1 = readline("> ");
	str1 = ft_strjoin(str1, "\n");
	while (g_status != 130 && (!str1 || !is_limit))
	{
		str2 = ft_strjoin(str2, str1);
		free(str1);
		str1 = readline("> ");
		if (!str1)
		{
			printf("%s (wanted `%s\')\n", warn, limit);
			free(str2);
			break ;
		}
		is_limit = ft_strcmp(str1, limit);
		str1 = ft_strjoin(str1, "\n");
	}
	free(str1);
	return (str2);
}

int	get_here_doc(char *str[2], char *aux[2])
{
	int		fd[2];

	g_status = 0;
	if (pipe(fd) == -1)
	{
		ft_perror(PIPERR, NULL, 1);
		return (-1);
	}
	str[1] = get_here_str(aux[0], aux[1]);
	if (str[1])
		write(fd[WRITE_END], str[1], ft_strlen(str[1]));
	free(str[1]);
	close(fd[WRITE_END]);
	if (g_status == 130)
	{
		close(fd[READ_END]);
		return (-1);
	}
	return (fd[READ_END]);
}
