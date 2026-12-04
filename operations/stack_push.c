/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_push.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:49:15 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/04 17:44:42 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	stack_push(t_node **dst, t_node **src)
{
	t_node	*node;

	if (!dst || !src || !(*src))
		return ;
	node = *src;
	*src = node->next;
	node->next = *dst;
	*dst = node;
}
