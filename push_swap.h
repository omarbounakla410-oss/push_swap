
#ifndef PUSH_SWAP
#define PUSH_SWAP

#include<stdlib.h>
#include<limits.h>
#include "libft/libft.h"

typedef struct ss_list
{
    int value ; 
    struct s_list *next;
}              t_list;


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

typedef enum s_opps
{
    OP_SA,
    OP_SB,
    OP_SS,
    OP_PA,
    OP_PB,
    OP_RA,
    OP_RB,
    OP_RR,
    OP_RRA,
    OP_RRB,
    OP_RRR,
    OP_COUNT
}  t_opps;

#endif


