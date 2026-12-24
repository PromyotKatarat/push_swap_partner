/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 01:48:39 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_sqrt(int n)
{
	int	r;

	r = 1;
	while (r <= n / r)
		r++;
	return (r);
}

static int	max_position(t_stack *stack)
{
	int		max_value;
	int		max_pos;
	t_stack	*curr;
	int		curr_pos;

	curr = stack;
	curr_pos = 0;
	max_value = curr->value;
	max_pos = 0;
	while (curr)
	{
		if (curr->value > max_value)
		{
			max_value = curr->value;
			max_pos = curr_pos;
		}
		curr_pos++;
		curr = curr->next;
	}
	return (max_pos);
}

//	rank == (*stack-a)->value.
//	if rank <= threshold + (bsize), push to b.
//	if rank <= bsize, rotate b. (to put at the bottom).
//	if rank > threshold + (bsize), skip.
//	(bsize) acts as an increasing threshold.
static void	push_b(t_state *state, int threshold)
{
	int	total;

	total = state->asize;
	while (state->bsize < total)
	{
		if (state->a->value <= state->bsize + threshold)
		{
			pb(state);
			if (state->b->value <= state->bsize && state->bsize > 1)
				rb(state);
		}
		else
			ra(state);
	}
}

//	chunk-based butterfly sort. (inspired by my teammate).
//	1.5 is the sweetspot.
void	sort_medium(t_state *state)
{
	int	threshold;

	if (state->asize <= 5)
		return (sort_small(state));
	threshold = ft_sqrt(state->asize) * 3 / 2;
	push_b(state, threshold);
	while (state->bsize > 0)
	{
		bring_pos_top(state, 0, state->bsize, max_position(state->b));
		pa(state);
	}
}
