#include <stdio.h>
#include "../push_swap.h"

size_t	ft_strlen(const char *s);
int new_atoi(char *c, int *check);
char    **ft_split(char const *s, char c);

void	free_split(char **r)
{
	int	i;

	i = 0;
	while (r[i])
		free(r[i++]);
	free(r);
}

int count(char **v, int ret)
{
	int i;
	int j;
	int n;
	char **r;

	n = 0;
	i = ret + 1;
	while(v[i])
	{
		r = ft_split(v[i], ' ');
		if(!r)
			return(-1);
		j = 0;
		while(r[j])
			j++;
		free_split(r);
		if(j == 0)
			return (-1);
		n = n + j;
		i++;
	}
	return (n);
}

int *make_the_int_tab(int *tab ,char **v , int ret)
{
	int i;
	int j;
	int k ;
	int	nb;
	char **r;	
	
	i = ret + 1;
	k = 0;
	if(count(v,ret) == -1)
		return(NULL);
	tab = malloc(count(v,ret)*sizeof(int));
	if(!tab)
		return (NULL);
	while(v[i])
	{
		r = ft_split(v[i], ' ');
		if(!r)
			return(NULL);
		j = 0;
		ret = 1;
		while(r[j])
		{
			nb = new_atoi(r[j],&ret);
			if(ret == 0)
			{
				free(tab);
				free_split(r);
				return(NULL);
			}else{
				tab[k++] = nb;
			}
			j++;
		}
		free_split(r);
		i++;
	}
	return (tab);
}

int main(int ac , char **av)
{
	int *tab;
	tab = make_the_int_tab(tab,av,0);
	if(!tab)
		return(0);
	
	int i ; 
	i = 0;
	while(i < count(av,0))
	{
		printf("%d\n",tab[i]);
		i++;
	}
	free(tab);
}		

