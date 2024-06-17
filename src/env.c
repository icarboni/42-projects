/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 22:01:38 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/17 11:46:44 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

char	*ft_getenv(char *var, char **envp, int n)
{
	int	i;
	int	n2;

	i = 0;
	if (n < 0)
		n = ft_strlen(var); 
	while (!ft_strchr(var, '=') && envp && envp[i])
	{
		n2 = n;
		if (n2 < ft_strchr_i(envp[i], '='))
			n2 = ft_strchr_i(envp[i], '=');
		if (!ft_strncmp(envp[i], var, n2))
			return (ft_substr(envp[i], n2 + 1, ft_strlen(envp[i])));
		i++;
	}
	return (NULL);
}

char	*ft_get_env(char *key, char **envp)
{
	int	i;
	int	n;
	int	n2;

	i = 0;
	n = ft_strlen(key);
	while (!ft_strchr(key, '=') && envp && envp[i])
	{
		n2 = n;
		if (n2 < ft_strchr_i(envp[i], '='))
			n2 = ft_strchr_i(envp[i], '=');
		if (!ft_strncmp(envp[i], key, n2))
			return (ft_substr(envp[i], n2 + 1, ft_strlen(envp[i])));
		i++;
	}
	return (NULL);
}

char	**ft_setenv(char *var, char *value, char **envp)
{
	int		i[2];
	char	*aux[2];
	int		n;

	n = ft_strlen(var);
	i[0] = -1;
	aux[0] = ft_strjoin_nofree(var, "=");
	aux[1] = ft_strjoin(aux[0], value);
	while (!ft_strchr(var, '=') && envp && envp[++i[0]])
	{
		i[1] = n;
		if (i[1] < ft_strchr_i(envp[i[0]], '='))
			i[1] = ft_strchr_i(envp[i[0]], '=');
		if (!ft_strncmp(envp[i[0]], var, i[1]))
		{
			aux[0] = envp[i[0]];
			envp[i[0]] = aux[1];
			free(aux[0]);
			return (envp);
		}
	}
	envp = ft_extend_matrix(envp, aux[1]);
	free(aux[1]);
	return (envp);
}

static int	var_in_envp(char *argv, char **envp)
{
	int	pos;
	int j;

	j = 0;
	pos = ft_strchr_i(argv, '=');
	if (pos == -1)
		return (-1);
	while (envp[j])
	{
		if (!ft_strncmp(envp[j], argv, pos + 1))
			return (j);
		j++;
	}
	return (0);
}

int	ft_unset(t_command *cmd)
{
	char	**argv;
	char	*aux;
	int		i;
	int		pos;

	i = 0;
	argv = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	if (ft_matrixlen(argv) >= 2)
	{
		while (argv[++i])
		{
			if (argv[i][ft_strlen(argv[i]) - 1] != '=')
			{
				aux = ft_strjoin(argv[i], "=");
				// free(argv[i]);
				argv[i] = aux;
			}
			pos = var_in_envp(argv[i], cmd->envp);
			if (pos)
				ft_matrix_replace_in(&cmd->envp, NULL, pos);
		}
	}
	return (0);
}
int ft_check_identifier(char *argv)
{
	int	i;

	i = 0;
	if (!ft_isalpha(argv[i]) && argv[i] != '_')
	{
		ft_perror(IDENTIFIER, "export", 1);
		return (0);
	}
	while (argv[++i])
	{
		if (!ft_isalnum(argv[i]) && argv[i] != '_')
		{
			ft_perror(IDENTIFIER, "export", 1);
			return (0);
		}
	}
	return (1);
}

int	ft_export(t_command *cmd)
{
	int		i;
	int		pos;
	char	**args;
	char	*identifier;

	args = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	if (ft_matrixlen(args) >= 2)
	{
		i = 1;
		while (args[i])
		{
			if (ft_strchr_i(args[i], '=') < 0)
				identifier = args[i];
			else 
				identifier = ft_substr(args[i], 0, ft_strchr_i(args[i], '='));
			if (!ft_check_identifier(identifier))
				return (1);
			pos = var_in_envp(args[i], cmd->envp);
			if (pos > 0)
			{
				free(cmd->envp[pos]);
				cmd->envp[pos] = ft_strdup(args[i]);
			}
			else if (pos == 0)
				cmd->envp = ft_extend_matrix(cmd->envp, args[i]);
			i++;
		}
	}
	return (0);
}