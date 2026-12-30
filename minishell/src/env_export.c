/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_export.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 22:01:38 by icarboni          #+#    #+#             */
/*   Updated: 2024/07/02 19:02:06 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static int	ft_check_identifier(char *identifier)
{
	int	i;

	i = 0;
	if (!ft_isalpha(identifier[i]) && identifier[i] != '_')
	{
		free(identifier);
		ft_perror2(IDENTIFIER, "export", 1);
		return (0);
	}
	while (identifier[++i])
	{
		if (!ft_isalnum(identifier[i]) && identifier[i] != '_')
		{
			free(identifier);
			ft_perror2(IDENTIFIER, "export", 1);
			return (0);
		}
	}
	free(identifier);
	return (1);
}

static int	ft_export_checks(char *arg, t_command *cmd)
{
	char	*identifier;
	int		pos;

	if (ft_strchr_i(arg, '=') < 0)
		identifier = ft_strdup(arg);
	else
		identifier = ft_substr(arg, 0, ft_strchr_i(arg, '='));
	if (!ft_check_identifier(identifier))
		return (1);
	pos = var_in_envp(arg, cmd->envp);
	if (pos > 0)
	{
		free(cmd->envp[pos]);
		cmd->envp[pos] = ft_strdup(arg);
	}
	else if (pos == 0)
		cmd->envp = ft_extend_matrix(cmd->envp, arg);
	return (0);
}

int	ft_export(t_command *cmd)
{
	int		i;
	char	**args;

	args = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	if (ft_matrixlen(args) >= 2)
	{
		i = 1;
		while (args[i])
		{
			if (ft_export_checks(args[i], cmd))
				return (1);
			i++;
		}
	}
	return (0);
}
