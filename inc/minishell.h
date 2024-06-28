/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 15:15:33 by icarboni          #+#    #+#             */
/*   Updated: 2024/06/28 18:37:32 by icarboni         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "../libft/includes/libft.h"
# include <fcntl.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <sys/wait.h>
# include <dirent.h>
# include <sys/ioctl.h>

# define READ_END 0
# define WRITE_END 1

extern int	g_status;

typedef struct s_command
{
	t_list	*sub_cmds;
	char	**envp;
}			t_command;

typedef struct s_mini
{
	char	**full_cmd;
	char	*full_path;
	int		infile;
	int		outfile;
}			t_mini;

enum	e_mini_error
{
	QUOTE = 1,
	NDIR = 2,
	NPERM = 3,
	NCMD = 6,
	DUPERR = 7,
	FORKERR = 8,
	PIPERR = 9,
	PIPENDERR = 10,
	MEM = 11,
	IS_DIR = 12,
	NOT_DIR = 13,
	IDENTIFIER = 14,
	ARGS = 15,
	NEWLINEE = 16
};

// env.c
char	*ft_get_prompt(char **envp);
char	*ft_get_env(char *key, char **envp);

char	**ft_setenv(char *var, char *value, char **envp);
int		ft_unset(t_command *cmd);
int		ft_export(t_command *cmd);
int		var_in_envp(char *argv, char **envp);

// matrix.c
void	ft_free_matrix(char ***m);
int		ft_matrixlen(char **m);
char	**ft_extend_matrix(char **in, char *newstr);
char	**ft_dup_matrix(char **m);
char	**ft_matrix_replace_in(char ***big, char **small, int n);
void	ft_print_matrix(char **m);
// char **ft_remove_first_elem_matrix(char** matrix);

// cmd.c
void	ft_exec_path(char ***out, char *full, char *args, char **envp);

// error.c
void	*ft_perror(int err_type, char *param, int err);
void	*ft_perror2(int err_type, char *param, int err);
void	free_content(void *content);
int		ft_exit(t_list *cmd, int *is_exit);
void	cd_error(char **str[2]);
int		ft_atoi2(const char *nptr, long *nbr);
int		ft_isspace(char c);
// parse_args.c
char	**ft_parser(char *out, t_command *cmd);
int		ft_execute(char **args, t_command *cmd);

// cmd_split.c
char	**ft_cmd_split(char const *str);

// expand.c
char	*expand_path(char *str, int i, int quotes[2], char *var);
char	*expand_vars(char *str, int quotes[2], t_command *cmd);

// cmdsubsplit.c
char	**ft_cmdsubsplit(char const *s, char *set);

// fill_node.c
t_list	*fill_nodes(char **args);

// utils.c
int		ft_strchars_i(const char *s, char *set);
int		ft_countchar(char *s, char c);
int		ft_putendl_fd(char *s, int fd);
int		ft_putstr_fd(char *s, int fd);
char	**get_trimmed(char **args);
int		ft_putmatrix_fd(char **m, int nl, int fd);
int		ft_strcmp(char *str1, char *str2);
int		ft_strchr_i(const char *s, int c);

// get_params.c
int		get_fd(int oldfd, char *path, int flags[2]);
t_mini	*get_outfile1(t_mini *node, char **args, int *i);
t_mini	*get_outfile2(t_mini *node, char **args, int *i);
t_mini	*get_infile1(t_mini *node, char **args, int *i);
t_mini	*get_infile2(t_mini *node, char **args, int *i);

// ft_strtrim_all.c
char	*ft_strtrim_all(char const *s1, int squote, int dquote);

// heredoc.c
int		get_here_doc(char *str[2], char *aux[2]);
char	*get_here_str(char *limit, char *warn);

// builtin.c
int		builtin(t_command *cmd, t_list *sub_cmds, int *is_exit);
int		is_builtin(t_mini *n);
int		ft_cd(t_command *cmd);
int		ft_pwd(void);
int		ft_echo(t_list *sub_cmds);

//get_cmd.c
void	get_cmd(t_command *cmd, t_list *sub_cmds, char **s, char *path);
void	*exec_cmd(t_command *cmd, t_list *sub_cmds);

// exec.c
void	child_builtin(t_command *cmd, t_mini *n, t_list *sub_cmds);
void	*child_process(t_command *cmd, t_list *sub_cmds, int fd[2]);
void	exec_fork(t_command *cmd, t_list *sub_cmds, int fd[2]);
void	*check_to_fork(t_command *cmd, t_list *sub_cmds, int fd[2]);

#endif