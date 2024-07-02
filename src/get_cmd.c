/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/16 02:08:42 by lguisado          #+#    #+#             */
/*   Updated: 2024/07/02 16:56:23 by icarboni         ###   ########.fr       */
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

static void	cmd_full_path(t_mini *n, char ***s)
{
	*s = ft_split(*n->full_cmd, '/');
	n->full_path = ft_strdup(*n->full_cmd);
	free(n->full_cmd[0]);
	n->full_cmd[0] = ft_strdup(s[0][ft_matrixlen(*s) - 1]);
	ft_free_matrix(s);
}

static int cmd_not_path_builtin(t_mini *n, char ***s, char *path)
{
	if (!is_builtin(n) && !path)
	{
		ft_perror(NDIR, *n->full_cmd, 127);
		return (0);
	}
	*s = ft_split(path, ':');
	n->full_path = find_command(*s, *n->full_cmd, n->full_path);
	ft_free_matrix(s);
	if (!n->full_path || !n->full_cmd[0] || !n->full_cmd[0][0])
		ft_perror(NCMD, *n->full_cmd, 127);
	return (1);
}

static int	cmd_checks(t_command *cmd, t_mini *n, char ***s)
{
	char	*path;
	
	path = ft_get_env("PATH", cmd->envp);
	if (ft_strchr(*n->full_cmd, '/'))
		cmd_full_path(n, s);
	else if (!is_builtin(n))
	{
		if (!cmd_not_path_builtin(n, s, path))
		{
			free(path);	
			return (0);
		}
	}
	free(path);
	return (1);
}

void	get_cmd(t_command *cmd, t_list *sub_cmds)
{
	t_mini	*n;
	DIR		*dir;
	char 	**s;

	n = sub_cmds->content;
	if (n && n->full_cmd)
		dir = opendir(*n->full_cmd);
	if (!dir)
	{
		if (!cmd_checks(cmd, sub_cmds->content, &s))
			return ;
	}
	else if (!is_builtin(n) && n)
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
