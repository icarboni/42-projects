/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lguisado <lguisado@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 22:01:38 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/16 02:07:21 by lguisado         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

int	ft_strchr_i(const char *s, int c)
{
	//ft_printf("ft_strchr_i\n");
	unsigned char	c_unsigned;
	int				i;

	i = 0;
	if (!s)
		return (-1);
	c_unsigned = (unsigned char)c;
	while (s[i] != '\0')
	{
		if (s[i] == c_unsigned)
			return (i);
		i++;
	}
	if (c_unsigned == '\0')
		return (i);
	return (-1);
}

char	*ft_get_env(char *key, char **envp, int n)
{
	ft_printf("ft_get_env\n");
	int	i;
	int	n2;

	i = 0;
	if (n < 0)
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
// mini_setenv
char	**ft_setenv(char *var, char *value, char **envp, int n)
{
	ft_printf("ft_setenv\n");
	int		i[2];
	char	*aux[2];

	if (n < 0)
		n = ft_strlen(var);
	i[0] = -1;
	ft_printf("ft_setnev var: %p\n", &var);
	aux[0] = ft_strjoin_nofree(var, "=");
	ft_printf("xxx\n");
	aux[1] = ft_strjoin_nofree(aux[0], value);
	free(aux[0]);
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
	ft_printf("aft_setnev aux: %p\n", &aux[1]);
	free(aux[1]);
	return (envp);
}

// mini_getenv
char	*ft_getenv(char *var, char **envp, int n)
{
	ft_printf("ft_getenv\n");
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

static int	var_in_envp(char *argv, char **envp, int ij[2])
{
	int	pos;

	ij[1] = 0;
	pos = ft_strchr_i(argv, '=');
	if (pos == -1)
		return (-1);
	while (envp[ij[1]])
	{
		if (!ft_strncmp(envp[ij[1]], argv, pos + 1))
			return (1);
		ij[1]++;
	}
	return (0);
}

int	mini_unset(t_command *cmd)
{
	char	**argv;
	char	*aux;
	int		ij[2];

	ij[0] = 0;
	argv = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	if (ft_matrixlen(argv) >= 2)
	{
		while (argv[++ij[0]])
		{
			if (argv[ij[0]][ft_strlen(argv[ij[0]]) - 1] != '=')
			{
				aux = ft_strjoin(argv[ij[0]], "=");
				free(argv[ij[0]]);
				argv[ij[0]] = aux;
			}
			if (var_in_envp(argv[ij[0]], cmd->envp, ij))
				ft_matrix_replace_in(&cmd->envp, NULL, ij[1]);
		}
	}
	return (0);
}

int	mini_export(t_command *cmd)
{
	int		ij[2];
	int		pos;
	char	**argv;

	argv = ((t_mini *)cmd->sub_cmds->content)->full_cmd;
	if (ft_matrixlen(argv) >= 2)
	{
		ij[0] = 1;
		while (argv[ij[0]])
		{
			pos = var_in_envp(argv[ij[0]], cmd->envp, ij);
			if (pos == 1)
			{
				free(cmd->envp[ij[1]]);
				cmd->envp[ij[1]] = ft_strdup(argv[ij[0]]);
			}
			else if (!pos)
				cmd->envp = ft_extend_matrix(cmd->envp, argv[ij[0]]);
			ij[0]++;
		}
	}
	return (0);
}