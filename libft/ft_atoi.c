/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 11:43:30 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 08:59:51 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v'
		|| c == '\f');
}

/// The 'real' atoi only allows only 'one' sign before the num
int	ft_atoi(const char *str)
{
	int	i;
	int	nbr;
	int	isneg;

	i = 0;
	while (str[i] != '\0' && ft_isspace(str[i]))
		i++;
	isneg = 0;
	if (str[i] != '\0' && str[i] == '-')
	{
		isneg = 1;
		i++;
	}
	else if (str[i] != '\0' && str[i] == '+')
		i++;
	nbr = 0;
	while (str[i] != '\0' && ft_isdigit(str[i]))
		nbr = (nbr * 10) + (str[i++] - '0');
	if (isneg)
		nbr = -nbr;
	return (nbr);
}
