CC = cc 

CFLAGS  = -Wall -Wextra -Werror 

NAME = push_swap

HEADER = push_swap.h

SRCS = adaptive_sort.c \
atoi.c \
check_duplicates.c \
disorder.c \
free_list.c \
ft_args.c \
helpers.c \
init_bench.c \
is_sorted.c \
main.c \
medium_sort.c \
medium_sort_utils.c \
node_new.c \
pa_pb.c \
ra_rb_rr.c \
rra_rrb_rrr.c \
sa_sb_ss.c \
simple_sort.c \
split.c \
stack_push.c \
stack_reverse_rotate.c \
stack_rotate.c \
stack_swap.c \
store_args.c \
the_check_flags.c \
helpers_sort.c \
complex_sort2.c


all : $(NAME)

$(NAME) : $(SRCS) $(HEADER)
	$(CC) $(CFLAGS) $(SRCS) -o $(NAME)

fclean : 
	rm -rf $(NAME)
re : fclean all