/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lguisado <lguisado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 18:10:16 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 02:26:13 by lguisado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

// extern int	g_status;

static char	**split_all(char **args, t_command *cmd)
{
	ft_printf("split_all\n");
	char	**subsplit;
	int		i;
	int		quotes[2];

	i = -1;
	while (args && args[++i])
	{
		args[i] = expand_vars(args[i], -1, quotes, cmd);
		args[i] = expand_path(args[i], -1, quotes, \
			ft_getenv("HOME", cmd->envp, 4));
		subsplit = ft_cmdsubsplit(args[i], "<|>");
		ft_matrix_replace_in(&args, subsplit, i);
		i += ft_matrixlen(subsplit) - 1;
		ft_free_matrix(&subsplit);
	}
	return (args);
}

static void *ft_execute(char **args, t_command *cmd)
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
		return (NULL);
	}
	return (cmd);
}

static void	*parse_args(char **args, t_command *cmd)
{
	ft_printf("parse_args\n");
	
	cmd->sub_cmds = fill_nodes(split_all(args, cmd), -1);
	if (!cmd->sub_cmds)
		return (cmd);
	// while(cmd->sub_cmds)
	// {
	// 	t_mini	*node = cmd->sub_cmds->content;
	// 	ft_printf("----- full_cmd: %s\n", node->full_cmd[0]);
	// 	ft_printf("----- full_cmd: %s\n", node->full_cmd[1]);
	// 	cmd->sub_cmds = cmd->sub_cmds->next;
	// }
	return (cmd);
}

// --check_args
void	*ft_parser(char *out, t_command *cmd)
{
	ft_printf("ft_parser\n");
	char	**a;
	t_mini	*n;

	if (!out)
	{
		printf("exit\n");
		return (NULL);
	}
	if (out[0] != '\0')
		add_history(out);
	a = ft_cmdtrim(out);
	free(out);
	if (!a)
		ft_perror(QUOTE, NULL, 1);
	if (!a)
		return ("");
	cmd = parse_args(a, cmd);
	//sacar de aqui a una funcion execute
	cmd = ft_execute(a, cmd);
	if (cmd && cmd->sub_cmds)
		n = cmd->sub_cmds->content;
	if (cmd && cmd->sub_cmds && n && n->full_cmd && ft_lstsize(cmd->sub_cmds) == 1)
		cmd->envp = ft_setenv("_", n->full_cmd[ft_matrixlen(n->full_cmd) - 1], \
			cmd->envp, 1);
	if (cmd && cmd->sub_cmds)
		ft_lstclear(&cmd->sub_cmds, free_content);
	return (cmd);
}
