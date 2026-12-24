/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 17:18:17 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:22:29 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "push_swap.h"

static int	error(t_state *state)
{
	free_stack(&state->a);
	free_stack(&state->b);
	ft_putendl_fd("Error", 2);
	return (1);
}

static void	init_state(t_state *state)
{
	int	i;

	state->a = NULL;
	state->b = NULL;
	state->asize = 0;
	state->bsize = 0;
	state->total_ops = 0;
	state->strategy = ADAPTIVE;
	state->bench = 0;
	i = -1;
	while (++i < OP_TYPE)
		state->counts[i] = 0;
}

//	cannot overwrite state->strategy.
//	if it is adaptive, we have to display what kind of adaptive.
static int	solve(t_state *state)
{
	t_disorder	disorder;
	t_strategy	selected;

	disorder.mistakes = 0;
	disorder.total_pairs = 0;
	extract_disorder_meta(&disorder, state->a);
	selected = select_strategy(state->strategy, &disorder);
	if (!stack_is_sorted(state->a))
	{
		if (stack_normalize(&state->a, state->asize) == -1)
			return (error(state));
		sort_stack(state, selected);
	}
	if (state->bench)
	{
		print_disorder(&disorder);
		print_strategy(state, selected);
		print_counts(state);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_state	state;
	int		ret;

	if (argc < 2)
		return (0);
	init_state(&state);
	ret = parse_args(argc, argv, &state);
	if (ret == -1)
		return (error(&state));
	if (ret == 0)
		return (0);
	ret = solve(&state);
	free_stack(&state.a);
	free_stack(&state.b);
	return (ret);
}
