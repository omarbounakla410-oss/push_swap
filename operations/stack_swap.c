/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_swap.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:27:10 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 13:51:46 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
