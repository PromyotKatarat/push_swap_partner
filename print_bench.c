/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 05:50:55 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "push_swap.h"

void	print_disorder(t_disorder *disorder)
{
	long long	basis_point;

	basis_point = 0;
	if (disorder->total_pairs > 0)
		basis_point = (disorder->mistakes * 10000LL + (disorder->total_pairs
					/ 2)) / disorder->total_pairs;
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd((int)basis_point / 100, 2);
	ft_putchar_fd('.', 2);
	if ((int)basis_point % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd((int)basis_point % 100, 2);
	ft_putendl_fd("%", 2);
}

void	print_strategy(t_state *state, t_strategy selected)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (state->strategy == ADAPTIVE)
	{
		if (selected == SIMPLE)
			ft_putendl_fd("Adaptive / O(n^2)", 2);
		else if (selected == MEDIUM)
			ft_putendl_fd("Adaptive / O(n sqrt(n))", 2);
		else
			ft_putendl_fd("Adaptive / O(n log n)", 2);
	}
	else
	{
		if (selected == SIMPLE)
			ft_putendl_fd("Simple / O(n^2)", 2);
		else if (selected == MEDIUM)
			ft_putendl_fd("Medium / O(n sqrt(n))", 2);
		else
			ft_putendl_fd("Complex / O(n log n)", 2);
	}
}

static void	print_one_op(t_state *state, t_op op, char *text)
{
	ft_putstr_fd(text, 2);
	ft_putnbr_fd((int)state->counts[op], 2);
	if (op == PB || op == RRR)
		ft_putchar_fd('\n', 2);
}

void	print_counts(t_state *state)
{
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd((int)state->total_ops, 2);
	ft_putchar_fd('\n', 2);
	ft_putstr_fd("[bench]", 2);
	print_one_op(state, SA, " sa: ");
	print_one_op(state, SB, " sb: ");
	print_one_op(state, SS, " ss: ");
	print_one_op(state, PA, " pa: ");
	print_one_op(state, PB, " pb: ");
	ft_putstr_fd("[bench]", 2);
	print_one_op(state, RA, " ra: ");
	print_one_op(state, RB, " rb: ");
	print_one_op(state, RR, " rr: ");
	print_one_op(state, RRA, " rra: ");
	print_one_op(state, RRB, " rrb: ");
	print_one_op(state, RRR, " rrr: ");
}
