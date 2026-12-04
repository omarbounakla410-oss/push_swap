/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_sorted.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:31:18 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/04 15:42:09 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int is_sorted(t_list *list)
{
    t_list *curr;
    t_list *next;

    curr = list; 
    next = list->next;
    while (curr && next)
    {
        if (curr->value <= next->value)
            return (1);
        curr = next;
        next = next->next;
    }
    return (1);
}