/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_args.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:00 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/05 18:18:49 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_node	*node_new(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (node == NULL)
	{
		return (NULL);
	}
	node->value = value;
	node->next = NULL;
	return (node);
}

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
