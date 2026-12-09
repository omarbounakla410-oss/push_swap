/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_duplicates.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:38:55 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/05 17:49:27 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int check_duplicates(t_node *list)
{
    t_node *curr1; 
    t_node *curr2;

    curr1 = list;
    while (curr1)
    {
        curr2 = curr1->next;
        while (curr2)
        {
            if (curr1->value == curr2->value)
                return (1);
            curr2 = curr2->next;
        }
        curr1 = curr1->next;
    }
    return (0);
}
