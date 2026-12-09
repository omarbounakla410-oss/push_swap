/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 20:30:21 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/08 22:08:03 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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

void	push_chunks(t_node **a, t_node **b, t_opps *opps, int c_size)
{
	int	pushed;
	int n;
	pushed = 0;
	n = list_size(*a);
	while (*a)
	{
		if (is_sorted(*a)  && (*a)->rank == n - list_size(*a))
			break;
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
