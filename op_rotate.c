/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 05:37:39 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 05:41:26 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_state *state)
{
	stack_rotate(&state->a);
	record(state, RA, "ra");
}

void	rb(t_state *state)
{
	stack_rotate(&state->b);
	record(state, RB, "rb");
}

void	rr(t_state *state)
{
	stack_rotate(&state->a);
	stack_rotate(&state->b);
	record(state, RR, "rr");
}
