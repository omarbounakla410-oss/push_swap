/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:13:10 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/11 13:15:26 by mlrhali          ###   ########.fr       */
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
