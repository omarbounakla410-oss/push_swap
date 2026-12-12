/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:18:55 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 13:51:00 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
