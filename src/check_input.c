/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 18:18:52 by icarboni          #+#    #+#             */
/*   Updated: 2024/02/21 18:51:31 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void    check_input(t_shell *shell)
{
    if(ft_strncmp(shell->last_cmd, "exit", ft_strlen(shell->last_cmd)) == 0)
        exit(1);
}