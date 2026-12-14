/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   the_check_flags.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 18:18:30 by obounakl          #+#    #+#             */
/*   Updated: 2026/12/14 07:35:32 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

static int	check_bench(char *c1)
{
	return (ft_strcmp("--bench", c1));
}

static int	check_flag(char *v)
{
	int		i;
	char	*s[5];

	i = 0;
	s[0] = "--adaptive";
	s[1] = "--simple";
	s[2] = "--medium";
	s[3] = "--complex";
	s[4] = NULL;
	while (s[i])
	{
		if (!ft_strcmp(s[i], v))
			return (i);
		i++;
	}
	return (-1);
}

static void	ft_fill(char *c1, char *c2, t_flags *f, int *count)
{
	if (check_flag(c1) == 0 || check_flag(c2) == 0)
	{
		f->mode = ADAPTIVE;
		(*count)++;
	}
	else if (check_flag(c1) == 1 || check_flag(c2) == 1)
	{
		f->mode = SIMPLE;
		(*count)++;
	}
	else if (check_flag(c1) == 2 || check_flag(c2) == 2)
	{
		f->mode = MEDIUM;
		(*count)++;
	}
	else if (check_flag(c1) == 3 || check_flag(c2) == 3)
	{
		f->mode = COMPLEX;
		(*count)++;
	}
	if (check_bench(c1) == 0 || check_bench(c2) == 0)
	{
		f->bench = 1;
		(*count)++;
	}
}

int	ft_flags(char *c1, char *c2, t_flags *f, int ac)
{
	int	count;

	count = 0;
	if (is_strnum(c1) == 0 && check_bench(c1) != 0 && check_flag(c1) == -1)
		return (-1);
	else if (((check_flag(c1) || check_bench(c1)) && ac == 2))
		exit(1);
	else if (ac == 3 && (check_flag(c1) != -1 || check_bench(c1) == 0)
		&& (check_flag(c2) != -1 || check_bench(c2) == 0))
		exit(1);
	else if ((is_strnum(c1) == 1 && ac == 2))
		return (0);
	if (!ft_strcmp(c1, c2) || (check_flag(c1) != -1 && check_flag(c2) != -1))
		return (-1);
	ft_fill(c1, c2, f, &count);
	return (count);
}
