# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: oalqawas <oalqawas@student.42amman.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/04 23:58:16 by oalqawas          #+#    #+#              #
#    Updated: 2026/12/04 23:58:46 by oalqawas         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME        = push_swap
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -Iincludes

SRCS        = srcs/main.c \
              srcs/parsing/parse_args.c srcs/parsing/validation.c \
              srcs/stack/stack_init.c srcs/stack/stack_utils.c srcs/stack/index_utils.c \
              srcs/operations/push.c srcs/operations/swap.c \
              srcs/operations/rotate.c srcs/operations/rev_rotate.c \
              srcs/metrics/disorder.c srcs/metrics/bench.c \
              srcs/strategies/strat_simple.c srcs/strategies/strat_medium.c \
              srcs/strategies/strat_complex.c srcs/strategies/strat_adaptive.c

OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
