/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:51:12 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/10 11:25:25 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	adaptive_sort(t_node **a, t_node **b, double disorder, t_opps *opps)
{
	if (!a || !b || !opps)
		return (-1);
	if (disorder < 0.2)
	{
		opps->mode = SIMPLE;
		return (simple_sort(a, b, opps));
	}
	else if (disorder < 0.5)
	{
		opps->mode = MEDIUM;
		return (medium_sort(a, b, opps));
	}else
		opps->mode = COMPLEX;
			return (write(1," THE COMPLEX ALGO IS NOT AVAILABLE",34));
	return (0);
}
