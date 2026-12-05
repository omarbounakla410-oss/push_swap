#include "push_swap.h"
#include <stdio.h>
#include <unistd.h>


void	print_list(t_node *head)
{
	if(!head)
		return;
	while (head)
	{
		printf("%d\n", head->value);
		head = head->next;
	}
}
int	main(int ac, char **av)
{
	t_node	*a;
	t_node	*b;
	t_flags	flags;
	t_opps	opps;
	int		ret;

	a = NULL;
	b = NULL;
	ret = 0;
	if (ac < 2)
		return (0);
	flags.mode = ADAPTIVE;
	flags.bench = 0;
	ret = ft_flags(av[1], av[2], &flags, ac);
	if (ret == -1)
		return (ft_error());
	init_bench(&opps);
	if (ft_args(&a, av, ret) == -1)
		return (ft_error());
	printf("%d    %d\n", flags.mode,flags.bench);
	print_list(a);
	free(a);
}
