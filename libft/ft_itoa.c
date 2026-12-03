/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 10:56:58 by mlrhali           #+#    #+#             */
/*   Updated: 2026/11/04 16:50:06 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	get_len(long n)
{
	size_t	c;

	c = 0;
	if (n <= 0)
	{
		c++;
		n = -n;
	}
	while (n > 0)
	{
		n /= 10;
		c++;
	}
	return (c);
}

char	*ft_itoa(int n)
{
	long	nb;
	char	*out;
	size_t	len;

	if (n == 0)
		return (ft_strdup("0"));
	nb = n;
	len = get_len(nb);
	out = malloc(len + 1);
	if (!out)
		return (NULL);
	out[len--] = '\0';
	if (nb < 0)
	{
		out[0] = '-';
		nb = -nb;
	}
	while (nb > 0)
	{
		out[len] = '0' + nb % 10;
		nb /= 10;
		len--;
	}
	return (out);
}
