/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/15 18:32:13 by icarboni          #+#    #+#             */
/*   Updated: 2024/07/02 19:17:33 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

extern int	g_status;

char	*expand_path(char *str, int i, int quotes[2], char *var)
{
	char	*path;
	char	*aux;

	quotes[0] = 0;
	quotes[1] = 0;
	while (str && str[++i])
	{
		quotes[0] = (quotes[0] + (!quotes[1] && str[i] == '\'')) % 2;
		quotes[1] = (quotes[1] + (!quotes[0] && str[i] == '\"')) % 2;
		if (!quotes[0] && !quotes[1] && str[i] == '~' && (i == 0 || \
			str[i - 1] != '$'))
		{
			aux = ft_substr(str, 0, i);
			path = ft_strjoin(aux, var);
			aux = ft_substr(str, i + 1, ft_strlen(str));
			free(str);
			str = ft_strjoin(path, aux);
			free(aux);
			return (expand_path(str, i + ft_strlen(var) - 1, quotes, var));
		}
	}
	free(var);
	return (str);
}

static char	*get_substr_var(char *str, int i, t_command *cmd)
{
	char	*res;
	char	*aux;
	int		pos;
	char	*env_value;

	aux = ft_substr(str, i, ft_strlen(str) - 1);
	pos = 1;
	if (str[i] == '?')
		env_value = ft_itoa(g_status);
	else
	{
		pos = ft_strchars_i(aux, " :$-|><%^?!\"\'");
		if (pos == -1)
			pos = ft_strlen(aux);
		res = ft_substr(aux, 0, pos);
		env_value = ft_get_env(res, cmd->envp);
		free(res);
	}
	res = ft_substr(str, 0, i - 1);
	if (env_value)
		res = ft_strjoin_double(res, env_value);
	res = ft_strjoin(res, &aux[pos]);
	free(aux);
	free(str);
	return (res);
}

char	*expand_vars(char *str, int quotes[2], t_command *cmd)
{
	int	i;

	i = 0;
	quotes[0] = 0;
	quotes[1] = 0;
	if (ft_strchr(str, '$'))
	{
		while (str && str[i])
		{
			quotes[0] = (quotes[0] + (!quotes[1] && str[i] == '\'')) % 2;
			quotes[1] = (quotes[1] + (!quotes[0] && str[i] == '\"')) % 2;
			if (!quotes[0] && str[i] == '$' && str[i + 1] && \
				((ft_strchars_i(&str[i + 1], "/~%^{}:; ") && !quotes[1]) || \
				(ft_strchars_i(&str[i + 1], "/~%^{}:;\"") && quotes[1])))
				return (expand_vars(get_substr_var(str, ++i, cmd), \
					quotes, cmd));
			i++;
		}
	}
	return (str);
}
