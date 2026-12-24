/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 17:17:20 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft/libft.h"
# include <limits.h>

typedef struct s_stack
{
	int				value;
	struct s_stack	*next;
}					t_stack;

//	OP_TYPE will be used to init a count array.
typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_TYPE
}					t_op;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}					t_strategy;

typedef struct s_state
{
	t_stack			*a;
	t_stack			*b;
	int				asize;
	int				bsize;
	long			counts[OP_TYPE];
	long			total_ops;
	t_strategy		strategy;
	int				bench;

}					t_state;

//	there will be no dup, a number cannot be paired with itself.
//	int * int can be so large, thus long long.
typedef struct s_disorder
{
	long long		mistakes;
	long long		total_pairs;
}					t_disorder;

//	=== parsing ===
int					parse_args(int argc, char **argv, t_state *state);
int					parse_int(int *out, char *token);

// === utils.c ===
int					has_duplicate(t_stack *stack);
void				bring_pos_top(t_state *state, int is_a, int size, int pos);
void				record(t_state *state, t_op op, char *text);

//	=== stack ===
void				free_stack(t_stack **stack);
t_stack				*stack_new_node(int value);
void				stack_add_back(t_stack **stack, t_stack *node);
int					stack_is_sorted(t_stack *stack);
int					stack_size(t_stack *stack);

//	=== stack move ===
void				stack_swap(t_stack **stack);
void				stack_push(t_stack **to, t_stack **from);
void				stack_rotate(t_stack **stack);
void				stack_reverse(t_stack **stack);

//	=== swap ===
void				sa(t_state *state);
void				sb(t_state *state);
void				ss(t_state *state);

//	=== push ===
void				pa(t_state *state);
void				pb(t_state *state);

//	=== rotate ===
void				ra(t_state *state);
void				rb(t_state *state);
void				rr(t_state *state);

//	=== reverse rotate ===
void				rra(t_state *state);
void				rrb(t_state *state);
void				rrr(t_state *state);

//	=== disorder ===
void				extract_disorder_meta(t_disorder *disorder, t_stack *stack);
t_strategy			select_strategy(t_strategy strategy, t_disorder *disorder);

// 	=== normalize ===
int					stack_normalize(t_stack **stack, int size);

//	=== sort ===
void				sort_stack(t_state *state, t_strategy selected);
void				sort_two(t_state *state);
void				sort_three(t_state *state);
void				sort_small(t_state *state);
int					find_min_pos(t_stack *stack);
char				*make_lis_mask(t_stack *a, int n);
void				sort_simple(t_state *state);
void				sort_medium(t_state *state);
void				sort_complex(t_state *state);

//	=== bench ===
void				print_disorder(t_disorder *disorder);
void				print_strategy(t_state *state, t_strategy selected);
void				print_counts(t_state *state);

#endif