/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:22:16 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 20:02:05 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	get_max_bit(t_node *a)
{
	int	max_rank;
	int	k;

	k = 0;
	max_rank = list_size(a) - 1;
	while ((max_rank >> k) != 0)
	{
		k++;
	}
	return (k);
}

int	complex_sort(t_node **a, t_node **b, t_opps *opps)
{
	int	max_bit;
	int	i;
	int	j;
	int	n;

	n = list_size(*a);
	i = 0;
	max_bit = get_max_bit(*a);
	assign_ranks(*a);
	while (i < max_bit)
	{
		j = 0;
		while (j < n)
		{
			if (((((*a)->rank) >> i) & 1) == 0)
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
