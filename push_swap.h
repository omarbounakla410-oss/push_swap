/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obounakl <obounakl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 10:26:13 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/12 16:44:16 by obounakl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_node
{
	int				value;
	int				rank;
	struct s_node	*next;
}					t_node;

typedef struct s_input
{
	char			*s;
	struct s_input	*next;
}					t_input;

typedef enum s_mode
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}					t_mode;

typedef struct s_flags
{
	t_mode			mode;
	int				bench;
}					t_flags;

typedef struct s_opps
{
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	int				count;
	t_mode			mode;
	double			disorder;
}					t_opps;

t_node				*node_new(int value);
int					stack_push(t_node **dst, t_node **src);
int					stack_swap(t_node **stack);
int					stack_rotate(t_node **stack);
int					stack_reverse_rotate(t_node **stack);
int					ft_putstr_fd(char *s, int fd);
int					sa(t_node **a, t_opps *opps);
int					sb(t_node **b, t_opps *opps);
int					ss(t_node **a, t_node **b, t_opps *opps);
int					pa(t_node **a, t_node **b, t_opps *opps);
int					pb(t_node **a, t_node **b, t_opps *opps);
int					ra(t_node **a, t_opps *opps);
int					rb(t_node **b, t_opps *opps);
int					rr(t_node **a, t_node **b, t_opps *opps);
int					rrb(t_node **b, t_opps *opps);
int					rra(t_node **a, t_opps *opps);
int					rrr(t_node **a, t_node **b, t_opps *opps);
int					*make_the_int_tab(int *tab, char **v, int ret);
char				**ft_split(char const *s, char c);
int					new_atoi(char *c, int *check);
void				init_bench(t_opps *opps, t_flags *flags);
size_t				ft_strlen(const char *s);
int					count(char **v, int ret);
int					ft_flags(char *c1, char *c2, t_flags *f, int ac);
int					ft_args(t_node **a, char **v, int ret);
char				*ft_substr(char const *s, unsigned int start, size_t len);
size_t				ft_strlen(const char *s);
int					is_strnum(char *c);
size_t				ft_min(size_t a, size_t b);
int					ft_error(void);
int					adaptive_sort(t_node **a, t_node **b, double disorder,
						t_opps *opps);
int					list_size(t_node *list);
int					ft_sqrt(int n);
int					medium_sort(t_node **a, t_node **b, t_opps *opps);
int					is_sorted(t_node *list);
int					simple_sort(t_node **a, t_node **b, t_opps *op);
int					check_duplicates(t_node *list);
double				compute_disorder(t_node *list);
void				assign_ranks(t_node *stack);
int					list_size(t_node *list);
int					complex_sort(t_node **a, t_node **b, t_opps *opps);
void				print_strategy(t_opps opps, t_flags f);
void				ft_putnbr_fd(int n, int fd);
void				print_opps(t_opps opps);
void				print_opps2(t_opps opps);
int					ft_putstr_fd(char *s, int fd);
void				print_bench(t_opps opps, t_flags f);
void				free_list(t_node **head);
#endif
