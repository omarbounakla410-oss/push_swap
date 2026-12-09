/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_push.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 16:49:15 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/05 13:12:53 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	stack_push(t_node **dst, t_node **src)
{
	t_node	*node;

	if (!dst || !src || dst == src)
		return (-1);
	if (!*src)
		return (0);
	node = *src;
	*src = node->next;
	node->next = *dst;
	*dst = node;
	return (1);
}
