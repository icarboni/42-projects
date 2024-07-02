/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/16 01:49:32 by lguisado          #+#    #+#             */
/*   Updated: 2024/07/02 18:57:43 by icarboni         ###   ########.fr       */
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

int	is_builtin(t_mini *n)
{
	if (!n->full_cmd)
		return (0);
	if ((n->full_cmd && ft_strchr(*n->full_cmd, '/'))
		|| (n->full_path && ft_strchr(n->full_path, '/')))
		return (0);
	if (ft_strcmp(*n->full_cmd, "pwd")
		|| ft_strcmp(*n->full_cmd, "env")
		|| ft_strcmp(*n->full_cmd, "cd")
		|| ft_strcmp(*n->full_cmd, "export")
		|| ft_strcmp(*n->full_cmd, "unset")
		|| ft_strcmp(*n->full_cmd, "echo")
		|| ft_strcmp(*n->full_cmd, "exit"))
		return (1);
	return (0);
}
