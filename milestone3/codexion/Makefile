# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/19 19:26:12 by jruiz-ag          #+#    #+#              #
#    Updated: 2026/12/29 17:17:21 by jruiz-ag         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -g -Wall -Werror -Wextra -pthread
RM = rm -rf

ARGS = ./codexion 4 905 100 10 100 10 100 edf

SRCS_DIR = coders
SRCS_END = allocation.c arbiter.c coder_thread.c \
	   errors.c free.c heap.c monitor_thread.c \
	   main.c parser.c time.c utilities.c
SRCS = $(SRCS_END:%=$(SRCS_DIR)/%)

OBJ_DIR = $(SRCS_DIR)/obj
OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)
HEADER = $(SRCS_DIR)/codexion.h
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

test: $(NAME)
	valgrind --tool=helgrind --history-level=full --check-stack-refs=yes --fair-sched=yes -s $(ARGS)
	@sleep 2
	valgrind --leak-check=full --show-leak-kinds=all $(ARGS)