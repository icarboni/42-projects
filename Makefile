NAME = philo
CC = gcc
FLAGS = -Wall -Wextra -Werror

SOURCES = ./src/philosophers_actions/*.c \
		  ./src/philosophers_utils/*.c \
		  ./src/user_arguments_check/*.c \
		  ./src/philo.c

all:
	$(CC) $(FLAGS) $(SOURCES) -o $(NAME)

fclean: 
	@rm -rf $(NAME)

re: fclean all