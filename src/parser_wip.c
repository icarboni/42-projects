/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/13 00:11:07 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/15 17:53:24 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"

static void    ft_check_quotes(char *input, char *c, int *i)
{
    static int q_count;
    static int q_value;

    q_count = 0;
    q_value = 0;

    q_count++;
    printf("q_count: %d\n", q_count);

            // while ((!ft_strchr(c, input[*i]) || q_count) && input[*i] != '\0')
            // {
            //     if (!q_value && (input[i] == '\"' || input[i] == '\''))
            //         q[1] = input[i];
            //     q[0] = (q[0] + (input[i] == q[1])) % 2;
            //     q[1] *= q[0] != 0;
            //     i++;
            // }
            // if (q[0])
            //     return (ft_perror(QUOTE, NULL, 1));

}

static int	ft_count_words(const char *s, char *c, int i[2])
{
	int		q[2];

	q[0] = 0;
	q[1] = 0;
	while (s[i[0]] != '\0')
	{
		if (!ft_strchr(c, s[i[0]]))
		{
			i[1]++;
			while ((!ft_strchr(c, s[i[0]]) || q[0]) && s[i[0]] != '\0')
			{
				if (!q[1] && (s[i[0]] == '\"' || s[i[0]] == '\''))
					q[1] = s[i[0]];
				q[0] = (q[0] + (s[i[0]] == q[1])) % 2;
				q[1] *= q[0] != 0;
				i[0]++;
			}
			if (q[0])
				return (-1);
		}
		else
			i[0]++;
	}
	return (i[1]);
}

void   ft_parser(char *input, t_command *cmd)
// {
// 	char	**cmd_split;
//     int    num_words;
//     int		counts[2];

//     counts[0] = 0;
// 	counts[1] = 0;

//     num_words = ft_count_words(input, ' ');
//     //cmd_split = ft_split_cmd(input, num_words, ' ');
    
// }
{
	char	**a;
	t_mini	*n;

	if (!input)
	{
		printf("exit\n");
		return (NULL);
	}
	if (input[0] != '\0')
		add_history(input);
	a = ft_cmdtrim(input, " ");
	free(input);
	if (!a)
		mini_perror(QUOTE, NULL, 1);
	if (!a)
		return ("");
	cmd = parse_args(a, cmd);
	if (cmd && cmd->cmds)
		n = cmd->cmds->content;
	if (cmd && cmd->cmds && n && n->full_cmd && ft_lstsize(cmd->cmds) == 1)
		cmd->envp = mini_setenv("_", n->full_cmd[ft_matrixlen(n->full_cmd) - 1], \
			cmd->envp, 1);
	if (cmd && cmd->cmds)4
		ft_lstclear(&cmd->cmds, free_content);
	return (cmd);
}