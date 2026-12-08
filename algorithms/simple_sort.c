#include "../push_swap.h"

int is_empty(t_node *a)
{
	if(!a)
		return (1);
	return (0);
}

int min(t_node *a)
{
	int m;

	m = a->val;	
	while(a)
	{
		if(a->val < m)
			m = a->val;
		a = a->next;
	}
	return (m);
}
 
//khasna nzido 5ire wahed check dial 9bel ma tpushi l B wach dakchi  deja sorted oula la , w 3ad wach ndiro rotate oula reverse rotate

int ft_simple_sort(t_node **a ,t_node **b , t_opps *op)
{
	int m;

	if (!a || !*a)
		return (0);
	while (!is_empty(*a))
	{
		m = min(*a); 
		while ((*a)->val != m)
			ra(a,op);
		pb(a,b,op);
	}
	while (!is_empty(*b))
		pa(a,b,op);
	return (1);
}
	
