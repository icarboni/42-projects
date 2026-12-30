/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 18:10:16 by icarboni          #+#    #+#             */
/*   Updated: 2024/07/02 19:17:55 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

extern int	g_status;

static char	**expand_cmd(char **args, t_command *cmd)
{
	char	**subsplit;
	int		i;
	int		quotes[2];
	char	*env;

	i = -1;
	while (args && args[++i])
	{
		args[i] = expand_vars(args[i], quotes, cmd);
		env = ft_get_env("HOME", cmd->envp);
		args[i] = expand_path(args[i], -1, quotes, env);
		subsplit = ft_cmdsubsplit(args[i], "<|>");
		ft_matrix_replace_in(&args, subsplit, i);
		i += ft_matrixlen(subsplit) - 1;
		ft_free_matrix(&subsplit);
	}
	return (args);
}

int	ft_execute(t_command *cmd)
{
	int	is_exit;
	int	i;

	is_exit = 0;
	i = ft_lstsize(cmd->sub_cmds);
	g_status = builtin(cmd, cmd->sub_cmds, &is_exit);
	while (i-- > 0)
		waitpid(-1, &g_status, 0);
	if (!is_exit && g_status == 13)
		g_status = 0;
	if (g_status > 255)
		g_status = g_status / 255;
	if (is_exit)
	{
		ft_lstclear(&cmd->sub_cmds, free_content);
		return (0);
	}
	return (1);
}

int	ft_parser(char *input, t_command *cmd)
{
	char	**split;
	char	**expanded;

	split = ft_cmd_split(input);
	free(input);
	if (!split)
	{
		ft_perror(QUOTE, NULL, 1);
		return (0);
	}
	expanded = expand_cmd(split, cmd);
	cmd->sub_cmds = fill_nodes(expanded);
	ft_free_matrix(&expanded);
	if (!cmd->sub_cmds)
		return (0);
	return (1);
}
