# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lguisado <lguisado@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/25 15:15:36 by icarboni          #+#    #+#              #
#    Updated: 2024/05/12 16:03:46 by lguisado         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = gcc
FLAGS = -Wall -Wextra -Werror

SRC		= src
SRCS	= check_input.c \
			libft_utils.c \
			minishell.c \
			parser.c
SRC_FILES = ${addprefix ${SRC}/, ${SRCS}}

OBJ		= obj
OBJS	= ${SRCS:.c=.o}
OBJ_FILES = $(addprefix $(OBJ)/, $(OBJS))

#INC = /Users/icarboni/.brew/opt/readline/include
#LIB = /Users/icarboni/.brew/opt/readline/lib

INC = /opt/homebrew/opt/readline/include
LIB = /opt/homebrew/opt/readline/lib

COLOUR_GREEN=\033[0;32m
COLOUR_RED=\033[0;31m
COLOUR_END=\033[0m

all: $(NAME)

$(NAME): $(OBJ_FILES)
	@$(CC) $(OBJ_FILES) $(FLAGS) -L$(LIB) -lreadline -o $(NAME)
	@echo "$(COLOUR_GREEN)Compiling minishell$(COLOUR_END)"

$(OBJ)/%.o: $(SRC)/%.c obj
	@$(CC) $(FLAGS) -c $< -o $@

obj:
	@mkdir obj

clean	:
		@rm -rf ${OBJ}
		@echo "$(COLOUR_RED)Deleting all .o Files$(COLOUR_END)"
		
fclean	:	clean
		@rm -f ${NAME}
		@echo "$(COLOUR_RED)Deleting .a Files$(COLOUR_END)"

re: fclean all

.PHONY: all clean fclean re