CC = cc 

CFLAGS  = -Wall -Wextra -Werror 

NAME = push_swap

HEADER = push_swap.h

SRCS = algorithms/*.c \
	   bench/*.c      \
	   helpers/*.c    \
	   operations/*.c \
	   parsing/*.c    \
	   main.c


all : $(NAME)

$(NAME) : $(SRCS) $(HEADER)
	$(CC) $(CFLAGS) $(SRCS) -o $(NAME)

fclean : 
	rm -rf $(NAME)
re : fclean all