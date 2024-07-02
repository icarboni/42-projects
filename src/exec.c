/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/16 02:12:51 by lguisado          #+#    #+#             */
/*   Updated: 2024/07/02 19:17:27 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

extern int	g_status;

void	child_builtin(t_command *cmd, t_mini *n, t_list *sub_cmds)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (n->full_cmd && is_builtin(n))
	{
		if (ft_strcmp(*n->full_cmd, "pwd"))
			g_status = ft_pwd();
		else if (ft_strcmp(*n->full_cmd, "echo"))
			g_status = ft_echo(sub_cmds);
		else if (ft_strcmp(*n->full_cmd, "env"))
		{
			ft_putmatrix_fd(cmd->envp, 1, 1);
			g_status = 0;
		}
	}
	else if (n->full_cmd)
		execve(n->full_path, n->full_cmd, cmd->envp);
}

static void	*child_redir(t_list *sub_cmds, int fd[2])
{
	t_mini	*node;

	node = sub_cmds->content;
	if (node->infile != STDIN_FILENO)
	{
		if (dup2(node->infile, STDIN_FILENO) == -1)
			return (ft_perror(DUPERR, NULL, 1));
		close(node->infile);
	}
	if (node->outfile != STDOUT_FILENO)
	{
		if (dup2(node->outfile, STDOUT_FILENO) == -1)
			return (ft_perror(DUPERR, NULL, 1));
		close(node->outfile);
	}
	else if (sub_cmds->next && dup2(fd[WRITE_END], STDOUT_FILENO) == -1)
		return (ft_perror(DUPERR, NULL, 1));
	close(fd[WRITE_END]);
	return ("");
}

void	*child_process(t_command *cmd, t_list *sub_cmds, int fd[2])
{
	t_mini	*n;

	n = sub_cmds->content;
	child_redir(sub_cmds, fd);
	close(fd[READ_END]);
	child_builtin(cmd, n, sub_cmds);
	ft_lstclear(&cmd->sub_cmds, free_content);
	exit(g_status);
}

void	exec_fork(t_command *cmd, t_list *sub_cmds, int fd[2])
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		close(fd[READ_END]);
		close(fd[WRITE_END]);
		ft_perror(FORKERR, NULL, 1);
	}
	else if (!pid)
		child_process(cmd, sub_cmds, fd);
}

void	*check_to_fork(t_command *cmd, t_list *sub_cmds, int fd[2])
{
	t_mini	*n;
	DIR		*dir;

	n = sub_cmds->content;
	dir = NULL;
	if (n->full_cmd)
		dir = opendir(*n->full_cmd);
	if (n->infile == -1 || n->outfile == -1)
		return (NULL);
	if ((n->full_path && access(n->full_path, X_OK) == 0) || is_builtin(n))
		exec_fork(cmd, sub_cmds, fd);
	else if (!is_builtin(n)
		&& ((n->full_path && !access(n->full_path, F_OK)) || dir))
		g_status = 126;
	else if (!is_builtin(n) && n->full_cmd)
		g_status = 127;
	if (dir)
		closedir(dir);
	return ("");
}
