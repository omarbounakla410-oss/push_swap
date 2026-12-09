/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_args.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:00 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/09 10:37:06 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


void	ft_lstadd_back(t_node **lst, t_node *new)
{
	t_node	*curr;

	if (lst == NULL || new == NULL)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	curr = *lst;
	while (curr->next)
		curr = curr->next;
	curr->next = new;
}

int	ft_args(t_node **a, char **v, int ret)
{
	int		i;
	int		*tab;
	t_node	*head;
	int		size;

	tab = NULL;
	tab = make_the_int_tab(&size, v, ret);
	head = *a;
	if (!tab)
		return (-1);
	i = 0;
	while (i < size)
		ft_lstadd_back(a, node_new(tab[i++]));
	free(tab);
	return (1);
}
