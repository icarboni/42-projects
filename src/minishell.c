/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:44 by icarboni          #+#    #+#             */
/*   Updated: 2024/07/01 15:39:48 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	g_status = 0;

static int	check_input(char *input)
{
	if (!input)
	{
		printf("exit\n");
		free(input);
		return (0);
	}
	if (input[0] != '\0')
		add_history(input);
	return (1);
}

static t_command	init_command(char **envp)
{
	t_command	command;

	command.sub_cmds = NULL;
	command.envp = ft_dup_matrix(envp);
	return (command);
}

static void	handle_cmd(t_command *cmd)
{
	t_mini	*n;

	if (cmd && cmd->sub_cmds)
		n = cmd->sub_cmds->content;
	if (cmd && cmd->sub_cmds && n && n->full_cmd
		&& ft_lstsize(cmd->sub_cmds) == 1)
		cmd->envp = ft_setenv("_", n->full_cmd[ft_matrixlen(n->full_cmd) - 1], \
			cmd->envp);
	if (cmd && cmd->sub_cmds)
		ft_lstclear(&cmd->sub_cmds, free_content);
	return ;
}

void	handle_sigint(int sig)
{
	if (sig == SIGINT)
	{
		g_status = 130;
		ioctl(STDIN_FILENO, TIOCSTI, "\n");
		rl_replace_line("", 0);
		rl_on_new_line();
	}
}

int	main(int argc, char **argv, char **envp)
{
	char				*prompt;
	char				*input;
	t_command			cmd;

	(void) argc;
	(void) argv;
	cmd = init_command(envp);
	while (1)
	{
		signal(SIGINT, handle_sigint);
		signal(SIGQUIT, SIG_IGN);
		prompt = ft_get_prompt(envp);
		input = readline(prompt);
		free(prompt);
		if (!check_input(input))
			break ;
		if (ft_parser(input, &cmd))
			if (!ft_execute(&cmd))
				break ;
		handle_cmd(&cmd);
	}
	exit(g_status);
}
