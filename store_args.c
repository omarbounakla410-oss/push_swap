/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   store_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:22 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/05 18:19:03 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	free_split(char **r)
{
	int	i;

	if (!r)
		return ;
	i = 0;
	while (r[i])
		free(r[i++]);
	free(r);
}

int	count(char **v, int ret)
{
	int		i;
	int		j;
	int		n;
	char	**r;

	n = 0;
	i = ret + 1;
	while (v[i])
	{
		r = ft_split(v[i++], ' ');
		if (!r)
			return (-1);
		j = 0;
		while (r[j])
			j++;
		free_split(r);
		if (j == 0)
			return (-1);
		n = n + j;
	}
	return (n);
}

static int	fill(char **r, int *tab, int *k)
{
	int	j;
	int	ok;

	j = 0;
	while (r[j])
	{
		ok = 1;
		tab[*k] = new_atoi(r[j++], &ok);
		if (ok == 0)
			return (0);
		(*k)++;
	}
	return (1);
}

int	*make_the_int_tab(int *size, char **v, int ret)
{
	int		i;
	int		k;
	int		*tab;
	char	**r;

	*size = count(v, ret);
	if (*size <= 0)
		return (NULL);
	tab = malloc(*size * sizeof(int));
	if (!tab)
		return (NULL);
	i = ret + 1;
	k = 0;
	while (v[i])
	{
		r = ft_split(v[i++], ' ');
		if (!r || !fill(r, tab, &k))
		{
			free_split(r);
			free(tab);
			return (NULL);
		}
		free_split(r);
	}
	return (tab);
}
