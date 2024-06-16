/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 18:10:16 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 17:46:03 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

// extern int	g_status;

static char	**expand_cmd(char **args, t_command *cmd)
{
	char	**subsplit;
	int		i;
	int		quotes[2];
	char 	*env;

	i = -1;
	while (args && args[++i])
	{
		args[i] = expand_vars(args[i], -1, quotes, cmd);
		env = ft_getenv("HOME", cmd->envp, 4);
		args[i] = expand_path(args[i], -1, quotes, env);
		subsplit = ft_cmdsubsplit(args[i], "<|>");
		ft_matrix_replace_in(&args, subsplit, i);
		i += ft_matrixlen(subsplit) - 1;
		ft_free_matrix(&subsplit);
	}
	return (args);
}

int ft_execute(char **args, t_command *cmd)
{
	int	is_exit;
	int	i;

	is_exit = 0;
	
	i = ft_lstsize(cmd->sub_cmds);
	g_status = builtin(cmd, cmd->sub_cmds, &is_exit, 0);
	while (i-- > 0)
		waitpid(-1, &g_status, 0);
	if (!is_exit && g_status == 13)
		g_status = 0;
	if (g_status > 255)
		g_status = g_status / 255;
	if (args && is_exit)
	{
		ft_lstclear(&cmd->sub_cmds, free_content);
		return (0);
	}
	return (1);
}

// --check_args
char	**ft_parser(char *input, t_command *cmd)
{
	char	**split;

	split = ft_cmd_split(input);
	free(input);
	if (!split)
	{
		ft_perror(QUOTE, NULL, 1);
		return (NULL);
	}
	cmd->sub_cmds = fill_nodes(expand_cmd(split, cmd));
	if (!cmd->sub_cmds)
		return (NULL);
	// while(cmd->sub_cmds)
	// {
	// 	printf("nodo: \n");
	// 	t_mini	*node = cmd->sub_cmds->content;
	// 	printf("----- full_cmd: %s\n", node->full_cmd[0]);
	// 	printf("----- full_cmd: %s\n", node->full_cmd[1]);
	// 	cmd->sub_cmds = cmd->sub_cmds->next;
	// }
	return (split);
}
