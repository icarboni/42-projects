/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:44 by icarboni          #+#    #+#             */
/*   Updated: 2024/05/12 21:28:01 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

void   init_shell(t_shell *shell)
{
	(void)shell;
}

int	main()
{
	//char	*input;
	t_shell	shell;

	//init_shell(&shell);
	shell.last_cmd = "";
	while (shell.last_cmd)
	{
		shell.last_cmd = readline("icarboni");
		check_input(&shell);
		printf("You entered: %s\n", shell.last_cmd);
		free(shell.last_cmd);
	}
	return (0);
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