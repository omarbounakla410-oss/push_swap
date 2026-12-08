#include <stdio.h>
#include <stdlib.h>

typedef struct s_node
{
        int             val;
        struct s_node   *next;
}       t_node;

typedef struct s_opps
{
        int     count;
}       t_opps;

/* ---------- operations ---------- */

/* take the top of src and put it on top of dst */
static void push(t_node **src, t_node **dst)
{
        t_node  *tmp;

        if (!src || !*src)
                return ;
        tmp = *src;
        *src = tmp->next;
        tmp->next = *dst;
        *dst = tmp;
}

void pa(t_node **a, t_node **b, t_opps *op)
{
        if (!b || !*b)
                return ;
        push(b, a);
        op->count++;
        printf("pa\n");
}

void pb(t_node **a, t_node **b, t_opps *op)
{
        if (!a || !*a)
                return ;
        push(a, b);
        op->count++;
        printf("pb\n");
}

/* first element becomes the last */
void ra(t_node **a, t_opps *op)
{
        t_node  *first;
        t_node  *last;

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
        printf("ra\n");
}

/* ---------- your code ---------- */

int is_empty(t_node *a)
{
        return (a == NULL);
}

int min(t_node *a)
{
        int     m;

        m = a->val;
        while (a)
        {
                if (a->val < m)
                        m = a->val;
                a = a->next;
        }
        return (m);
}

int ft_simple_sort(t_node **a, t_node **b, t_opps *op)
{
        int     m;

        if (!a || !*a)
                return (0);
        while (!is_empty(*a))
        {
                m = min(*a);
                while ((*a)->val != m)
                        ra(a, op);
                pb(a, b, op);
        }
        while (!is_empty(*b))
                pa(a, b, op);
        return (1);
}

/* ---------- test helpers ---------- */

static void add_back(t_node **lst, int val)
{
        t_node  *new;
        t_node  *cur;

        new = malloc(sizeof(t_node));
        if (!new)
                exit(1);
        new->val = val;
        new->next = NULL;
        if (!*lst)
        {
                *lst = new;
                return ;
        }
        cur = *lst;
        while (cur->next)
                cur = cur->next;
        cur->next = new;
}

static void print_list(const char *name, t_node *lst)
{
        printf("%s: ", name);
        while (lst)
        {
                printf("%d ", lst->val);
                lst = lst->next;
        }
        printf("\n");
}

static void free_list(t_node *lst)
{
        t_node  *tmp;

        while (lst)
        {
                tmp = lst->next;
                free(lst);
                lst = tmp;
        }
}

int main(int argc, char **argv)
{
        t_node  *a;
        t_node  *b;
        t_opps  op;
        int     i;

        a = NULL;
        b = NULL;
        op.count = 0;
        i = 1;
        while (i < argc)
                add_back(&a, atoi(argv[i++]));
        print_list("before", a);
        ft_simple_sort(&a, &b, &op);
        print_list("after ", a);
        print_list("b     ", b);
        printf("operations: %d\n", op.count);
        free_list(a);
        free_list(b);
        return (0);
}