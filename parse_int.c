/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 02:10:52 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/23 02:34:14 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//	0 for not digit or overflow.
static int	append_digits(long *out, int sign, char c)
{
	if (c < '0' || '9' < c)
		return (0);
	*out = (*out * 10) + (c - '0');
	if (sign == 1 && *out > (long)INT_MAX)
		return (0);
	if (sign == -1 && *out > (long)INT_MAX + 1)
		return (0);
	return (1);
}

//		`parse_int()` assumes the string starts with the sign.
//	1 for success, 0 for overflow, -1 for error.
int	parse_int(int *out, char *str)
{
	int		i;
	int		sign;
	long	num;

	i = 0;
	sign = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!str[i])
		return (-1);
	num = 0;
	while (str[i])
	{
		if (append_digits(&num, sign, str[i++]) == 0)
			return (0);
	}
	*out = (int)sign * num;
	return (1);
}
