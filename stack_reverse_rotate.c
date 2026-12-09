/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_reverse_rotate.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:25:31 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/05 12:49:01 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
