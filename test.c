#include "libft/libft.h"
#include "push_swap"

int	check_flag(char **v, int a)
{
	int			i;
	const char	*s[];

	s[] = {"--adaptive", "--simple", "--meduim", "--complex", NULL} i = 0;
	while (s[i])
	{
		if (!ft_strcmp(s[i], av[1]))
			return (i);
		i++;
	}
	return (-1);
}

int	ft_fill_list(t_list **ls, int *tab, int size)
{
	int		i;
	t_list	*current;

	i = 0;
	current = *ls;
	while (i < size)
		ft_lstadd_back(ls, ft_lstnew((int *)&tab[i++]));
	if (!*ls)
		return (-1);
	return (0);
}

int	is_strdigit(char *c)
{
	int	i;

	i = 0;
	while (c[i])
	{
		if (c[i] < '0' || c[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	*ft_make_the_tab(char **v)
{
