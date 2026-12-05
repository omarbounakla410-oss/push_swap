#include "push_swap.h"

static void    ft_bzero(void *s, size_t n)
{
        char    *p;
        size_t  i;

        i = 0;
        p = (char *)s;
        while (i < n)
        {
                p[i] = 0;
                i++;
        }
}

int ft_error(void)
{
    write(1,"error",5);
    return(0);
}

void init_bench(t_opps *op)
{
        ft_bzero(op,sizeof(t_opps));
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		i++;
	}
	return (i);
}
size_t   ft_min(size_t a, size_t b)
{
        if (a < b)
                return (a);
        return (b);
}
