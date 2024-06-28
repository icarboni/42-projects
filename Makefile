# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: icarboni <icarboni@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/25 15:15:36 by icarboni          #+#    #+#              #
#    Updated: 2024/06/28 18:02:26 by icarboni         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 	= minishell
CC 		= gcc
# FLAGS = -Wall -Wextra -Werror -fsanitize=address -fsanitize=leak
FLAGS 	= -Wall -Wextra -Werror

SRC_DIR		= src/
SRCS		= minishell.c \
			utils.c \
			utils2.c \
			utils3.c \
			prompt.c \
			env.c \
			env_export.c \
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
			builtin2.c \
			get_cmd.c \
			exec.c
			
OBJ_DIR		= obj
OBJS		= ${SRCS:.c=.o}
OBJ_FILES 	= $(addprefix $(OBJ_DIR)/, $(OBJS))

INC_DIR		= inc

LIBFT_DIR 	= libft
LIBFT 		= libft/libft.a

INC 		= /opt/homebrew/opt/readline/include
LIB 		= /opt/homebrew/opt/readline/lib

COLOUR_GREEN	=	\033[0;32m
COLOUR_RED		=	\033[0;31m
COLOUR_END		=	\033[0m

all: $(NAME)

$(NAME): $(LIBFT) $(OBJ_FILES)
	@$(CC) $(FLAGS) $(OBJ_FILES) -lreadline -L$(LIB) $(LIBFT) -o $(NAME)
	@echo "$(COLOUR_GREEN)Compiling minishell$(COLOUR_END)"
	
$(OBJ_DIR)/%.o: $(SRC_DIR)%.c | $(OBJ_DIR)
	@$(CC) $(FLAGS) -I $(INC_DIR) -I $(LIBFT_DIR) -c $< -o $@
	
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)
	
$(LIBFT):
	@make -C $(LIBFT_DIR)
	
clean:
	@rm -rf $(OBJ_DIR)
	@make -C $(LIBFT_DIR) clean
	@echo "$(COLOUR_RED)Deleting all .o Files$(COLOUR_END)"

fclean: clean
	@rm -f $(NAME)
	@make -C $(LIBFT_DIR) fclean
	@echo "$(COLOUR_RED)Deleting .a Files$(COLOUR_END)"

re: fclean all

.PHONY: all clean fclean re