/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 00:44:34 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	find_min_pos(t_stack *stack)
{
	int		min_val;
	int		min_pos;
	int		pos;
	t_stack	*curr;

	curr = stack;
	min_val = curr->value;
	min_pos = 0;
	pos = 0;
	while (curr)
	{
		if (curr->value < min_val)
		{
			min_val = curr->value;
			min_pos = pos;
		}
		pos++;
		curr = curr->next;
	}
	return (min_pos);
}

void	sort_two(t_state *state)
{
	if (state->a->value > state->a->next->value)
		sa(state);
}

//	[a, b, c].
//	if a > b, swap. [b, a, c].
//	if a > c, reverse. [c, b, a].
//	if c > b, swap. [b, c, a].
void	sort_three(t_state *state)
{
	if (state->a->value > state->a->next->value)
		sa(state);
	if (state->a->next->value > state->a->next->next->value)
	{
		rra(state);
		if (state->a->value > state->a->next->value)
			sa(state);
	}
}

void	sort_small(t_state *state)
{
	if (state->asize == 2)
	{
		sort_two(state);
		return ;
	}
	if (state->asize == 3)
	{
		sort_three(state);
		return ;
	}
	while (state->asize > 3)
	{
		bring_pos_top(state, 1, state->asize, find_min_pos(state->a));
		pb(state);
	}
	sort_three(state);
	while (state->b)
		pa(state);
}

void	sort_stack(t_state *state, t_strategy selected)
{
	if (state->asize < 2 || stack_is_sorted(state->a))
		return ;
	if (state->asize <= 5)
		return (sort_small(state));
	else if (selected == SIMPLE)
		sort_simple(state);
	else if (selected == MEDIUM)
		sort_medium(state);
	else
		sort_complex(state);
}
