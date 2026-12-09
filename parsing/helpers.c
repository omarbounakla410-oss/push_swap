/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:04 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/08 21:40:44 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	ft_error(void)
{
	write(1, "error", 5);
	return (0);
}

void    init_bench(t_opps *opps, t_flags *flags)
{
    opps->sa = 0;
    opps->sb = 0;
    opps->ss = 0;
    opps->pa = 0;
    opps->pb = 0;
    opps->ra = 0;
    opps->rb = 0;
    opps->rr = 0;
    opps->rra = 0;
    opps->rrb = 0;
    opps->rrr = 0;
    opps->count = 0;
    opps->mode = flags->mode;
    opps->disorder = 0;
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		i++;
	}
	return (i);
}

size_t	ft_min(size_t a, size_t b)
{
	if (a < b)
		return (a);
	return (b);
}
