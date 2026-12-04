/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:55:39 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/04 17:12:14 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	stack_rotate(t_node **stack)
{
	t_node	*node;
	t_node	*curr;

	if (!stack || !(*stack) || !(*stack)->next)
		return ;
	node = *stack;
	*stack = (*stack)->next;
	curr = *stack;
	while (curr->next)
		curr = curr->next;
	curr->next = node;
	node->next = NULL;
}
