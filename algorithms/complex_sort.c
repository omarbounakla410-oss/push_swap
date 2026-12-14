/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:22:16 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/14 14:11:36 by mlrhali          ###   ########.fr       */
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
	while (i < max_bit && !is_sorted(*a))
	{
		j = 0;
		while (j < n)
		{
			if (((((*a)->rank) >> i) & 1) == 0)
			{
				if (pb(a, b, opps) == -1)
					return (-1);
			}
			else if (ra(a, opps) == -1)
				return (-1);
			j++;
		}
		while (*b)
			pa(a, b, opps);
		i++;
	}
	return (1);
}
