/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pa_pb.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 13:27:36 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 13:51:24 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	pa(t_node **a, t_node **b, t_opps *opps)
{
	int	ret;

	ret = stack_push(a, b);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("pa\n", 1) == -1)
		return (-1);
	opps->pa++;
	opps->count++;
	return (1);
}

int	pb(t_node **a, t_node **b, t_opps *opps)
{
	int	ret;

	ret = stack_push(b, a);
	if (ret <= 0)
		return (ret);
	if (ft_putstr_fd("pb\n", 1) == -1)
		return (-1);
	opps->pb++;
	opps->count++;
	return (1);
}
