# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/25 15:15:36 by icarboni          #+#    #+#              #
#    Updated: 2024/05/12 15:11:14 by icarboni         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = gcc
FLAGS = -Wall -Wextra -Werror
SRCS = 	./src/minishell.c \
		./src/check_input.c \
		./src/libft_utils.c \

OBJ		= 	${SRCS:.c=.o}

#INC = /Users/icarboni/.brew/opt/readline/include
#LIB = /Users/icarboni/.brew/opt/readline/lib

INC = /opt/homebrew/opt/readline/include
LIB = /opt/homebrew/opt/readline/lib

COLOUR_GREEN=\033[0;32m
COLOUR_RED=\033[0;31m
COLOUR_END=\033[0m

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(FLAGS) -L$(LIB) -lreadline -o $(NAME)
	@echo "$(COLOUR_GREEN)Compiling minishell$(COLOUR_END)"

%.o: %.c
	$(CC) $(FLAGS) -I$(INC) -c $< -o $@

clean	:
		@rm -f ${OBJ}
		@echo "$(COLOUR_RED)Deleting all .o Files$(COLOUR_END)"
		
fclean	:	clean
		@rm -f ${NAME}
		@echo "$(COLOUR_RED)Deleting .a Files$(COLOUR_END)"

re: fclean all