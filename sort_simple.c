/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 01:29:23 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_insert_pos(t_stack *a, int val)
{
	int		best_pos;
	int		best_val;
	int		pos;
	t_stack	*curr;

	best_pos = -1;
	best_val = 0;
	pos = 0;
	curr = a;
	while (curr)
	{
		if (curr->value > val && (best_pos == -1 || curr->value < best_val))
		{
			best_pos = pos;
			best_val = curr->value;
		}
		pos++;
		curr = curr->next;
	}
	if (best_pos == -1)
		return (find_min_pos(a));
	return (best_pos);
}

static int	move_cost(t_state *state, int ia, int ib)
{
	int	cost;

	cost = ia;
	if (state->asize - ia < cost)
		cost = state->asize - ia;
	if (ib <= state->bsize / 2)
		cost += ib;
	else
		cost += state->bsize - ib;
	return (cost);
}

static void	find_nearest_b(t_state *state, int *best_ia, int *best_ib)
{
	int		best_cost;
	int		ia;
	int		ib;
	t_stack	*curr;

	best_cost = INT_MAX;
	ib = 0;
	curr = state->b;
	while (curr)
	{
		ia = find_insert_pos(state->a, curr->value);
		if (move_cost(state, ia, ib) < best_cost)
		{
			best_cost = move_cost(state, ia, ib);
			*best_ia = ia;
			*best_ib = ib;
		}
		ib++;
		curr = curr->next;
	}
}

static void	push_non_lis(t_state *state, char *keep, int n)
{
	int	i;

	i = -1;
	while (++i < n)
	{
		if (keep[i])
			ra(state);
		else
			pb(state);
	}
}

//	LIS-preserving insertion sort adaptation (O(n^2)).
//	keeps the longest increasing subsequence in a, pushes the rest to b,
//	then inserts each back at its sorted position with fewest rotations.
void	sort_simple(t_state *state)
{
	char	*keep;
	int		pos[2];

	if (state->asize <= 5)
		return (sort_small(state));
	keep = make_lis_mask(state->a, state->asize);
	if (!keep)
		return (sort_complex(state));
	push_non_lis(state, keep, state->asize);
	free(keep);
	while (state->bsize > 0)
	{
		find_nearest_b(state, &pos[0], &pos[1]);
		bring_pos_top(state, 1, state->asize, pos[0]);
		bring_pos_top(state, 0, state->bsize, pos[1]);
		pa(state);
	}
	bring_pos_top(state, 1, state->asize, find_min_pos(state->a));
}
