#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>

/* copied from your push_swap.h: must match it exactly */
typedef struct s_node
{
	int				value;
	int				rank;
	struct s_node	*next;
}					t_node;

typedef enum s_mode
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}					t_mode;

typedef struct s_opps
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				count;
	t_mode			mode;
	double			disorder;
}					t_opps;

/* your function, defined in medium_sort.c */
int		medium_sort(t_node **a, t_node **b, t_opps *opps);

/* helpers medium_sort.c depends on */
int	ft_sqrt(int n)
{
	int	i;

	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
}

int	list_size(t_node *list)
{
	int	i;

	i = 0;
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}

/* test operations */
static void	push(t_node **from, t_node **to)
{
	t_node	*tmp;

	if (!*from)
		return ;
	tmp = *from;
	*from = tmp->next;
	tmp->next = *to;
	*to = tmp;
}

static void	rotate(t_node **s)
{
	t_node	*first;
	t_node	*last;

	if (!*s || !(*s)->next)
		return ;
	first = *s;
	*s = first->next;
	first->next = NULL;
	last = *s;
	while (last->next)
		last = last->next;
	last->next = first;
}

static void	reverse_rotate(t_node **s)
{
	t_node	*prev;
	t_node	*last;

	if (!*s || !(*s)->next)
		return ;
	prev = NULL;
	last = *s;
	while (last->next)
	{
		prev = last;
		last = last->next;
	}
	prev->next = NULL;
	last->next = *s;
	*s = last;
}

void	pa(t_node **a, t_node **b, t_opps *o)
{
	push(b, a);
	o->pa++;
	o->count++;
	write(1, "pa\n", 3);
}

void	pb(t_node **a, t_node **b, t_opps *o)
{
	push(a, b);
	o->pb++;
	o->count++;
	write(1, "pb\n", 3);
}

void	ra(t_node **a, t_opps *o)
{
	rotate(a);
	o->ra++;
	o->count++;
	write(1, "ra\n", 3);
}

void	rb(t_node **b, t_opps *o)
{
	rotate(b);
	o->rb++;
	o->count++;
	write(1, "rb\n", 3);
}

void	rra(t_node **a, t_opps *o)
{
	reverse_rotate(a);
	o->rra++;
	o->count++;
	write(1, "rra\n", 4);
}

int is_sorted(t_node *list)
{
    t_node *curr;

    curr = list;
    while (curr && curr->next)
    {
        if (curr->value > curr->next->value)
            return (0);
        curr = curr->next;
    }
    return (1);
}


void	rrb(t_node **b, t_opps *o)
{
	reverse_rotate(b);
	o->rrb++;
	o->count++;
	write(1, "rrb\n", 4);
}

/* list building and checks */
static void	free_list(t_node *l)
{
	t_node	*tmp;

	while (l)
	{
		tmp = l->next;
		free(l);
		l = tmp;
	}
}

static int	parse_args(int argc, char **argv, t_node **a)
{
	t_node	*last;
	t_node	*node;
	t_node	*it;
	char	*end;
	long	n;
	int		i;

	last = NULL;
	i = 1;
	while (i < argc)
	{
		errno = 0;
		n = strtol(argv[i], &end, 10);
		if (*argv[i] == '\0' || *end != '\0' || errno == ERANGE
			|| n > INT_MAX || n < INT_MIN)
			return (0);
		it = *a;
		while (it)
		{
			if (it->value == (int)n)
				return (0);
			it = it->next;
		}
		node = malloc(sizeof(t_node));
		if (!node)
			return (0);
		node->value = (int)n;
		node->rank = 0;
		node->next = NULL;
		if (!*a)
			*a = node;
		else
			last->next = node;
		last = node;
		i++;
	}
	return (1);
}

static int	is_sorted_list(t_node *a)
{
	while (a && a->next)
	{
		if (a->value > a->next->value)
			return (0);
		a = a->next;
	}
	return (1);
}

static void	print_stack(const char *label, t_node *s)
{
	fprintf(stderr, "%s:", label);
	while (s)
	{
		fprintf(stderr, " %d", s->value);
		s = s->next;
	}
	fprintf(stderr, "\n");
}

int	main(int argc, char **argv)
{
	t_node	*a;
	t_node	*b;
	t_opps	opps;

	if (argc < 2)
		return (0);
	a = NULL;
	b = NULL;
	if (!parse_args(argc, argv, &a))
	{
		fprintf(stderr, "Error\n");
		free_list(a);
		return (1);
	}
	opps = (t_opps){0};
	print_stack("[before]", a);
	medium_sort(&a, &b, &opps);
	print_stack("[after] ", a);
	fprintf(stderr, "[test] sorted: %s | b empty: %s | n: %d | ops: %d\n",
		is_sorted_list(a) ? "YES" : "NO", b ? "NO" : "YES",
		list_size(a), opps.count);
	free_list(a);
	free_list(b);
	return (0);
}