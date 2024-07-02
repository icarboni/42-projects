/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/16 01:49:32 by lguisado          #+#    #+#             */
/*   Updated: 2024/07/02 19:17:15 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

extern int	g_status;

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

void	*exec_cmd(t_command *cmd, t_list *sub_cmds)
{
	int		fd[2];

	get_cmd(cmd, sub_cmds);
	if (pipe(fd) == -1)
		return (ft_perror(PIPERR, NULL, 1));
	if (!check_to_fork(cmd, sub_cmds, fd))
		return (NULL);
	close(fd[WRITE_END]);
	if (sub_cmds->next && !((t_mini *)sub_cmds->next->content)->infile)
		((t_mini *)sub_cmds->next->content)->infile = fd[READ_END];
	else
		close(fd[READ_END]);
	if (((t_mini *)sub_cmds->content)->infile > 2)
		close(((t_mini *)sub_cmds->content)->infile);
	if (((t_mini *)sub_cmds->content)->outfile > 2)
		close(((t_mini *)sub_cmds->content)->outfile);
	return (NULL);
}

static char	**ft_extend_and_free(char **mat, char *aux)
{
	char	**str;

	str = ft_extend_matrix(mat, aux);
	free(aux);
	return (str);
}

static int	ft_count_cd_args(t_command *cmd)
{
	int		i;
	char	**str;

	i = 0;
	str = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	while (str[i])
		i++;
	if (i > 2)
	{
		ft_perror2(ARGS, "", 1);
		return (0);
	}
	return (1);
}

int	ft_cd(t_command *cmd)
{
	char	**str[2];
	char	*aux;	

	g_status = 0;
	if (!ft_count_cd_args(cmd))
		return (1);
	str[0] = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	aux = ft_get_env("HOME", cmd->envp);
	if (!aux)
		aux = ft_strdup("");
	str[1] = ft_extend_and_free(NULL, aux);
	aux = getcwd(NULL, 0);
	str[1] = ft_extend_and_free(str[1], aux);
	cd_error(str);
	if (!g_status)
		cmd->envp = ft_setenv("OLDPWD", str[1][1], cmd->envp);
	aux = getcwd(NULL, 0);
	if (!aux)
		aux = ft_strdup("");
	str[1] = ft_extend_and_free(str[1], aux);
	cmd->envp = ft_setenv("PWD", str[1][2], cmd->envp);
	ft_free_matrix(&str[1]);
	return (g_status);
}
