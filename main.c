#include "push_swap"


int ft_strcmp(const char *s1, const char *s2)
{
    size_t i;

    i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i])
        i++;
    return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int check_bench(char *c1)
{
	return (ft_strcmp("--bench",c1));
}

int check_flag(char *v)
{
        int i;
        const char *s[] = { "--adaptive" , "--simple", "--medium" , "--complex" ,  NULL };

        i = 0;
        while(s[i])
        {
                if(!ft_strcmp(s[i],v))
                        return (i);
                i++;
        }
        return (-1);
}



int ft_flags(char *c1 , char *c2 , t_flags *f)
{
	int count;

	count = 0;
	if(!ft_strcmp(c1,c2) ||  (check_flag(c1) != -1 && check_flag(c2) != -1) )
		return (-1);
	if(check_flag(c1) == 0 || check_flag(c2) == 0 )
	{
		f->mode = ADAPTIVE;
		count++;
	}
	else if(check_flag(c1) == 1 || check_flag(c2) == 1 )
	{
		f->mode = SIMPLE;
		count++;
	}
	else if(check_flag(c1) == 2 || check_flag(c2) == 2 )
        {
	 	f->mode = MEDIUM;
		count++;
	}
	else if(check_flag(c1) == 3 || check_flag(c2) == 3 )
        {
	 	f->mode = COMPLEX;
		count++;
	}
	if(check_bench(c1) == 0 || check_bench(c2) == 0 )
        {
	 	f->bench = 1;
		count++;
	}
	return(count);
}

void	ft_bzero(void *s, size_t n)
{
	char	*p;
	size_t	i;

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

int main(int ac , char **av)
{
        t_node *a;
        t_node *b;
        t_flags flags;    
	t_opps opps;
	int ret;
        if (ac < 2)
                return
        ret = ft_flags(av[0],av[1], &flags)
	if(ret == -1)
		return(ft_error(&a,&b));
	
	if (flags.bench == 1)
                init_bench(&opps);
		









