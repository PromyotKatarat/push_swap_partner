/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 17:23:51 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 06:53:14 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	free_tokens(char **tokens)
{
	int	i;

	i = 0;
	while (tokens[i])
		free(tokens[i++]);
	free(tokens);
}

//		`parse_int()` has 2 error returns, so we check with `!`.
static int	add_nums(t_stack **a, char **tokens)
{
	int		i;
	int		num;
	t_stack	*node;

	if (!*tokens)
		return (-1);
	i = -1;
	while (tokens[++i])
	{
		if (parse_int(&num, tokens[i]) != 1)
			return (-1);
		node = stack_new_node(num);
		if (!node)
			return (-1);
		stack_add_back(a, node);
	}
	return (0);
}

//	build tokens arr the string from argv.
//	parse them into int.
//	add them into stack a.
static int	prep_tokens(t_state *state, char *arg_str)
{
	char	**tokens;
	int		ret;

	tokens = ft_split(arg_str, ' ');
	if (!tokens)
		return (-1);
	ret = add_nums(&state->a, tokens);
	free_tokens(tokens);
	return (ret);
}

//	1. does the flags start with `--`.
//	0 for not a flag, 1 for skip (but not handled), -1 for error.
static int	parse_flags(t_state *state, char *flag)
{
	if (ft_strncmp(flag, "--", 2) != 0)
		return (0);
	if (ft_strncmp(flag, "--simple", 9) == 0)
		state->strategy = SIMPLE;
	else if (ft_strncmp(flag, "--medium", 9) == 0)
		state->strategy = MEDIUM;
	else if (ft_strncmp(flag, "--complex", 9) == 0)
		state->strategy = COMPLEX;
	else if (ft_strncmp(flag, "--adaptive", 11) == 0)
		state->strategy = ADAPTIVE;
	else if (ft_strncmp(flag, "--bench", 8) == 0)
		state->bench = 1;
	else
		return (-1);
	return (1);
}

// 	parse flags, numbers.
//	there can be multiple flags.
//	if there are no more flags, parse numbers. (parse_flags() == 0).
//	flags == 1, is not handled, means skip.
//	0 for no numbers, 1 has numbers, -1 error.
int	parse_args(int argc, char **argv, t_state *state)
{
	int	i;
	int	flags;

	i = 0;
	while (++i < argc)
	{
		flags = parse_flags(state, argv[i]);
		if (flags == -1)
			return (-1);
		if (flags == 0 && prep_tokens(state, argv[i]) == -1)
			return (-1);
	}
	if (has_duplicate(state->a))
		return (-1);
	state->asize = stack_size(state->a);
	return (state->a != NULL);
}
