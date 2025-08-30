# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vhumblet <vhumblet@student.s19.be>         +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/29 14:21:36 by vhumblet          #+#    #+#              #
#    Updated: 2025/08/12 22:56:54 by vhumblet         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS =	main.c			\
		pipex.c			\
		parsing.c		\
		split.c			\
		utils.c			\
		strjoin_arr.c	\

NAME = pipex
OBJS = $(SRCS:.c=.o)
REMOVE = rm -rf
INC = .
CC = cc

CC_FLAGS = -Wall -Wextra -Werror -g 

.c.o:
		$(CC) $(CC_FLAGS) -c $< -I $(INC) -o $@
all: $(NAME) 

$(NAME): $(OBJS) 
				$(CC) $(CC_FLAGS) -I $(INC) -o $(NAME) $(OBJS) 
clean:
		$(REMOVE) $(OBJS)
		@echo ".o Delete"

fclean: clean
				$(REMOVE) $(NAME)

re: fclean clean all

.PHONY:		all clean fclean re
