/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 20:49:18 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/17 20:49:23 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

// char *ft_expand_heredoc(char *str)
// {
	
// }

char	*get_here_str(char *str[2], char *limit, char *warn)
{
	int is_limit;

	while (g_status != 130 && (!str[0] || !is_limit))
	{
		str[1] = ft_strjoin(str[1], str[0]);
		free(str[0]);
		str[0] = readline("> ");
		if (!str[0])
		{
			printf("%s (wanted `%s\')\n", warn, limit);
			break ;
		}
		is_limit = ft_strcmp(str[0], limit);
		str[0] = ft_strjoin(str[0], "\n");
	}
	free(str[0]);
	return (str[1]);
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
	str[1] = get_here_str(str, aux[0], aux[1]);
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
