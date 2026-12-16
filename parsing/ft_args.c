/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_args.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:00 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/16 11:20:02 by obounakl         ###   ########.fr       */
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

int	ft_args(t_node **a, char **v, int ret)
{
	int		i;
	int		*tab;
	int		size;
	t_node	*n;

	tab = NULL;
	tab = make_the_int_tab(&size, v, ret);
	if (!tab)
		return (-1);
	i = 0;
	while (i < size)
	{
		n = node_new(tab[i++]);
		if (!n)
		{
			free(tab);
			free_list(a);
			return (-1);
		}
		ft_lstadd_back(a, n);
	}
	free(tab);
	return (1);
}
