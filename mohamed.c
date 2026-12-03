/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mohamed.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:25:36 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/03 16:10:40 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "libft/libft.h"

unsigned int	ft_lstsize(t_list *list)
{
	unsigned int	i;

	i = 0;
	while (list)
	{
		i++;
		list = list->next;
	}
	return (i);
}

double	compute_disorder(t_list *list)
{
	double	mistakes;
	double	total_pairs;
	t_list	*curr1;
	t_list	*curr2;

	curr1 = list;
	mistakes = 0;
	total_pairs = 0;
	while (curr1)
	{
		curr2 = curr1->next;
		while (curr2)
		{
			total_pairs++;
			if (curr1->i > curr2->i)
				mistakes++;
			curr2 = curr2->next;
		}
		curr1 = curr1->next;
	}
	if (total_pairs == 0)
		return (0);
	return (mistakes / total_pairs);
}
int ft_error()
{
    ft_putstr_fd("Error\n", 1);
    return (0);
}
// return dial parsing dial lflag ->> 0 = adaptive |1 = simple | 2 = medium | 3 complex


int	adaptive_sort(t_list *a, t_list *b, double disorder)
{
	if (disorder < 0.2)
		return (simple_sort(a, b));
	else if (disorder < 0.5)
		return (medium_sort(a, b));
	return (complex_sort(a, b));
}


int	sort(t_list *a, t_list *b, int mode)
{
	double	disorder;

	if (mode == 0)
	{
		disorder = compute_disorder(a);
		return (adaptive_sort(a, b, disorder));
	}
	else if (mode == 1)
		return (simple_sort(a, b));
	else if (mode == 2)
		return (medium_sort(a, b));
	else if (mode == 3)
		return (complex_sort(a, b));
	return (-1);
}


int	main(int ac, char **av)
{
	t_list	*a;
	t_list	*b;
	int		mode;

	a = NULL;
	b = NULL;
	if (ac < 2)
		return (0);
	mode = check_flag(av, &ac);
	if (mode == -1)
		return (ft_error());
	if (parse_args(&a, ac, av) == -1)
		return (free_stack(&a), ft_error());
	if (check_duplicates(a))
		return (free_stack(&a), ft_error());
	if (is_sorted(a))
		return (free_stack(&a), 0);
	if (sort(a, b, mode) == -1)
		return (free_stack(&a), ft_error());
	free_stack(&a);
	return (0);
}
