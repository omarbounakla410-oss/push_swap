#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ===================== STRUCTS ===================== */

typedef struct s_node
{
        int             val;
        struct s_node   *next;
}       t_node;

typedef struct s_opps
{
        int     count;
}       t_opps;

/* ===================== OPERATIONS ===================== */

void ra(t_node **a, t_opps *op)
{
        t_node *first;
        t_node *last;

        if (!a || !*a || !(*a)->next)
                return ;
        first = *a;
        *a = first->next;
        first->next = NULL;
        last = *a;
        while (last->next)
                last = last->next;
        last->next = first;
        op->count++;
        write(1, "ra\n", 3);
}

void rra(t_node **a, t_opps *op)
{
        t_node *prev;
        t_node *last;

        if (!a || !*a || !(*a)->next)
                return ;
        prev = NULL;
        last = *a;
        while (last->next)
        {
                prev = last;
                last = last->next;
        }
        prev->next = NULL;
        last->next = *a;
        *a = last;
        op->count++;
        write(1, "rra\n", 4);
}

void pb(t_node **a, t_node **b, t_opps *op)
{
        t_node *tmp;

        if (!a || !*a)
                return ;
        tmp = *a;
        *a = tmp->next;
        tmp->next = *b;
        *b = tmp;
        op->count++;
        write(1, "pb\n", 3);
}

void pa(t_node **a, t_node **b, t_opps *op)
{
        t_node *tmp;

        if (!b || !*b)
                return ;
        tmp = *b;
        *b = tmp->next;
        tmp->next = *a;
        *a = tmp;
        op->count++;
        write(1, "pa\n", 3);
}

int is_sorted(t_node *a)
{
        while (a && a->next)
        {
                if (a->val > a->next->val)
                        return (0);
                a = a->next;
        }
        return (1);
}

/* ===================== YOUR CODE (unchanged) ===================== */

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

int list_size(t_node *list)
{
        int     i;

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
        int     i;

         i = 0;
         if(!list)
                 return (-1);
         while(list && list->val != a)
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
                
                m = min(*a);
                while ((*a)->val != m)
                {
                        if(list_size(*a)/2 >= get_the_index(m,*a))
                                ra(a,op);
                        else
                                rra(a,op);
                }
		 if (is_sorted(*a))
                        break;
                pb(a,b,op);
        }
        while (!is_empty(*b))
                pa(a,b,op);
        return (1);
}

/* ===================== TEST HELPERS ===================== */

static void add_back(t_node **head, int val)
{
        t_node *new;
        t_node *tmp;

        new = malloc(sizeof(t_node));
        if (!new)
                exit(1);
        new->val = val;
        new->next = NULL;
        if (!*head)
        {
                *head = new;
                return ;
        }
        tmp = *head;
        while (tmp->next)
                tmp = tmp->next;
        tmp->next = new;
}

static void print_stack(char *name, t_node *s)
{
        fprintf(stderr, "%s: ", name);
        while (s)
        {
                fprintf(stderr, "%d ", s->val);
                s = s->next;
        }
        fprintf(stderr, "\n");
}

static void free_stack(t_node *s)
{
        t_node *tmp;

        while (s)
        {
                tmp = s->next;
                free(s);
                s = tmp;
        }
}

/* ===================== MAIN ===================== */

int main(int argc, char **argv)
{
        t_node  *a;
        t_node  *b;
        t_opps  op;
        int     i;

        a = NULL;
        b = NULL;
        memset(&op, 0, sizeof(op));
        i = 1;
        while (i < argc)
                add_back(&a, atoi(argv[i++]));
        print_stack("before ", a);
        ft_simple_sort(&a, &b, &op);
        print_stack("after A", a);
        print_stack("after B", b);
        fprintf(stderr, "moves: %d | sorted: %s | B empty: %s\n", op.count,
                is_sorted(a) ? "YES" : "NO", b ? "NO" : "YES");
        free_stack(a);
        free_stack(b);
        return (0);
}
