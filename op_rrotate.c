/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 05:40:33 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 05:41:23 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_state *state)
{
	stack_reverse(&state->a);
	record(state, RRA, "rra");
}

void	rrb(t_state *state)
{
	stack_reverse(&state->b);
	record(state, RRB, "rrb");
}

void	rrr(t_state *state)
{
	stack_reverse(&state->a);
	stack_reverse(&state->b);
	record(state, RRR, "rrr");
}
