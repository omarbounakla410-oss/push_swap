/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 18:51:56 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/09 10:57:44 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

#include <stdio.h>

int	ft_sort(t_node **a, t_node **b, t_mode mode, t_opps *opps)
{
	double	disorder;

	if (check_duplicates(*a))
		return (-1);
	disorder = compute_disorder(*a);
	opps->disorder = disorder;
	if (is_sorted(*a))
		return (0);
	if (mode == ADAPTIVE)
	{
		return (adaptive_sort(a, b, disorder, opps));
	}
	else if (mode == SIMPLE)
		return (simple_sort(a, b, opps));
	else if (mode == MEDIUM)
		return (medium_sort(a, b, opps));
	// else if (mode == COMPLEX)
	// 	return (complex_sort(a, b, opps));
	return (1);
}

void display_list(t_node *stack)
{
	while (stack)
	{
		printf("%d ", stack->value);
		stack = stack->next;
		/* code */
	}
	printf("\n");
}

int	main(int ac, char **av)
{
	t_node	*a;
	t_node	*b;
	t_flags	flags;
	t_opps	opps;
	int		ret;

	a = NULL;
	b = NULL;
	ret = 0;
	if (ac < 2)
		return (0);
	flags.mode = ADAPTIVE;
	flags.bench = 0;
	ret = ft_flags(av[1], av[2], &flags, ac);
	if (ret == -1)
		return (ft_error());
	init_bench(&opps, &flags);
	if (ft_args(&a, av, ret) == -1)
		return (ft_error());
	if (ft_sort(&a, &b, flags.mode, &opps) == -1)
		return (ft_error());
	// if (flags.bench == 1)
	// 	print_opps(&opps);
	return (0);
}
