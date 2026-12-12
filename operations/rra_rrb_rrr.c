/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rra_rrb_rrr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:43:20 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 13:51:30 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	rra(t_node **a, t_opps *opps)
{
	int	ret;

	if (!a || !opps)
		return (-1);
	ret = stack_reverse_rotate(a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("rra\n", 1) == -1)
		return (-1);
	opps->rra++;
	opps->count++;
	return (1);
}

int	rrb(t_node **b, t_opps *opps)
{
	int	ret;

	if (!b || !opps)
		return (-1);
	ret = stack_reverse_rotate(b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("rrb\n", 1) == -1)
		return (-1);
	opps->rrb++;
	opps->count++;
	return (1);
}

int	rrr(t_node **a, t_node **b, t_opps *opps)
{
	int	ret_a;
	int	ret_b;

	if (!a || !b || !opps)
		return (-1);
	ret_a = stack_reverse_rotate(a);
	if (ret_a == -1)
		return (-1);
	ret_b = stack_reverse_rotate(b);
	if (ret_b == -1)
		return (-1);
	if (!ret_a && !ret_b)
		return (0);
	if (ft_putstr_fd("rrr\n", 1) == -1)
		return (-1);
	opps->rrr++;
	opps->count++;
	return (1);
}
