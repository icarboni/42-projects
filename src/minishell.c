/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:44 by icarboni          #+#    #+#             */
/*   Updated: 2024/01/25 16:15:01 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	main(int argc, char **argv)
{
	char	*input;

	input = readline("Enter something: ");
	if (input)
	{
		printf("You entered: %s\n", input);
		free(input);
	}
	else
	{
		printf("EOF encountered\n");
	}
	return (0);
}
