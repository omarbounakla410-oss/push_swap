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

	m = a->value;	
	while(a)
	{
		if(a->value < m)
			m = a->value;
		a = a->next;
	}
	return (m);
}

int list_size(t_node *list)
{
	int	i;
	
	if(!list)
		return (0);
	i = 0;
	while(list)
	{
		i++;
		list = list->next;
	}
 	return (i);
}

int get_the_index(int a , t_node *list)
{
	int	i;

	 i = 0;
	 if(!list)
		 return (-1);
	 while(list && list->value != a)
	 {
		 list = list->next;
		 i++;
	 }
	 return (i);
}

int ft_simple_sort(t_node **a ,t_node **b , t_opps *op)
{
	int m;

	if (!a || !*a)
		return (0);
	while (!is_empty(*a))
	{
		if (is_sorted(*a))
                	break;
		m = min(*a); 
		while ((*a)->value != m)
		{	
			if (list_size(*a)/2 >= get_the_index(m,*a))
			
				if (ra(a,op) == -1)
					return (-1);
			else
				if (rra(a,op) == -1)
					return (-1);
		}
		if(pb(a,b,op) == -1)
			return (-1);
	}
	while (!is_empty(*b))
		if(pa(a,b,op) == -1)
			return (-1);
	return (1);
}
	
