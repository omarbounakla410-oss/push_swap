#include "push_swap.h"


void    ft_bzero(void *s, size_t n)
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

