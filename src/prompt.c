/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/12 21:39:12 by icarboni          #+#    #+#             */
/*   Updated: 2024/05/12 21:40:05 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static char	*ft_get_home(char **envp)
{
	char	*pwd;
	char	*home;
    char    *substr;   

	pwd = getcwd(NULL, 0);
	if (!pwd)
		pwd = ft_strdup("∅ ");
	home = ft_get_env("HOME", envp);
	if (home && home[0] && ft_strnstr(pwd, home, ft_strlen(pwd)))
	{
        substr = ft_substr(pwd, ft_strlen(home), ft_strlen(pwd));
		free(pwd);
		pwd = ft_strjoin2("~", substr);
	}
	free(pwd); // FREE LGUISADO
	pwd = ft_strjoin(home, "");
	home = ft_strjoin2("", pwd);
	return (home);
}

static char	*ft_get_user(char **envp)
{
	char	**user;
	char	*temp;
	char	*temp2;

	user = NULL;
	temp2 = NULL;
	ft_exec_path(&user, "/usr/bin/whoami", "whoami", envp);
    if (!user)
		user = ft_extend_matrix(user, "guest");
	temp = ft_strjoin(temp2, *user);
	ft_free_matrix(&user);
	return (temp);
}

char	*ft_get_prompt(char **envp)
{
	char	*temp;
	char	*temp2;
	char	*temp3;
	int 	i;

	temp = ft_get_user(envp);
    if (!temp)
    	 temp = ft_strdup("guest");
	temp2 = ft_strjoin(temp, "@minishell:~");
	temp3 = ft_get_home(envp);
	temp = getcwd(NULL, 0);
	i = ft_strlen(temp3);
	if(ft_strncmp(temp, temp3, i) != 0)
	{
		free(temp);
		free(temp3);
		return (temp2);
	}
	free(temp3);
	temp3 = ft_substr(temp, i, ft_strlen(temp));
	free(temp);
	temp = ft_strjoin2(temp2, temp3);
	free(temp2);
	temp2 = ft_strjoin(temp, "$ ");
	return (temp2);
}
