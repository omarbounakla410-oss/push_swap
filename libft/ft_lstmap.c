/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 11:14:24 by mlrhali           #+#    #+#             */
/*   Updated: 2026/11/05 09:51:56 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*head;
	t_list	*curr_lst;
	t_list	*curr;
	void	*content;

	if (lst == NULL || f == NULL || del == NULL)
	{
		return (NULL);
	}
	head = NULL;
	curr_lst = lst;
	while (curr_lst)
	{
		content = f(curr_lst->content);
		curr = ft_lstnew(content);
		if (!curr)
		{
			del(content);
			ft_lstclear(&head, del);
			return (NULL);
		}
		ft_lstadd_back(&head, curr);
		curr_lst = curr_lst->next;
	}
	return (head);
}
