/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ra_rb_rr.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:35:57 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/05 13:42:04 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	ra(t_node **a, t_opps *opps)
{
	int	ret;

	if (!a || !opps)
		return (-1);
	ret = stack_rotate(a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("ra\n", 1) == -1)
		return (-1);
	opps->ra++;
	opps->count++;
	return (1);
}

int	rb(t_node **b, t_opps *opps)
{
	int	ret;

	if (!b || !opps)
		return (-1);
	ret = stack_rotate(b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("rb\n", 1) == -1)
		return (-1);
	opps->rb++;
	opps->count++;
	return (1);
}

int	rr(t_node **a, t_node **b, t_opps *opps)
{
	int	ret_a;
	int	ret_b;

	if (!a || !b || !opps)
		return (-1);
	ret_a = stack_rotate(a);
	if (ret_a == -1)
		return (-1);
	ret_b = stack_rotate(b);
	if (ret_b == -1)
		return (-1);
	if (ret_a == 0 && ret_b == 0)
		return (0);
	if (ft_putstr_fd("rr\n", 1) == -1)
		return (-1);
	opps->rr++;
	opps->count++;
	return (1);
}
