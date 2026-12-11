/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   x                                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:51:12 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/11 14:12:11 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	adaptive_sort(t_node **a, t_node **b, double disorder, t_opps *opps)
{
	if (!a || !b || !opps)
		return (-1);
	if (disorder < 0.2)
	{
		opps->mode = SIMPLE;
		return (simple_sort(a, b, opps));
	}
	else if (disorder < 0.5)
	{
		opps->mode = MEDIUM;
		return (medium_sort(a, b, opps));
	}
	else
	{
		opps->mode = COMPLEX;
			return (complex_sort(a, b , opps));
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:17:38 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/09 10:24:16 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_strnum(char *c)
{
	int	i;

	i = 0;
	while (c[i])
	{
		if (c[i] < '0' || c[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

long	the_num(char *c)
{
	int		i;
	long	nb;

	i = 0;
	nb = 0;
	while (c[i])
	{
		nb = nb * 10 + (c[i] - '0');
		i++;
		if (nb > (long)INT_MAX + 1)
			return (nb);
	}
	return (nb);
}

int	new_atoi(char *c, int *check)
{
	int		i;
	int		sign;
	long	nb;

	sign = 1;
	i = 0;
	if (c[0] == '-' || c[0] == '+')
	{
		if (c[0] == '-')
			sign = -1;
		i++;
	}
	if (!is_strnum(&c[i]))
		return (*check = 0, 0);
	nb = the_num(&c[i]);
	if ((nb > INT_MAX && sign == 1) || (sign == -1 && nb > (long)INT_MAX + 1))
		return (*check = 0, 0);
	return (nb * sign);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_duplicates.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:38:55 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:19 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_duplicates(t_node *list)
{
	t_node	*curr1;
	t_node	*curr2;

	curr1 = list;
	while (curr1)
	{
		curr2 = curr1->next;
		while (curr2)
		{
			if (curr1->value == curr2->value)
				return (1);
			curr2 = curr2->next;
		}
		curr1 = curr1->next;
	}
	return (0);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:22:16 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/11 14:00:57 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int get_bit (int num, int k)
{
    return ((num >> k) & 1);
}

int get_max_bit(t_node *a)
{
    int max_rank; 
    int k;

    k = 0;
    max_rank = list_size(a) - 1;
    while ((max_rank >> k) != 0)
    {
        k++;
    }
    return (k);
}


int complex_sort(t_node **a, t_node **b, t_opps *opps)
{
    int max_bit;
    int i;
    int j;
    int n;

    n = list_size(*a);
    i = 0;
    max_bit = get_max_bit(*a);
    assign_ranks(*a);
    while (i < max_bit)
    {
        j = 0;
        while (j < n)
        {
            if (((((*a)->rank)>> i) & 1) == 0)
                pb(a, b, opps);
            else
                ra(a, opps);
            j++;
        }
        while (*b)
            pa(a, b, opps);
        if (is_sorted(*a))
            break ;
        i++;    
    }
    return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:18:55 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:22 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_node *list)
{
	double	mistakes;
	double	total_pairs;
	t_node	*curr1;
	t_node	*curr2;

	curr1 = list;
	mistakes = 0;
	total_pairs = 0;
	while (curr1)
	{
		curr2 = curr1->next;
		while (curr2)
		{
			total_pairs++;
			if (curr1->value > curr2->value)
				mistakes++;
			curr2 = curr2->next;
		}
		curr1 = curr1->next;
	}
	if (total_pairs == 0)
		return (0);
	return (mistakes / total_pairs);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_list.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:17:56 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/09 10:24:26 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_list(t_node **head)
{
	t_node	*tmp;

	if (!head)
		return ;
	while (*head)
	{
		tmp = (*head)->next;
		free(*head);
		*head = tmp;
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_args.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:00 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/10 11:11:07 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_lstadd_back(t_node **lst, t_node *new)
{
	t_node	*curr;

	if (lst == NULL || new == NULL)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	curr = *lst;
	while (curr->next)
		curr = curr->next;
	curr->next = new;
}

int	ft_args(t_node **a, char **v, int ret)
{
	int		i;
	int		*tab;
	int		size;

	tab = NULL;
	tab = make_the_int_tab(&size, v, ret);
	if (!tab)
		return (-1);
	i = 0;
	while (i < size)
		ft_lstadd_back(a, node_new(tab[i++]));
	free(tab);
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:04 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/09 13:13:28 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_error(void)
{
	write(1, "error", 5);
	return (0);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		i++;
	}
	return (i);
}

size_t	ft_min(size_t a, size_t b)
{
	if (a < b)
		return (a);
	return (b);
}

int	ft_putstr_fd(char *s, int fd)
{
	if (!s)
		return (-1);
	while (*s)
	{
		if (write(fd, s, 1) == -1)
			return (-1);
		s++;
	}
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:13:10 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/11 13:31:11 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_ranks(t_node *stack)
{
	t_node	*curr1;
	t_node	*curr2;

	curr1 = stack;
	while (curr1)
	{
		curr1->rank = 0;
		curr2 = stack;
		while (curr2)
		{
			if (curr2->value < curr1->value)
				curr1->rank++;
			curr2 = curr2->next;
		}
		curr1 = curr1->next;
	}
}

int	list_size(t_node *list)
{
	int	i;

	if (!list)
		return (0);
	i = 0;
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bench.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:40:25 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:38 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_bench(t_opps *opps, t_flags *flags)
{
	opps->sa = 0;
	opps->sb = 0;
	opps->ss = 0;
	opps->pa = 0;
	opps->pb = 0;
	opps->ra = 0;
	opps->rb = 0;
	opps->rr = 0;
	opps->rra = 0;
	opps->rrb = 0;
	opps->rrr = 0;
	opps->count = 0;
	opps->mode = flags->mode;
	opps->disorder = 0;
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_sorted.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:31:18 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:42 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_node *list)
{
	t_node	*curr;

	curr = list;
	while (curr && curr->next)
	{
		if (curr->value > curr->next->value)
			return (0);
		curr = curr->next;
	}
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:51:56 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/11 13:58:38 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

int	ft_sort(t_node **a, t_node **b, t_mode mode, t_opps *opps)
{
	double	disorder;

	if (check_duplicates(*a))
		return (-1);
	disorder = compute_disorder(*a);
	opps->disorder = disorder;
	if (is_sorted(*a))
		return (0);
	if (mode == ADAPTIVE)
	{
		return (adaptive_sort(a, b, disorder, opps));
	}
	else if (mode == SIMPLE)
		return (simple_sort(a, b, opps));
	else if (mode == MEDIUM)
		return (medium_sort(a, b, opps));
	else if (mode == COMPLEX)
		return (complex_sort(a, b, opps));
	return (1);
}

void	display_list(t_node *stack)
{
	while (stack)
	{
		printf("%d ", stack->value);
		stack = stack->next;
		/* code */
	}
	printf("\n");
}

int	main(int ac, char **av)
{
	t_node	*a;
	t_node	*b;
	t_flags	flags;
	t_opps	opps;
	int		ret;

	a = NULL;
	b = NULL;
	ret = 0;
	if (ac < 2)
		return (0);
	flags.mode = ADAPTIVE;
	flags.bench = 0;
	ret = ft_flags(av[1], av[2], &flags, ac);
	if (ret == -1)
		return (ft_error());
	init_bench(&opps, &flags);
	if (ft_args(&a, av, ret) == -1)
		return (ft_error());
	if (ft_sort(&a, &b, flags.mode, &opps) == -1)
		return (ft_error());
	// if (flags.bench == 1)
	// 	print_opps(&opps);
	return (0);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 20:30:21 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/11 13:12:54 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


void	push_chunks(t_node **a, t_node **b, t_opps *opps, int c_size)
{
	int	pushed;
	int	n;

	pushed = 0;
	n = list_size(*a);
	while (*a)
	{
		if (is_sorted(*a) && (*a)->rank == n - list_size(*a))
			break ;
		if ((*a)->rank <= pushed + c_size)
		{
			pb(a, b, opps);
			if ((*b)->rank < pushed)
				rb(b, opps);
			pushed++;
		}
		else
			ra(a, opps);
	}
}

int	get_pos(t_node *stack, int rank)
{
	int	pos;

	pos = 0;
	while (stack)
	{
		if (stack->rank == rank)
			return (pos);
		stack = stack->next;
		pos++;
	}
	return (-1);
}

void	push_back_a(t_node **a, t_node **b, t_opps *opps)
{
	int	size_b;
	int	pos;

	size_b = list_size(*b);
	while (size_b > 0)
	{
		pos = get_pos(*b, size_b - 1);
		if (pos <= size_b / 2)
			while ((*b)->rank != size_b - 1)
				rb(b, opps);
		else
			while ((*b)->rank != size_b - 1)
				rrb(b, opps);
		pa(a, b, opps);
		size_b--;
	}
}

int	medium_sort(t_node **a, t_node **b, t_opps *opps)
{
	int	n;
	int	chunk_size;

	n = list_size(*a);
	assign_ranks(*a);
	chunk_size = ft_sqrt(n);
	push_chunks(a, b, opps, chunk_size);
	push_back_a(a, b, opps);
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:15:39 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:49 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_sqrt(int n)
{
	int	i;

	i = 1;
	while (i * i <= n)
		i++;
	return (i - 1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node_new.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:46:24 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:54 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*node_new(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (node == NULL)
	{
		return (NULL);
	}
	node->value = value;
	node->next = NULL;
	return (node);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_pb.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:27:36 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:57 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	pa(t_node **a, t_node **b, t_opps *opps)
{
	int	ret;

	ret = stack_push(a, b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("pa\n", 1) == -1)
		return (-1);
	opps->pa++;
	opps->count++;
	return (1);
}

int	pb(t_node **a, t_node **b, t_opps *opps)
{
	int	ret;

	ret = stack_push(b, a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("pb\n", 1) == -1)
		return (-1);
	opps->pb++;
	opps->count++;
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ra_rb_rr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:35:57 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:26:21 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ra(t_node **a, t_opps *opps)
{
	int	ret;

	if (!a || !opps)
		return (-1);
	ret = stack_rotate(a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("ra\n", 1) == -1)
		return (-1);
	opps->ra++;
	opps->count++;
	return (1);
}

int	rb(t_node **b, t_opps *opps)
{
	int	ret;

	if (!b || !opps)
		return (-1);
	ret = stack_rotate(b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("rb\n", 1) == -1)
		return (-1);
	opps->rb++;
	opps->count++;
	return (1);
}

int	rr(t_node **a, t_node **b, t_opps *opps)
{
	int	ret_a;
	int	ret_b;

	if (!a || !b || !opps)
		return (-1);
	ret_a = stack_rotate(a);
	if (ret_a == -1)
		return (-1);
	ret_b = stack_rotate(b);
	if (ret_b == -1)
		return (-1);
	if (ret_a == 0 && ret_b == 0)
		return (0);
	if (ft_putstr_fd("rr\n", 1) == -1)
		return (-1);
	opps->rr++;
	opps->count++;
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rra_rrb_rrr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:43:20 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:26:24 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	rra(t_node **a, t_opps *opps)
{
	int	ret;

	if (!a || !opps)
		return (-1);
	ret = stack_reverse_rotate(a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("rra\n", 1) == -1)
		return (-1);
	opps->rra++;
	opps->count++;
	return (1);
}

int	rrb(t_node **b, t_opps *opps)
{
	int	ret;

	if (!b || !opps)
		return (-1);
	ret = stack_reverse_rotate(b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("rrb\n", 1) == -1)
		return (-1);
	opps->rrb++;
	opps->count++;
	return (1);
}

int	rrr(t_node **a, t_node **b, t_opps *opps)
{
	int	ret_a;
	int	ret_b;

	if (!a || !b || !opps)
		return (-1);
	ret_a = stack_reverse_rotate(a);
	if (ret_a == -1)
		return (-1);
	ret_b = stack_reverse_rotate(b);
	if (ret_b == -1)
		return (-1);
	if (!ret_a && !ret_b)
		return (0);
	if (ft_putstr_fd("rrr\n", 1) == -1)
		return (-1);
	opps->rrr++;
	opps->count++;
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sa_sb_ss.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:55:38 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:26:27 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sa(t_node **a, t_opps *opps)
{
	int	ret;

	ret = stack_swap(a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("sa\n", 1) == -1)
		return (-1);
	opps->sa++;
	opps->count++;
	return (1);
}

int	sb(t_node **b, t_opps *opps)
{
	int	ret;

	ret = stack_swap(b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("sb\n", 1) == -1)
		return (-1);
	opps->sb++;
	opps->count++;
	return (1);
}

int	ss(t_node **a, t_node **b, t_opps *opps)
{
	int	ret_a;
	int	ret_b;

	if (!a || !b || !opps)
		return (-1);
	ret_a = stack_swap(a);
	if (ret_a == -1)
		return (-1);
	ret_b = stack_swap(b);
	if (ret_b == -1)
		return (-1);
	if (!ret_a && !ret_b)
		return (0);
	if (ft_putstr_fd("ss\n", 1) == -1)
		return (-1);
	opps->ss++;
	opps->count++;
	return (1);
}
#include "push_swap.h"

int	is_empty(t_node *a)
{
	if (!a)
		return (1);
	return (0);
}

int	min(t_node *a)
{
	int	m;

	m = a->value;
	while (a)
	{
		if (a->value < m)
			m = a->value;
		a = a->next;
	}
	return (m);
}

int	get_the_index(int a, t_node *list)
{
	int	i;

	i = 0;
	if (!list)
		return (-1);
	while (list && list->value != a)
	{
		list = list->next;
		i++;
	}
	return (i);
}

int	simple_sort(t_node **a, t_node **b, t_opps *op)
{
	int	m;

	if (!a || !*a)
		return (-1);
	while (!is_empty(*a))
	{
		m = min(*a);
		while ((*a)->value != m)
		{
			if (list_size(*a) / 2 >= get_the_index(m, *a))
			{
				if (ra(a, op) == -1)
					return (-1);
			}
			else
			{
				if (rra(a, op) == -1)
					return (-1);
			}
		}
		if (pb(a, b, op) == -1)
			return (-1);
	}
	while (!is_empty(*b))
		if (pa(a, b, op) == -1)
			return (-1);
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:15 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/09 10:26:34 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*out;
	size_t	s_len;
	size_t	i;

	i = 0;
	if (s == NULL)
		return (NULL);
	if (start >= ft_strlen(s))
		s_len = 0;
	else
		s_len = ft_min(len, ft_strlen(s) - start);
	out = malloc(s_len + 1);
	if (!out)
		return (NULL);
	while (i < s_len && s[start + i])
	{
		out[i] = s[start + i];
		i++;
	}
	out[i] = '\0';
	return (out);
}

static int	ft_count_words(char *s, char c)
{
	int	counter;

	counter = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		if (*s && *s != c)
		{
			counter++;
			while (*s && *s != c)
				s++;
		}
	}
	return (counter);
}

static int	ft_free_all(char **arr, int k)
{
	while (k > 0)
	{
		free(arr[--k]);
	}
	free(arr);
	return (0);
}

static int	ft_fill(char **arr, char const *s, char c)
{
	int		k;
	size_t	len;

	k = 0;
	while (*s)
	{
		if (*s == c)
			s++;
		else
		{
			len = 0;
			while (s[len] && s[len] != c)
				len++;
			arr[k] = ft_substr(s, 0, len);
			if (!arr[k])
				return (ft_free_all(arr, k));
			k++;
			s += len;
		}
	}
	arr[k] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;

	if (!s)
		return (NULL);
	arr = malloc((ft_count_words((char *)s, c) + 1) * sizeof(char *));
	if (!arr)
		return (NULL);
	if (!ft_fill(arr, s, c))
		return (NULL);
	return (arr);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_push.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:49:15 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:26:38 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_push(t_node **dst, t_node **src)
{
	t_node	*node;

	if (!dst || !src || dst == src)
		return (-1);
	if (!*src)
		return (0);
	node = *src;
	*src = node->next;
	node->next = *dst;
	*dst = node;
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_reverse_rotate.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:25:31 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:26:41 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_reverse_rotate(t_node **stack)
{
	t_node	*curr;
	t_node	*prev;

	if (!stack || !(*stack) || !(*stack)->next)
		return (-1);
	curr = *stack;
	prev = NULL;
	while (curr->next)
	{
		prev = curr;
		curr = curr->next;
	}
	prev->next = NULL;
	curr->next = *stack;
	*stack = curr;
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:55:39 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:26:44 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_rotate(t_node **stack)
{
	t_node	*node;
	t_node	*curr;

	if (!stack)
		return (-1);
	if (!*stack || !(*stack)->next)
		return (0);
	node = *stack;
	*stack = node->next;
	curr = *stack;
	while (curr->next)
		curr = curr->next;
	curr->next = node;
	node->next = NULL;
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_swap.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:27:10 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:38:04 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_swap(t_node **stack)
{
	t_node	*node;

	if (!stack)
		return (-1);
	if (!*stack || !(*stack)->next)
		return (0);
	node = (*stack)->next;
	(*stack)->next = node->next;
	node->next = *stack;
	*stack = node;
	return (1);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   store_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:22 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/09 10:26:46 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_split(char **r)
{
	int	i;

	if (!r)
		return ;
	i = 0;
	while (r[i])
		free(r[i++]);
	free(r);
}

int	count(char **v, int ret)
{
	int		i;
	int		j;
	int		n;
	char	**r;

	n = 0;
	i = ret + 1;
	while (v[i])
	{
		r = ft_split(v[i++], ' ');
		if (!r)
			return (-1);
		j = 0;
		while (r[j])
			j++;
		free_split(r);
		if (j == 0)
			return (-1);
		n = n + j;
	}
	return (n);
}

static int	fill(char **r, int *tab, int *k)
{
	int	j;
	int	ok;

	j = 0;
	while (r[j])
	{
		ok = 1;
		tab[*k] = new_atoi(r[j++], &ok);
		if (ok == 0)
			return (0);
		(*k)++;
	}
	return (1);
}

int	*make_the_int_tab(int *size, char **v, int ret)
{
	int		i;
	int		k;
	int		*tab;
	char	**r;

	*size = count(v, ret);
	if (*size <= 0)
		return (NULL);
	tab = malloc(*size * sizeof(int));
	if (!tab)
		return (NULL);
	i = ret + 1;
	k = 0;
	while (v[i])
	{
		r = ft_split(v[i++], ' ');
		if (!r || !fill(r, tab, &k))
		{
			free_split(r);
			free(tab);
			return (NULL);
		}
		free_split(r);
	}
	return (tab);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   the_check_flags.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:30 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/09 10:34:54 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

static int	check_bench(char *c1)
{
	return (ft_strcmp("--bench", c1));
}

static int	check_flag(char *v)
{
	int		i;
	char	*s[5];

	i = 0;
	s[0] = "--adaptive";
	s[1] = "--simple";
	s[2] = "--medium";
	s[3] = "--complex";
	s[4] = NULL;
	while (s[i])
	{
		if (!ft_strcmp(s[i], v))
			return (i);
		i++;
	}
	return (-1);
}

static void	ft_fill(char *c1, char *c2, t_flags *f, int *count)
{
	if (check_flag(c1) == 0 || check_flag(c2) == 0)
	{
		f->mode = ADAPTIVE;
		(*count)++;
	}
	else if (check_flag(c1) == 1 || check_flag(c2) == 1)
	{
		f->mode = SIMPLE;
		(*count)++;
	}
	else if (check_flag(c1) == 2 || check_flag(c2) == 2)
	{
		f->mode = MEDIUM;
		(*count)++;
	}
	else if (check_flag(c1) == 3 || check_flag(c2) == 3)
	{
		f->mode = COMPLEX;
		(*count)++;
	}
	if (check_bench(c1) == 0 || check_bench(c2) == 0)
	{
		f->bench = 1;
		(*count)++;
	}
}

int	ft_flags(char *c1, char *c2, t_flags *f, int ac)
{
	int	count;

	count = 0;
	if (is_strnum(c1) == 0 && check_bench(c1) != 0 && check_flag(c1) == -1)
		return (-1);
	else if (is_strnum(c1) == 1 && ac == 2)
		return (0);
	if (!ft_strcmp(c1, c2) || (check_flag(c1) != -1 && check_flag(c2) != -1))
		return (-1);
	ft_fill(c1, c2, f, &count);
	return (count);
}
