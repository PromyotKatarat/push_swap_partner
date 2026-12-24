# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/22 17:17:20 by kzin-min          #+#    #+#              #
#    Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS		= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
HEADER		= push_swap.h

COMMON		= parse_args.c \
			  parse_int.c \
			  stack.c \
			  stack_move.c \
			  op_swap.c \
			  op_push.c \
			  op_rotate.c \
			  op_rrotate.c \
			  utils.c

SRCS		= main.c \
			  normalize.c \
			  disorder.c \
			  strategy.c \
			  sort.c \
			  lis.c \
			  sort_simple.c \
			  sort_medium.c \
			  sort_complex.c \
			  print_bench.c

BONUS_SRCS	= checker_bonus.c

COMMON_OBJS	= $(COMMON:.c=.o)
OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(COMMON_OBJS) $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(OBJS) -L$(LIBFT_DIR) -lft -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(COMMON_OBJS) $(BONUS_OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(COMMON_OBJS) $(BONUS_OBJS) -L$(LIBFT_DIR) -lft -o $(BONUS)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(COMMON_OBJS) $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all bonus clean fclean re
