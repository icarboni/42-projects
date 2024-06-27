# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/25 15:15:36 by icarboni          #+#    #+#              #
#    Updated: 2024/06/27 18:24:52 by icarboni         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = gcc
# FLAGS = -Wall -Wextra -Werror -fsanitize=address -fsanitize=leak
FLAGS = -Wall -Wextra -Werror

SRC		= src
SRCS	= minishell.c \
			utils.c \
			utils2.c \
			utils3.c \
			prompt.c \
			env.c \
			cmd.c \
			matrix.c \
			parse_args.c \
			cmd_split.c \
			error.c \
			expand.c \
			cmdsubsplit.c \
			fill_node.c \
			get_params.c \
			ft_strtrim_all.c \
			heredoc.c \
			builtin.c \
			get_cmd.c \
			exec.c

SRC_FILES = ${addprefix ${SRC}/, ${SRCS}}

OBJ		= obj
OBJS	= ${SRCS:.c=.o}
OBJ_FILES = $(addprefix $(OBJ)/, $(OBJS))

#INC = /Users/icarboni/.brew/opt/readline/include
#LIB = /Users/icarboni/.brew/opt/readline/lib

LIBFT = libft/libft.a
LIBFT-INC = -I libft

INC = /opt/homebrew/opt/readline/include
LIB = /opt/homebrew/opt/readline/lib

COLOUR_GREEN=\033[0;32m
COLOUR_RED=\033[0;31m
COLOUR_END=\033[0m

all: $(NAME)

$(NAME): $(LIBFT) $(OBJ_FILES)
	@$(CC) $(OBJ_FILES) $(FLAGS) -L$(LIB) -lreadline $(LIBFT-INC) -o $(NAME) $(LIBFT)
	@echo "$(COLOUR_GREEN)Compiling minishell$(COLOUR_END)"

$(OBJ)/%.o: $(SRC)/%.c obj
	@$(CC) -I $(INC) $(FLAGS) -c $< -o $@

obj:
	@mkdir obj

$(LIBFT):
	@make -C libft

clean	:
		@rm -rf ${OBJ}
		@make -C libft/ clean
		@echo "$(COLOUR_RED)Deleting all .o Files$(COLOUR_END)"
		
fclean	:	clean
		@rm -f ${NAME}
		@make -C libft/ fclean
		@echo "$(COLOUR_RED)Deleting .a Files$(COLOUR_END)"

re: fclean all

.PHONY: all clean fclean re