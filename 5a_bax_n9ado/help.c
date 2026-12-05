#include "push_swap.h"

static size_t   ft_min(size_t a, size_t b)
{
        if (a < b)
                return (a);
        return (b);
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

char    *ft_substr(char const *s, unsigned int start, size_t len)
{
        char    *out;
        size_t  s_len;
        size_t  i;

        i = 0;
        if (s == NULL)
                return (NULL);
        if (start >= ft_strlen(s))
                s_len = 0;
        else
                s_len = ft_min(len, ft_strlen(s) - start);
        out = malloc(s_len + 1);
        if (!out)
                return (NULL);
        while (i < s_len && s[start + i])
        {
                out[i] = s[start + i];
                i++;
        }
        out[i] = '\0';
        return (out);
}
