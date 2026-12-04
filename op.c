#include "push_swap.h"


void  ft_sab(t_node **list , char c)
{
    int temp ; 

    if( !list ||  !*list  || !(*list)->next  )
        return ;
    
    temp  = (*list)->i;
    (*list)->i = (*list)->next->i;
    (*list)->next->i = temp ;
    if(c == 'a')
        write(1,"sa\n",3);
    else
        write(1,"sb\n",3);
}

void ft_ss(t_node **list)
{
    ft_sab(list,'a');
    ft_sab(list,'b');
    write(1, "ss\n", 3);
}

static void ft_push(t_node **src, t_node **dst)
{
    t_node *node; 

	if (!src || !dst || !*src)
		return ;
    node = *src ;
    (*src) = (*src)->next;
    node->next = *dst;
    *dst = node;
}

void ft_pa(t_node **a, t_node **b)
{
    if (!b || !*b)
		return ;
    ft_push(b,a);
    write(1,"pa\n",3);
}

void ft_pb(t_node **a, t_node **b)
{
    if (!a || !*a)
		return ;
    ft_push(a,b);
    write(1,"pb\n",3);
}

static void ft_rotate(t_node **la)
{
    t_node *current ; 
    t_node *tmp ;

    if(!la || !*la || !(*la)->next)
        return;
    tmp = *la;
    current = *la;
    *la = (*la)->next;

    while(current->next)
    {
        current = current->next;
    }
    tmp->next = NULL;
    current->next = tmp;

}

void ft_ra(t_node **a)
{
    if (!a || !*a || !(*a)->next)
		return ;
    ft_rotate(a);
    write(1,"ra\n",3);
}

void ft_rb(t_node **b)
{
    if (!b || !*b || !(*b)->next)
		return ;
    ft_rotate(b);
    write(1,"rb\n",3);
}
void ft_rr(t_node **a,t_node **b)
{
   ft_rotate(a);
   ft_rotate(b);
    write(1,"rr\n",3);
}
