/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/16 01:49:32 by lguisado          #+#    #+#             */
/*   Updated: 2024/06/27 19:53:55 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	builtin(t_command *cmd, t_list *sub_cmds, int *is_exit)
{
	char	**s;

	while (sub_cmds)
	{
		s = ((t_mini *)sub_cmds->content)->full_cmd;
		if (s)
		{
			if (ft_strcmp(*s, "exit"))
				g_status = ft_exit(sub_cmds, is_exit);
			else if (!sub_cmds->next && ft_strcmp(*s, "cd"))
				g_status = ft_cd(cmd);
			else if (!sub_cmds->next && ft_strcmp(*s, "export"))
				g_status = ft_export(cmd);
			else if (!sub_cmds->next && ft_strcmp(*s, "unset"))
				g_status = ft_unset(cmd);
			else
			{
				signal(SIGINT, SIG_IGN);
				signal(SIGQUIT, SIG_IGN);
				exec_cmd(cmd, sub_cmds);
			}
		}
		sub_cmds = sub_cmds->next;
	}
	return (g_status);
}

int	is_builtin(t_mini *n)
{
	if (!n->full_cmd)
		return (0);
	if ((n->full_cmd && ft_strchr(*n->full_cmd, '/')) ||
		(n->full_path && ft_strchr(n->full_path, '/')))
		return (0);
	if (ft_strcmp(*n->full_cmd, "pwd") ||
		ft_strcmp(*n->full_cmd, "env") ||
		ft_strcmp(*n->full_cmd, "cd") ||
		ft_strcmp(*n->full_cmd, "export") ||
		ft_strcmp(*n->full_cmd, "unset") ||
		ft_strcmp(*n->full_cmd, "echo") ||
		ft_strcmp(*n->full_cmd, "exit"))
		return (1);
	return (0);
}

int	ft_cd(t_command *cmd)
{
	char	**str[2];
	char	*aux;

	g_status = 0;
	str[0] = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	// printf("str[0]: %s\n", str[0][1]);
	aux = ft_get_env("HOME", cmd->envp);
	// printf("aux: %s\n", aux);
	if (!aux)
		aux = ft_strdup("");
	str[1] = ft_extend_matrix(NULL, aux);
	free(aux);
	aux = getcwd(NULL, 0);
	// printf("aux: %s\n", aux);
	str[1] = ft_extend_matrix(str[1], aux);
	// ft_print_matrix(str[1]);
	free(aux);
	cd_error(str);
	// ft_print_matrix(str[1]);
	if (!g_status)
		cmd->envp = ft_setenv("OLDPWD", str[1][1], cmd->envp);
	aux = getcwd(NULL, 0);
	// printf("aux: %s\n", aux);
	if (!aux)
		aux = ft_strdup("");
	str[1] = ft_extend_matrix(str[1], aux);
	// ft_print_matrix(str[1]);
	free(aux);
	cmd->envp = ft_setenv("PWD", str[1][2], cmd->envp);
	ft_free_matrix(&str[1]); // FREE LGUISADO
	return (g_status);
}

int	ft_pwd(void)
{
	char	*buf;

	buf = getcwd(NULL, 0);
	ft_putendl_fd(buf, 1);
	free(buf);
	return (0);
}

static int ft_check_arg_n(char *str)
{
	int	j;

	j = 1;
	if (str[0] == '-')
	{
		while (str[j] == 'n')
		{
			j++;
			if (str[j] == '\0')
				return (1);
			
		}
	}
	return (0);
}

int	ft_echo(t_list *sub_cmds)
{
	int		newline;
	int		i;
	char	**argv;
	t_mini	*node;

	i = 0;
	newline = 0;
	node = sub_cmds->content;
	argv = node->full_cmd;
	while (argv && argv[++i])
	{
		if (((i == 1 || newline > 0) && (i == newline + 1))
			&& ft_check_arg_n(argv[i]))
			newline++;
		else
		{
				ft_putstr_fd(argv[i], 1);
				if (argv[i + 1])	
					ft_putchar_fd(' ', 1);
		}
	}
	if (!newline)
		ft_putchar_fd('\n', 1);
	return (0);
}
