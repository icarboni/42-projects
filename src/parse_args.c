/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 18:10:16 by icarboni          #+#    #+#             */
/*   Updated: 2024/07/01 00:27:42 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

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

int	ft_execute(char **args, t_command *cmd)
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
	if (args && is_exit)
	{
		ft_lstclear(&cmd->sub_cmds, free_content);
		ft_free_matrix(&args);
		return (0);
	}
	if (args)
		ft_free_matrix(&args);
	return (1);
}

char	**ft_parser(char *input, t_command *cmd)
{
	char	**split;
	char	**expanded;

	split = ft_cmd_split(input);
	free(input);
	if (!split)
	{
		ft_perror(QUOTE, NULL, 1);
		return (NULL);
	}
	expanded = expand_cmd(split, cmd);
	cmd->sub_cmds = fill_nodes(expanded);
	ft_free_matrix(&expanded);
	if (!cmd->sub_cmds)
	{
		ft_free_matrix(&split);
		return (NULL);
	}
	return (split);
}
