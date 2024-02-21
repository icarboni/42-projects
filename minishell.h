/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:33 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/21 18:50:38 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>

typedef struct s_shell
{
	char	*last_cmd;
}	t_shell;

int	ft_strncmp(const char *s1, const char *s2, size_t n);
void	check_input(t_shell *shell);
int		ft_strlen(const char *s);

#endif