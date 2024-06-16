/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:44 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 21:30:59 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int g_status = 0;

// extern int	g_status;

// void   init_shell(t_shell *shell)
// {
// 	(void)shell;
// }

static int	check_input(char *input)
{
	if (!input)
	{
		printf("exit\n");
		return (0);
	}
	if (input[0] != '\0')
		add_history(input);
	return (1);
}


// static t_command	init_vars(t_command cmd, char **argv)
// {
// 	char	*num;
// 	char	*str;

// 	str = getcwd(NULL, 0);
// 	cmd.envp = ft_setenv("PWD", str, cmd.envp, 3);
// 	free(str);
// 	str = ft_getenv("SHLVL", cmd.envp, 5);
// 	if (!str || ft_atoi(str) <= 0)
// 		num = ft_strdup("1");
// 	else
// 		num = ft_itoa(ft_atoi(str) + 1);
// 	free(str);
// 	cmd.envp = ft_setenv("SHLVL", num, cmd.envp, 5);
// 	free(num);
// 	str = ft_getenv("PATH", cmd.envp, 4);
// 	if (!str)
// 		cmd.envp = ft_setenv("PATH", \
// 		"/usr/local/sbin:/usr/local/bin:/usr/bin:/bin", cmd.envp, 4);
// 	free(str);
// 	str = ft_getenv("_", cmd.envp, 1);
// 	if (!str)
// 		cmd.envp = ft_setenv("_", argv[0], cmd.envp, 1);
// 	free(str);
// 	return (cmd);
// }
static t_command	init_command(char **argv, char **envp)
{
	(void)argv;
	t_command	command;

	command.sub_cmds = NULL;
	command.envp = ft_dup_matrix(envp);
	
	// command = init_vars(command, argv);
	return (command);
}

static void handle_cmd(t_command *cmd)
{
	t_mini	*n;
	
	if (cmd && cmd->sub_cmds)
		n = cmd->sub_cmds->content;
	if (cmd && cmd->sub_cmds && n && n->full_cmd && ft_lstsize(cmd->sub_cmds) == 1)
		cmd->envp = ft_setenv("_", n->full_cmd[ft_matrixlen(n->full_cmd) - 1], \
			cmd->envp, 1);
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
	(void)argc;
	char				*str;
	char				*input;
	t_command			cmd;
	char				**split;

	cmd = init_command(argv, envp);
	//printf("command: %s\n", cmd.envp[0]);
	while (1)
	{
		signal(SIGINT, handle_sigint);
		signal(SIGQUIT, SIG_IGN);
		str = ft_get_cmd(envp);
		input = readline(str);
		free(str);
		if (!check_input(input))
			break ;
		split = ft_parser(input, &cmd);
		if (split) {
			if (!ft_execute(split, &cmd))
				break ;
		}
		handle_cmd(&cmd);
	}
	exit(g_status);
}
