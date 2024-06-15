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

// extern int	g_status;

char	*ft_strjoin2(char *str1, char *str2)
{
	ft_printf("ft_strjoin2\n");
	char			*dest;
	unsigned int	slen;

	if (!str2)
	{
		str2 = malloc(sizeof(char) * 1);
		str2[0] = '\0';
	}
	if (!str1 || !str2)
		return (0);
	slen = ft_strlen(str1) + ft_strlen(str2);
	dest = malloc(sizeof(char) * (slen + 1));
	if (!dest)
		return (0);
	ft_memcpy(dest, str1, ft_strlen(str1) + 1);
	ft_strlcat(dest, str2, slen + 1);
	free (str2);
	return (dest);
}

static char	*ft_get_home(char **envp)
{
	ft_printf("ft_get_home\n");
	char	*pwd;
	char	*home;
    char    *substr;   

	pwd = getcwd(NULL, 0);
	if (!pwd)
		pwd = ft_strdup("∅ ");
	home = ft_get_env("HOME", envp, 4);
	if (home && home[0] && ft_strnstr(pwd, home, ft_strlen(pwd)))
	{
        substr = ft_substr(pwd, ft_strlen(home), ft_strlen(pwd));
		pwd = ft_strjoin2("~", substr);
	}
	pwd = ft_strjoin(home, " ");
	home = ft_strjoin2(" ", pwd);
	return (home);
}

static char	*ft_get_user(char **envp)
{
	ft_printf("ft_get_user\n");
    (void)envp;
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
	ft_printf("ft_get_prompt\n");
	char	*temp;
	char	*temp2;
	char	*aux;

	temp = ft_get_user(envp);
	temp2 = ft_strjoin(temp, "@minishell");
	aux = ft_get_home(envp);
	temp = ft_strjoin2(temp2, aux);
	// if (!g_status || g_status == -1)
	// 	temp2 = ft_strjoin(temp, BLUE);
	// else
	// 	temp2 = ft_strjoin(temp, RED);
	// free(temp);
	temp = ft_strjoin(temp2, " $ ");
	//temp2 = ft_strjoin(temp, DEFAULT);
	//free(temp);
    if (!temp)
        return (ft_strdup("guest@minishell $ "));
	return (temp);
}