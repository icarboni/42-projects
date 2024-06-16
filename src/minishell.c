/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:44 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 15:29:12 by icarboni         ###   ########.fr       */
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


static t_command	init_vars(t_command prompt, char **argv)
{
	char	*num;
	char	*str;

	str = getcwd(NULL, 0);
	prompt.envp = ft_setenv("PWD", str, prompt.envp, 3);
	free(str);
	str = ft_getenv("SHLVL", prompt.envp, 5);
	if (!str || ft_atoi(str) <= 0)
		num = ft_strdup("1");
	else
		num = ft_itoa(ft_atoi(str) + 1);
	free(str);
	prompt.envp = ft_setenv("SHLVL", num, prompt.envp, 5);
	free(num);
	str = ft_getenv("PATH", prompt.envp, 4);
	if (!str)
		prompt.envp = ft_setenv("PATH", \
		"/usr/local/sbin:/usr/local/bin:/usr/bin:/bin", prompt.envp, 4);
	free(str);
	str = ft_getenv("_", prompt.envp, 1);
	if (!str)
		prompt.envp = ft_setenv("_", argv[0], prompt.envp, 1);
	free(str);
	return (prompt);
}
static t_command	init_command(char **argv, char **envp)
{
	t_command	command;

	command.sub_cmds = NULL;
	command.envp = ft_dup_matrix(envp);
	
	command = init_vars(command, argv);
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
		// signal(SIGINT, handle_sigint);
		// signal(SIGQUIT, SIG_IGN);
		str = ft_get_prompt(envp);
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


// la crtl + D para matar el proceso la gestiona readline, no tiene que usar el signal

//cuando haces crtl+d el readline devuelve null en input, ahi sale

// heredoc 
// << hola cat
// heredoc> lslaalllal
// heredoc> cat
// heredoc> hola
// lslaalllal
// cat

// << hola >> hola.txt
// heredoc> save this in the file 
// heredoc> hola