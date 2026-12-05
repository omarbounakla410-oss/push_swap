/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlrhali <mlrhali@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:53:40 by mlrhali           #+#    #+#             */
/*   Updated: 2026/12/05 13:34:16 by mlrhali          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>

typedef struct s_node
{
	int				value;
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
int sa(t_node **a, t_opps *opps);
int sb(t_node **b, t_opps *opps);
int ss(t_node **a, t_node **b, t_opps *opps);
int pa(t_node **a, t_node **b, t_opps *opps);
int pb(t_node **a, t_node **b, t_opps *opps);

#endif
