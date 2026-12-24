/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 14:23:15 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/15 17:47:46 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>

/// Returns the length needed for alloc from number
static long	prep_len(int n)
{
	long	len;

	len = 0;
	if (n < 0)
	{
		len++;
		n = -n;
	}
	while (n > 9)
	{
		if (n / 10 > 0)
		{
			n = n / 10;
			len++;
		}
	}
	len++;
	return (len);
}

static char	*handle_edge(int n)
{
	if (n == INT_MAX)
		return (ft_strdup("2147483647"));
	if (n == INT_MIN)
		return (ft_strdup("-2147483648"));
	else
		return (ft_strdup("0"));
}

/// Allocates memory (using malloc(3)) and returns
/// a string representing the integer received as an
/// argument. Negative numbers must be handled
char	*ft_itoa(int n)
{
	long	n_len;
	long	n_end;
	char	*rtn;

	if (n == 0 || n == INT_MAX || n == INT_MIN)
		return (handle_edge(n));
	n_len = prep_len(n);
	n_end = n_len;
	rtn = malloc(sizeof(char) * (n_len + 1));
	if (!rtn)
		return (NULL);
	if (n < 0)
	{
		rtn[0] = '-';
		n = -n;
	}
	while (n > 9)
	{
		rtn[(n_len--) - 1] = (n % 10) + '0';
		n = n / 10;
	}
	rtn[n_len - 1] = n + '0';
	rtn[n_end] = '\0';
	return (rtn);
}
