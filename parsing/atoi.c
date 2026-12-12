/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atoi.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:17:38 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/12 13:51:53 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"


int	is_strnum(char *c)
{
	int	i;

	i = 0;
	if (c[i] == '-' || c[i] == '+')
		i++;
	if (!c[i])
		return (0);
	while (c[i])
	{
		if (c[i] < '0' || c[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

long	the_num(char *c)
{
	int		i;
	long	nb;

	i = 0;
	nb = 0;
	while (c[i])
	{
		nb = nb * 10 + (c[i] - '0');
		i++;
		if (nb > (long)INT_MAX + 1)
			return (nb);
	}
	return (nb);
}

int	new_atoi(char *c, int *check)
{
	int		i;
	int		sign;
	long	nb;

	sign = 1;
	i = 0;
	if (c[0] == '-' || c[0] == '+')
	{
		if (c[0] == '-')
			sign = -1;
		i++;
	}
	if (!is_strnum(&c[i]))
		return (*check = 0, 0);
	nb = the_num(&c[i]);
	if ((nb > INT_MAX && sign == 1) || (sign == -1 && nb > (long)INT_MAX + 1))
		return (*check = 0, 0);
	return (nb * sign);
}
