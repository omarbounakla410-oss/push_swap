CC = cc 

CFLAGS  = -Wall -Wextra -Werror 

NAME = push_swap

HEADER = push_swap.h

SRCS = 	algorithms/*.c \
	bench/*.c      \
	helpers/*.c    \
	operations/*.c \
	parsing/*.c    \
	main.c
//na9es wahed target li howa clean khass hta n9ado l object file bach 3ad nsabo l ./a.out 

all : $(NAME)

$(NAME) : $(SRCS) $(HEADER)
	$(CC) $(CFLAGS) $(SRCS) -o $(NAME)

fclean : 
	rm -rf $(NAME)
re : fclean all
