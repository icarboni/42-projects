/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_node.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 18:50:15 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/17 18:52:31 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static t_mini	*mini_init(void)
{
	t_mini	*mini;

	mini = malloc(sizeof(t_mini));
	if (!mini)
		return (NULL);
	mini->full_cmd = NULL;
	mini->full_path = NULL;
	mini->infile = STDIN_FILENO;
	mini->outfile = STDOUT_FILENO;
	return (mini);
}

static t_mini *get_params(t_mini *node, char **args, char** trimmed, int *i)
{
	if (args[*i])
	{
		if (args[*i][0] == '>' && args[*i + 1] && args[*i + 1][0] == '>')
			node = get_outfile2(node, trimmed, i);
		else if (args[*i][0] == '>')
			node = get_outfile1(node, trimmed, i);
		else if (args[*i][0] == '<' && args[*i + 1] && \
			args[*i + 1][0] == '<')
			node = get_infile2(node, trimmed, i);
		else if (args[*i][0] == '<')
			node = get_infile1(node, trimmed, i);
		else if (args[*i][0] != '|')
			node->full_cmd = ft_extend_matrix(node->full_cmd, trimmed[*i]);
		else
		{
			ft_perror(PIPENDERR, NULL, 2);
            *i = -2;
		}
        return (node);
	}
	ft_perror(PIPENDERR, NULL, 2);
    *i = -2;
    return (node);
}

static char	**get_trimmed(char **args)
{
	char	**temp;
	char	*aux;
	int		j;

	j = -1;
	temp = ft_dup_matrix(args);
	while (temp && temp[++j])
	{
		aux = ft_strtrim_all(temp[j], 0, 0);
		free(temp[j]);
		temp[j] = aux;
	}
	return (temp);
}

static t_list	*stop_fill(t_list *cmds, char **args, char **temp)
{
	ft_lstclear(&cmds, free_content);
	ft_free_matrix(&temp);
	ft_free_matrix(&args);
	return (NULL);
}

static void ft_add_node(char **args, int *i, t_list **list, t_list **last_elem)
{
	if (*i == 0 || (args[*i][0] == '|' && args[*i + 1] && args[*i + 1][0]))
		{
			*i += args[*i][0] == '|';
			ft_lstadd_back(*(&list), ft_lstnew(mini_init()));
			*last_elem = ft_lstlast(*list);
		}
}

t_list	*fill_nodes(char **args)
{
	int 	i;
	t_list	*list;
	t_list 	*last_elem;
	char	**trimmed;

	i = 0;
	// if (!args)
	// 	return (NULL);
	list = NULL;
	trimmed = get_trimmed(args);    
	while (args[i])
	{
	    last_elem = ft_lstlast(list);
		ft_add_node(args, &i, &list, &last_elem);
        last_elem->content = get_params(last_elem->content, args, trimmed, &i);
        if (i < 0)
			return (stop_fill(list, args, trimmed));
		if (!args[i])
			break ;
		i++;
	}
	ft_free_matrix(&trimmed);
	ft_free_matrix(&args);
	return (list);
}
