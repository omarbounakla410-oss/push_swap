/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:55:39 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/05 13:13:02 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
