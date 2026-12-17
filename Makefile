CC = cc 

CFLAGS  = -Wall -Wextra -Werror 

NAME = push_swap

HEADER = push_swap.h

SRCS = algorithms/adaptive_sort.c \
	algorithms/complex_sort.c \
	algorithms/helpers_sort.c \
	algorithms/medium_sort.c \
	algorithms/medium_sort_utils.c \
	algorithms/simple_sort.c \
	helpers/check_duplicates.c \
	helpers/disorder.c \
	helpers/free_list.c \
	helpers/helpers.c \
	helpers/is_sorted.c \
	helpers/node_new.c \
	bench/bench_help.c \
	bench/init_bench.c \
	bench/print_bench.c \
	operations/pa_pb.c \
	operations/ra_rb_rr.c \
	operations/rra_rrb_rrr.c \
	operations/sa_sb_ss.c \
	operations/stack_push.c \
	operations/stack_reverse_rotate.c \
	operations/stack_rotate.c \
	operations/stack_swap.c \
	parsing/atoi.c \
	parsing/ft_args.c \
	parsing/split.c \
	parsing/store_args.c \
	parsing/the_check_flags.c \
	main.c 


OBJS = $(SRCS:.c=.o)


all : $(NAME)


$(NAME) : $(OBJS) $(HEADER)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o : %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@ 

fclean : clean
	rm -rf $(NAME)

clean : 
	rm -rf $(OBJS)

re : fclean all
