/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 15:16:28 by mlrhali           #+#    #+#             */
/*   Updated: 2026/11/05 09:53:03 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*out;

	if (!s1 || !s2)
	{
		return (NULL);
	}
	out = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!out)
		return (NULL);
	ft_memcpy(out, s1, ft_strlen(s1));
	ft_memcpy(out + ft_strlen(s1), s2, ft_strlen(s2));
	out[ft_strlen(s1) + ft_strlen(s2)] = '\0';
	return (out);
}
