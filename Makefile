# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yaozhou <yaozhou@student.42vienna.com      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/15 14:51:08 by yaozhou           #+#    #+#              #
#    Updated: 2026/12/15 14:51:11 by yaozhou          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Target and resources
NAME			= libftprintf.a
SRC				= ft_printf.c \
				  ft_writehex.c \
				  ft_writenbr.c \
				  ft_writestr.c
OBJ				= $(SRC:.c=.o)
DEPS			= $(SRC:.c=.d)

# Compiler and flags
CC				= cc
CFLAGS			= -Wall -Wextra -Werror -MMD -MP

# Archiver
AR				= ar
AFLAGS			= -rcs

# Remover
RM				= rm

# Testing
TEST			= test
TESTSRC			= .test.c

all: $(NAME)

$(NAME): $(OBJ)
	$(AR) $(AFLAGS) $(NAME) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) -f $(OBJ)
	$(RM) -f $(DEPS)

fclean: clean
	$(RM) -f $(NAME)
	$(RM) -f $(TEST)

re: fclean all

test: $(TESTSRC) $(NAME)
	$(CC) -Wall -Wextra -Werror $(TESTSRC) -L. -lftprintf -o $(TEST)

-include $(DEPS)

.PHONY: all clean fclean re test
