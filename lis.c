/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 10:30:00 by pkatarat          #+#    #+#             */
/*   Updated: 2026/12/24 10:30:00 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	fill_arr(t_stack *a, int *arr, int n)
{
	int	i;

	i = -1;
	while (++i < n && a)
	{
		arr[i] = a->value;
		a = a->next;
	}
}

static void	fill_lis_dp(int *arr, int *dp, int *prev, int n)
{
	int	i;
	int	j;

	i = -1;
	while (++i < n)
	{
		dp[i] = 1;
		prev[i] = -1;
		j = -1;
		while (++j < i)
		{
			if (arr[j] < arr[i] && dp[j] + 1 > dp[i])
			{
				dp[i] = dp[j] + 1;
				prev[i] = j;
			}
		}
	}
}

static void	mark_lis_path(int *dp, int *prev, char *keep, int n)
{
	int	i;
	int	end;

	end = 0;
	i = -1;
	while (++i < n)
	{
		keep[i] = 0;
		if (dp[i] > dp[end])
			end = i;
	}
	while (end != -1)
	{
		keep[end] = 1;
		end = prev[end];
	}
}

char	*make_lis_mask(t_stack *a, int n)
{
	int		*buf;
	char	*keep;

	buf = malloc(sizeof(int) * n * 3);
	if (!buf)
		return (NULL);
	keep = malloc(sizeof(char) * n);
	if (!keep)
	{
		free(buf);
		return (NULL);
	}
	fill_arr(a, buf, n);
	fill_lis_dp(buf, buf + n, buf + n * 2, n);
	mark_lis_path(buf + n, buf + n * 2, keep, n);
	free(buf);
	return (keep);
}
