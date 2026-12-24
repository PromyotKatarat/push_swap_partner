/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 16:45:16 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/11 14:06:09 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t				i;
	const unsigned char	*s1_char;
	const unsigned char	*s2_char;

	if (n == 0)
		return (0);
	i = 0;
	s1_char = (const unsigned char *)s1;
	s2_char = (const unsigned char *)s2;
	while (i < n && s1_char[i] == s2_char[i])
	{
		if ((i + 1) == n)
			return (0);
		i++;
	}
	return (s1_char[i] - s2_char[i]);
}
