/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/16 01:49:32 by lguisado          #+#    #+#             */
/*   Updated: 2024/06/28 17:58:49 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	ft_pwd(void)
{
	char	*buf;

	buf = getcwd(NULL, 0);
	ft_putendl_fd(buf, 1);
	free(buf);
	return (0);
}

static int	ft_check_arg_n(char *str)
{
	int	j;

	j = 1;
	if (str[0] == '-')
	{
		while (str[j] == 'n')
		{
			j++;
			if (str[j] == '\0')
				return (1);
		}
	}
	return (0);
}

int	ft_echo(t_list *sub_cmds)
{
	int		newline;
	int		i;
	char	**argv;
	t_mini	*node;

	i = 0;
	newline = 0;
	node = sub_cmds->content;
	argv = node->full_cmd;
	while (argv && argv[++i])
	{
		if (((i == 1 || newline > 0) && (i == newline + 1))
			&& ft_check_arg_n(argv[i]))
			newline++;
		else
		{
			ft_putstr_fd(argv[i], 1);
			if (argv[i + 1])
				ft_putchar_fd(' ', 1);
		}
	}
	if (!newline)
		ft_putchar_fd('\n', 1);
	return (0);
}
