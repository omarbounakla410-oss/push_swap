/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_swap.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:27:10 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/04 16:46:07 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	stack_swap(t_node **stack)
{
	t_node	*node;

	if (!stack || !(*stack) || !((*stack)->next))
		return ;
	node = (*stack)->next;
	(*stack)->next = (*stack)->next->next;
	node->next = (*stack);
	*stack = node;
}
