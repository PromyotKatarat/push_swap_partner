/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 02:35:41 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 00:04:58 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stack(t_stack **stack)
{
	t_stack	*next;

	if (!stack)
		return ;
	while (*stack)
	{
		next = (*stack)->next;
		free(*stack);
		*stack = next;
	}
}

t_stack	*stack_new_node(int value)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	if (!node)
		return (NULL);
	node->value = value;
	node->next = NULL;
	return (node);
}

void	stack_add_back(t_stack **stack, t_stack *node)
{
	t_stack	*curr;

	if (!stack || !node)
		return ;
	if (!(*stack))
	{
		*stack = node;
		return ;
	}
	curr = *stack;
	while (curr->next)
		curr = curr->next;
	curr->next = node;
}

int	stack_size(t_stack *stack)
{
	int		i;
	t_stack	*curr;

	i = 0;
	curr = stack;
	while (curr && ++i)
		curr = curr->next;
	return (i);
}

//	1 for yes, 0 for no.
int	stack_is_sorted(t_stack *stack)
{
	t_stack	*curr;

	curr = stack;
	while (curr && curr->next)
	{
		if (curr->value > curr->next->value)
			return (0);
		curr = curr->next;
	}
	return (1);
}
