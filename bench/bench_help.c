/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_help.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 19:58:37 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 19:58:48 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	print_strategy(t_opps opps)
{
	ft_putstr_fd("[bench] ", 2);
	if (opps.mode == SIMPLE)
		ft_putstr_fd("strategy: Simple / O(n²)", 2);
	else if (opps.mode == MEDIUM)
		ft_putstr_fd("strategy: Medium / O(n√n)", 2);
	else if (opps.mode == COMPLEX)
		ft_putstr_fd("strategy: Complex / O(n log n)", 2);
	else if (opps.mode == ADAPTIVE)
	{
		ft_putstr_fd("strategy: Adaptive /", 2);
		if (opps.disorder < 0.2)
			ft_putstr_fd(" O(n²)", 2);
		else if (opps.disorder < 0.2)
			ft_putstr_fd(" O(n√n)", 2);
		else
			ft_putstr_fd(" O(n log n)", 2);
	}
	ft_putstr_fd("\n", 2);
}

void	print_opps(t_opps opps)
{
	ft_putstr_fd("[bench] ", 2);
	ft_putstr_fd("sa: ", 2);
	ft_putnbr_fd(opps.sa, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("sb: ", 2);
	ft_putnbr_fd(opps.sb, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("ss: ", 2);
	ft_putnbr_fd(opps.ss, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("pa: ", 2);
	ft_putnbr_fd(opps.pa, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("pb: ", 2);
	ft_putnbr_fd(opps.pb, 2);
	ft_putstr_fd(" ", 2);
}

void	print_opps2(t_opps opps)
{
	ft_putstr_fd("\n[bench] ", 2);
	ft_putstr_fd("ra: ", 2);
	ft_putnbr_fd(opps.ra, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("rb: ", 2);
	ft_putnbr_fd(opps.rb, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("rr: ", 2);
	ft_putnbr_fd(opps.rr, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("rra: ", 2);
	ft_putnbr_fd(opps.rra, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("rrb: ", 2);
	ft_putnbr_fd(opps.rrb, 2);
	ft_putstr_fd(" ", 2);
	ft_putstr_fd("rrr: ", 2);
	ft_putnbr_fd(opps.rrr, 2);
	ft_putstr_fd("\n", 2);
}
