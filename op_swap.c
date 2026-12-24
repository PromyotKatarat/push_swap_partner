/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_swap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 05:30:22 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 06:45:26 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_state *state)
{
	stack_swap(&state->a);
	record(state, SA, "sa");
}

void	sb(t_state *state)
{
	stack_swap(&state->b);
	record(state, SB, "sb");
}

void	ss(t_state *state)
{
	stack_swap(&state->a);
	stack_swap(&state->b);
	record(state, SS, "ss");
}
