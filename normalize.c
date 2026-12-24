/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normalize.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 00:05:22 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:12:49 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	collect_values(t_stack *stack, int *values, int size)
{
	int		i;
	t_stack	*curr;

	curr = stack;
	i = -1;
	while (++i < size)
	{
		values[i] = curr->value;
		curr = curr->next;
	}
}

static void	fill_ranks(t_stack **stack, int *values, int size)
{
	int		i;
	int		j;
	int		rank;
	t_stack	*curr;

	i = -1;
	curr = *stack;
	while (++i < size)
	{
		j = -1;
		rank = 0;
		while (++j < size)
		{
			if (values[i] > values[j])
				rank++;
		}
		curr->value = rank;
		curr = curr->next;
	}
}

//	replaces values with ranks.
int	stack_normalize(t_stack **stack, int size)
{
	int	*values;

	values = malloc(sizeof(int) * size);
	if (!values)
		return (-1);
	collect_values(*stack, values, size);
	fill_ranks(stack, values, size);
	free(values);
	return (0);
}
