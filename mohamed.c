/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mohamed.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 15:25:36 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/04 19:16:10 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "push_swap.h"

double	compute_disorder(t_node *list)
{
	double	mistakes;
	double	total_pairs;
	t_node	*curr1;
	t_node	*curr2;

	curr1 = list;
	mistakes = 0;
	total_pairs = 0;
	while (curr1)
	{
		curr2 = curr1->next;
		while (curr2)
		{
			total_pairs++;
			if (curr1->value > curr2->value)
				mistakes++;
			curr2 = curr2->next;
		}
		curr1 = curr1->next;
	}
	if (total_pairs == 0)
		return (0);
	return (mistakes / total_pairs);
}

int	ft_error(void)
{
	ft_putstr_fd("Error\n", 2);
	return (1);
}

int	adaptive_sort(t_node *a, t_node *b, double disorder)
{
	if (disorder < 0.2)
		return (simple_sort(a, b));
	else if (disorder < 0.5)
		return (medium_sort(a, b));
	return (complex_sort(a, b));
}

int	sort(t_node *a, t_node *b, int mode)
{
	double	disorder;

	if (check_duplicates(a))
		return (free_stack(&a), ft_error());
	if (is_sorted(a))
		return (free_stack(&a), 0);
	if (mode == ADAPTIVE)
	{
		disorder = compute_disorder(a);
		return (adaptive_sort(a, b, disorder));
	}
	else if (mode == SIMPLE)
		return (simple_sort(a, b));
	else if (mode == MEDIUM)
		return (medium_sort(a, b));
	else if (mode == COMPLEX)
		return (complex_sort(a, b));
	return (-1);
}

int	main(int ac, char **av)
{
	t_node	*a;
	t_node	*b;
	int		mode;
	char	**flags;

	flags = NULL;
	a = NULL;
	b = NULL;
	if (ac < 2)
		return (0);
	mode = check_flag(av, &ac);
	if (mode == -1)
		return (ft_error());
	if (parse_args(&a, ac, av, *flags) == -1)
		return (free_stack(&a), ft_error());
	if (check_duplicates(a))
		return (free_stack(&a), ft_error());
	if (is_sorted(a))
		return (free_stack(&a), 0);
	if (sort(a, b, mode) == -1)
		return (free_stack(&a), ft_error());
	free_stack(&a);
	free_stack(&b);
	return (0);
}
