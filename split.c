/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:15 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/05 18:18:59 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*out;
	size_t	s_len;
	size_t	i;

	i = 0;
	if (s == NULL)
		return (NULL);
	if (start >= ft_strlen(s))
		s_len = 0;
	else
		s_len = ft_min(len, ft_strlen(s) - start);
	out = malloc(s_len + 1);
	if (!out)
		return (NULL);
	while (i < s_len && s[start + i])
	{
		out[i] = s[start + i];
		i++;
	}
	out[i] = '\0';
	return (out);
}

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
