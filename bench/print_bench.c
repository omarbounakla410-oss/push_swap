/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:13:09 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/13 10:08:15 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	ft_putnbr_fd(int n, int fd)
{
	char	c;

	if (n == -2147483648)
	{
		write(fd, "-2147483648", 11);
		return ;
	}
	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n > 9)
	{
		ft_putnbr_fd(n / 10, fd);
		ft_putnbr_fd(n % 10, fd);
	}
	else
	{
		c = n + '0';
		write(fd, &c, 1);
	}
}

void	ft_putchar(char c, int fd)
{
	write(fd, &c, 1);
}

void	print_bench(t_opps opps ,  t_flags f)
{
	int	i;

	i = (int)(opps.disorder * 10000);
	ft_putstr_fd("[bench] disorder:  ", 2);
	ft_putnbr_fd(i / 100, 2);
	ft_putstr_fd(",", 2);
	ft_putchar((i % 100) / 10 + '0', 2);
	ft_putchar((i % 100) % 10 + '0', 2);
	ft_putstr_fd("%\n", 2);
	print_strategy(opps, f);
	ft_putstr_fd("[bench] total_ops : ", 2);
	ft_putnbr_fd(opps.count, 2);
	ft_putstr_fd("\n", 2);
	print_opps(opps);
	print_opps2(opps);
}
