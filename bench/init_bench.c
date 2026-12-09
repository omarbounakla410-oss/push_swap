/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bench.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:40:25 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/05 12:53:24 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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
