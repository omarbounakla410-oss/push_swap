/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_reverse_rotate.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:25:31 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/04 18:27:00 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void    stack_reverse_rotate(t_node **stack)
{
    t_node  *curr;

    if (!stack || !(*stack) || !*(stack)->next)
}