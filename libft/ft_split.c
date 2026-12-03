/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/18 13:44:34 by mlrhali           #+#    #+#             */
/*   Updated: 2026/11/03 16:59:29 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_count_words(char *s, char c)
{
	int	counter;

	counter = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		if (*s && *s != c)
		{
			counter++;
			while (*s && *s != c)
				s++;
		}
	}
	return (counter);
}

static int	ft_free_all(char **arr, int k)
{
	while (k > 0)
	{
		free(arr[--k]);
	}
	free(arr);
	return (0);
}

static int	ft_fill(char **arr, char const *s, char c)
{
	int		k;
	size_t	len;

	k = 0;
	while (*s)
	{
		if (*s == c)
			s++;
		else
		{
			len = 0;
			while (s[len] && s[len] != c)
				len++;
			arr[k] = ft_substr(s, 0, len);
			if (!arr[k])
				return (ft_free_all(arr, k));
			k++;
			s += len;
		}
	}
	arr[k] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;

	if (!s)
		return (NULL);
	arr = malloc((ft_count_words((char *)s, c) + 1) * sizeof(char *));
	if (!arr)
		return (NULL);
	if (!ft_fill(arr, s, c))
		return (NULL);
	return (arr);
}
