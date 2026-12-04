#include "push_swap.h"

static int      ftstrlen(const char *str, char c)
{
        int     i;

        i = 0;
        while (str[i] && str[i] != c)
                i++;
        return (i);
}

static int      count_word(const char *str, char c)
{
        int     i;
        int     count;

        count = 0;
        i = 0;
        while (str[i])
        {
                while (str[i] == c)
                        i++;
                if (str[i] && str[i] != c)
                {
                        count++;
                        while (str[i] && str[i] != c)
                                i++;
                }
        }
        return (count);
}

static char     *ft_copy(const char *str, char c)
{
        int             i;
        int             len;
        char    *s;

        i = 0;
        len = ftstrlen(str, c);
        s = malloc(sizeof(char) * (len + 1));
        if (!s)
                return (NULL);
        while (str[i] && str[i] != c)
        {
                s[i] = str[i];
                i++;
        }
        s[i] = '\0';
        return (s);
}

static int      add_word(char **r, const char *str, int *i, char c)
{
        r[*i] = ft_copy(str, c);
        if (!r[*i])
        {
                while (*i >= 0)
                {
                        free(r[*i]);
                        (*i)--;
                }
                return (0);
        }
        (*i)++;
        return (1);
}

char    **ft_split(const char *str, char c)
{
        int             i;
        char    **r;
        int             j;

        if (!str)
                return (NULL);
        j = 0;
        i = 0;
        r = malloc(sizeof(char *) * (count_word(str, c) + 1));
        if (!r)
                return (NULL);
        while (str[i])
        {
                while (str[i] == c)
                        i++;
                if (str[i] && !add_word(r, &str[i], &j, c))
                {
                        free(r);
                        return (NULL);
                }
                while (str[i] && str[i] != c)
                        i++;
        }
        r[j] = NULL;
        return (r);
}
static int      ft_sign(char c, int *i)
{
        int     sign;

        sign = 1;
        if (c == '-')
        {
                sign = -1;
                (*i)++;
        }
        else if (c == '+')
        {
                sign = 1;
                (*i)++;
        }
        return (sign);
}

long    ft_atoi(const char *nptr)
{
        int             i;
        long    nb;
        int             sign;
        long    p;

        i = 0;
        nb = 0;
        sign = 1;
        while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
                i++;
        sign = ft_sign(nptr[i], &i);
        while (nptr[i] >= '0' && nptr[i] <= '9')
        {
                nb = nb * 10 + (nptr[i] - '0');
                i++;
        }
        return ((nb * sign));
}
int is_num(char *c)
{
    int i ;
    
    i = 0 ;
    while(c[i])
    {
        if(c[i] < '0' || c[i] > '9')
            return (0);
        i++; 
    }
    return (1);
}
int ft_cmp(char *c1 , char *c2)
{
        int i;

        i = 0 ;
        while(c1[i] && c2[i] && c2[i] == c1[i])
                i++;
        return (unsigned char)c1[i] - (unsigned char)c2[i] ; 
}
int is_flag(char *c)
{
        const char *s[] = {"--simple", "--medium", "--complex" , "--adaptive" , NULL};

        int i ; 

        i = 0 ;
        while(s[i])
        {
                if(!ft_cmp(s[i],c))
                        return 1;
                i++;
        }
        return (0);
}

void add_node(t_list **l , int v)
{
        t_list *current ; 
        t_list *new ; 

        if(!l)
                return ;
        new = malloc(sizeof(t_list));
        new->next = NULL;
        new->i = v;
        if(!*l)
        {
                *l = new;
                return ;
        }
        current = *l;
        while(current->next)
                current = current->next;
        current->next = new;
}
void  ft_make_ls(char **c, t_list **l)
{
        int i;
        long n; 

        i = 0;
        if(!c)
                return ;
        while(c[i])
        {
                n = ft_atoi(c[i]);
                if (n > INT_MAX || n < INT_MIN)
                {
                        write(2,"Error\n",6);
                        return;
                }
                add_node(l,n);
                i++;
        }

}
void ft_free(char **c)
{
        int i ; 

        i = 0 ;
        while(c[i])
        {
                free(c[i++]);
        }
        free(c);
        
}
int main(int ac , char  **av)
{
    char **r;
    t_list *ls;

    ls = NULL;
    if(ac <= 1)
        return (0);
    if(!is_flag(av[1]))
    {
        write(2,"Error\n",6);
        return (0);
    }
    if(ac == 3)
    {
        r = ft_split(av[2],' ');
        ft_make_ls(r,&ls);
        ft_free(r);
    }
}
