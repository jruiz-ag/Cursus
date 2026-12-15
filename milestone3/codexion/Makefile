# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/19 19:26:12 by jruiz-ag          #+#    #+#              #
#    Updated: 2026/12/15 17:40:59 by jruiz-ag         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -g -Wall -Werror -Wextra -pthread
RM = rm -rf

SRCS = main.c scheduler/algorithms.c \
	   texts/errors.c texts/parser.c \
	   memory/free.c memory/allocation.c \
	   threads/time.c threads/main_thread.c \
	   threads/thread.c threads/aux_thread.c
OBJ_DIR = obj
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)
HEADER = codexion.h
NAME = codexion

# All needs to be always the first rule
all: $(NAME)

# Creating the executable
$(NAME): $(OBJS) $(HEADER)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

# Object compilation in a hide directory
$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Cleaning objects
clean:
	@$(RM) $(OBJ_DIR)
	@echo "Objects removed"

# Full clean
fclean: clean
	@$(RM) $(NAME)
	@echo "Full clean done"

re : clean all

test:
	valgrind -s --tool=helgrind ./codexion 5 350 100 20 20 10 10 edf
	@sleep 1
	valgrind -s --tool=helgrind ./codexion 3 315 80 30 30 8 20 edf
	@sleep 1
	valgrind -s --tool=helgrind ./codexion 50 270 100 50 50 5 20 edf