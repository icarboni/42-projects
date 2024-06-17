/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 18:10:16 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/17 21:21:11 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

// static int ft_single_invalid_var(char *str, t_command *cmd)
// {
// 	char *aux;
// 	char *env_value;
	
// 	if (str && str[0] == '$' && str[1] != '?' && str[1] == '\0')
// 	{
// 		aux = ft_substr(str, 1, ft_strlen(str) - 1);
// 		if (ft_strchars_i(aux, " :$-|><%^?!\"\'") != -1)
// 			return (0);
// 		env_value = ft_get_env(aux, cmd->envp);
// 		if (!env_value)
// 		{
// 			g_status = 0;
// 			free(aux);
// 			return (1);
// 		}
// 	}
// 	return (0);
// }



static char	**expand_cmd(char **args, t_command *cmd)
{
	char	**subsplit;
	int		i;
	int		quotes[2];
	char 	*env;

	i = -1;
	// if (ft_single_invalid_var(args[0], cmd))
	// {
	// 	args = ft_remove_first_elem_matrix(args);
	// }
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

int ft_execute(char **args, t_command *cmd)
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
		ft_print_matrix(cmd->envp);
		ft_free_matrix(&args);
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
