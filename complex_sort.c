#include "push_swap.h"
#include <stdio.h>

int the_digit(int val, int i)
{
    int p;
    int j;

    if(val == 0)
        return (0);
    p = 10;
    j = 0 ;
    while(j++ < i)
        p = p*10;
    val = val%p;
    j = 0 ;
    while(j++ < i)
        val /= 10;
    return (val);
}
static int	min2(t_node *a, int i)
{
	int	m;

	m = the_digit(a->value, i);
	while (a)
	{
		if (the_digit(a->value, i) < m)
			m = the_digit(a->value, i);
		a = a->next;
	}
	return (m);
}
int one_zero_element(t_node *a)
{
    if (!a || !(a->next))
        return(1);
    return (0);
}
int complex_sort(t_node **a ,  t_node **b , t_opps *op)
{  
    int i;
    int m;
    t_node *head;
    i = 0;
    if(is_sorted(*a))
        return (1);
    while(!is_sorted(*a))
    {

        while(!one_zero_element(*a))
        {
            head = *a;
            m = min2(*a,i);
            while(head)
            {
                if (m == the_digit(head->value,i))
                 
            }
        }
        while (!is_empty(*b))
            if(pa())

    }
}
