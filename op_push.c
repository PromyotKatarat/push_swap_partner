/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 05:41:55 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 06:39:42 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_state *state)
{
	stack_push(&state->a, &state->b);
	state->asize++;
	state->bsize--;
	record(state, PA, "pa");
}

void	pb(t_state *state)
{
	stack_push(&state->b, &state->a);
	state->bsize++;
	state->asize--;
	record(state, PB, "pb");
}
