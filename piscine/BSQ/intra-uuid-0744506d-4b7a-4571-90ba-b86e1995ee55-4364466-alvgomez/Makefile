# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: icarboni <icarboni@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/09/01 10:58:25 by icarboni          #+#    #+#              #
#    Updated: 2022/09/01 10:59:54 by icarboni         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS = srcs/main.c srcs/map.c srcs/read_file.c srcs/save_struct.c srcs/square.c srcs/support.c srcs/create_file.c

all:
	@	gcc -o bsq -Wall -Wextra -Werror ${SRCS}

fclean:
	@	rm  bsq 2>/dev/null || true
	@	rm  .* 2>/dev/null || true
	
.PHONY: all fclean