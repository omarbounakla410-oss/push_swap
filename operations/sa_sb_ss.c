/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sa_sb_ss.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:55:38 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 13:51:34 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	sa(t_node **a, t_opps *opps)
{
	int	ret;

	ret = stack_swap(a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("sa\n", 1) == -1)
		return (-1);
	opps->sa++;
	opps->count++;
	return (1);
}

int	sb(t_node **b, t_opps *opps)
{
	int	ret;

	ret = stack_swap(b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("sb\n", 1) == -1)
		return (-1);
	opps->sb++;
	opps->count++;
	return (1);
}

int	ss(t_node **a, t_node **b, t_opps *opps)
{
	int	ret_a;
	int	ret_b;

	if (!a || !b || !opps)
		return (-1);
	ret_a = stack_swap(a);
	if (ret_a == -1)
		return (-1);
	ret_b = stack_swap(b);
	if (ret_b == -1)
		return (-1);
	if (!ret_a && !ret_b)
		return (0);
	if (ft_putstr_fd("ss\n", 1) == -1)
		return (-1);
	opps->ss++;
	opps->count++;
	return (1);
}
