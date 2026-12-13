/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_args.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:00 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/12 22:36:26 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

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

int	ft_args(t_node **a, char **v, int ac, int ret)
{
	int	i;
	int	*tab;
	int	size;

	if (ac == ret + 1)
		return (-1);
	tab = NULL;
	tab = make_the_int_tab(&size, v, ret);
	if (!tab)
		return (-1);
	i = 0;
	while (i < size)
		ft_lstadd_back(a, node_new(tab[i++]));
	free(tab);
	return (1);
}
