/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 03:34:45 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 06:39:17 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "push_swap.h"

//	the number will not be compared with itself.
int	has_duplicate(t_stack *stack)
{
	t_stack	*i;
	t_stack	*j;

	i = stack;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (i->value == j->value)
				return (1);
			j = j->next;
		}
		i = i->next;
	}
	return (0);
}

//	rotate element at [pos] to the top.
//	if [is_a], operate on a, else b.
void	bring_pos_top(t_state *state, int is_a, int size, int pos)
{
	int	i;

	i = -1;
	if (pos <= size / 2)
	{
		while (++i < pos)
		{
			if (is_a)
				ra(state);
			else
				rb(state);
		}
	}
	else
	{
		while (++i < size - pos)
		{
			if (is_a)
				rra(state);
			else
				rrb(state);
		}
	}
}

void	record(t_state *state, t_op op, char *text)
{
	state->counts[op]++;
	state->total_ops++;
	ft_putendl_fd(text, 1);
}
