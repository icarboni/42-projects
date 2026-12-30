# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/12/10 20:00:04 by icarboni          #+#    #+#              #
#    Updated: 2024/02/15 17:04:08 by icarboni         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
CC = gcc
FLAGS = -Wall -Wextra -Werror

SOURCES = 	src/philo.c \
			src/arguments_check.c \
			src/libft_utils.c \
			src/utils.c \
			src/philosopher_routine.c \
			src/philosopher_actions.c \
			src/philosopher_monitoring.c 

OBJ = $(SOURCES:.c=.o)

all: $(NAME) 

$(NAME): $(OBJ)
	@echo "Compiling push_swap"
	@$(CC) $(FLAGS) -o $(NAME) $(OBJ)

%.o: %.c
	@$(CC) $(FLAGS) -c $< -o $@

clean:
	@echo "Deleting .o files"
	@rm -rf src/*.o
	
fclean:
	@make clean
	@echo "Deleting $(NAME)"
	@rm -rf $(NAME)

re: fclean all
