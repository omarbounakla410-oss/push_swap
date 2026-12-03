/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 12:47:15 by mlrhali           #+#    #+#             */
/*   Updated: 2026/11/05 09:39:00 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>

static int	check_whitespaces(const char *str)
{
	int	i;

	i = 0;
	while (str[i] && (str[i] == ' ' || str[i] == '\t' || str[i] == '\n'
			|| str[i] == '\r' || str[i] == '\v' || str[i] == '\f'))
		i++;
	return (i);
}

static int	check_sign(const char *str, int i)
{
	if (str[i] == '-')
		return (-1);
	return (1);
}

int	ft_atoi(const char *nptr)
{
	long long	n;
	int			sign;
	int			i;
	int			digit;

	i = check_whitespaces(nptr);
	sign = check_sign(nptr, i);
	if (nptr[i] == '-' || nptr[i] == '+')
		i++;
	n = 0;
	while (nptr[i] && ft_isdigit(nptr[i]))
	{
		digit = nptr[i] - '0';
		if (n > ((LLONG_MAX - digit) / 10))
		{
			if (sign < 0)
				return (0);
			return (-1);
		}
		n = n * 10 + digit;
		i++;
	}
	return (sign * n);
}
