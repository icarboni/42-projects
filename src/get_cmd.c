/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lguisado <lguisado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/16 02:08:42 by lguisado          #+#    #+#             */
/*   Updated: 2024/07/02 00:07:57 by lguisado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static char	*find_command(char **env_path, char *cmd, char *full_path)
{
	char	*temp;
	int		i;

	i = -1;
	full_path = NULL;
	while (env_path && env_path[++i])
	{
		free(full_path);
		temp = ft_strjoin_nofree(env_path[i], "/");
		if (!temp)
			return (NULL);
		full_path = ft_strjoin(temp, cmd);
		if (!full_path)
			return (NULL);
		if (access(full_path, F_OK) == 0)
			break ;
	}
	if (!env_path || !env_path[i])
	{
		free(full_path);
		return (NULL);
	}
	return (full_path);
}

static DIR	*cmd_checks(t_command *cmd, t_mini *n, char ***s, char *path)
{
	DIR		*dir;

	dir = NULL;
	if (n && n->full_cmd)
		dir = opendir(*n->full_cmd);
	if (n && n->full_cmd && ft_strchr(*n->full_cmd, '/') && !dir)
	{
		*s = ft_split(*n->full_cmd, '/');
		n->full_path = ft_strdup(*n->full_cmd);
		free(n->full_cmd[0]);
		n->full_cmd[0] = ft_strdup(s[0][ft_matrixlen(*s) - 1]);
		ft_free_matrix(s);
	}
	else if (!is_builtin(n) && n && n->full_cmd && !dir)
	{
		path = ft_get_env("PATH", cmd->envp);
		*s = ft_split(path, ':');
		free(path);
		n->full_path = find_command(*s, *n->full_cmd, n->full_path);
		ft_free_matrix(s);
		if (!n->full_path || !n->full_cmd[0] || !n->full_cmd[0][0])
			ft_perror(NCMD, *n->full_cmd, 127);
	}
	return (dir);
}

void	get_cmd(t_command *cmd, t_list *sub_cmds, char **s, char *path)
{
	t_mini	*n;
	DIR		*dir;
	char	*env;

	n = sub_cmds->content;
	env = ft_get_env("PATH", cmd->envp);
	if (!is_builtin(n) && !env)
		ft_perror(NDIR, *n->full_cmd, 127);
	else
	{
		dir = cmd_checks(cmd, sub_cmds->content, &s, path);
		if (!is_builtin(n) && n)
		{
			if (n->full_cmd && dir)
				ft_perror(IS_DIR, *n->full_cmd, 126);
			else if (n->full_path && access(n->full_path, F_OK) == -1)
				ft_perror(NDIR, n->full_path, 127);
			else if (n->full_path && access(n->full_path, X_OK) == -1)
				ft_perror(NPERM, n->full_path, 127);
		}
		if (dir)
			closedir(dir);
	}
	free(env);
}

void	*exec_cmd(t_command *cmd, t_list *sub_cmds)
{
	int		fd[2];

	get_cmd(cmd, sub_cmds, NULL, NULL);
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
