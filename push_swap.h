
#ifndef PUSH_SWAP
#define PUSH_SWAP

#include<stdlib.h>
#include<limits.h>

typedef struct s_node
{
    int value ; 
    struct s_node *next;
}              t_node;


typedef struct s_input
{
    char *s;
    struct s_input *next;
} t_input;


typedef enum s_mode
{
    ADAPTIVE,
    SIMPLE,
    MEDIUM,
    COMPLEX
}   t_mode;

typedef struct s_flags
{
    t_mode  mode;
    int     bench;
}   t_flags;

typedef struct s_opps
{
    int SA;
    int SB;
    int SS;
    int PA;
    int PB;
    int RA;
    int RB;
    int RR;
    int RRA;
    int RRB;
    int RRR;
    int COUNT;
    t_mode mode;
    double disorder;
}  t_opps;

void	stack_swap(t_node **stack);
t_node	*node_new(int value);
void	stack_swap(t_node **stack);
void	stack_rotate(t_node **stack);
void	stack_rotate(t_node **stack);

#endif


