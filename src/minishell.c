/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lguisado <lguisado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:44 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 13:39:50 by lguisado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int g_status = 0;

// extern int	g_status;

// void   init_shell(t_shell *shell)
// {
// 	(void)shell;
// }

static int	check_args(char *input)
{
	ft_printf("check_args\n");
	if (!input)
	{
		ft_printf("exit\n");
		return (0);
	}
	if (input[0] != '\0')
		add_history(input);
	return (1);
}

static t_command	init_command(char **envp)
{
	ft_printf("init_command\n");
	t_command	command;

	command.sub_cmds = NULL;
	command.envp = ft_dup_matrix(envp);
	
	// ft_getpid(&command);
	// command = init_vars(command, str, argv);
	return (command);
}

int	main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	char				*str;
	char				*input;
	t_command			command;

	command = init_command(envp);
	printf("command: %s\n", command.envp[0]);
	while (1)
	{
		// signal(SIGINT, handle_sigint);
		// signal(SIGQUIT, SIG_IGN);
		str = ft_get_prompt(envp);
		input = readline(str);
		free(str);
		if (!check_args(input))
			break ;
		if (!ft_parser(input, &command))
			break ;
		// break;
	}
	// exit(g_status);
	exit(0);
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