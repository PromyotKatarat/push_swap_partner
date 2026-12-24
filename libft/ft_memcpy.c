/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 14:23:59 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 08:31:42 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// If dst and src overlap, undefined.
///
/// Returns the original value of dst

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t		i;
	char		*dst_char;
	const char	*src_char;

	if (dst == src || n == 0)
		return (dst);
	if (!dst || !src)
		return (0);
	i = 0;
	dst_char = (char *)dst;
	src_char = (const char *)src;
	while (i < n)
	{
		dst_char[i] = src_char[i];
		i++;
	}
	return (dst);
}
