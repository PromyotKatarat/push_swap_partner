/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 02:40:19 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 05:12:27 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// NUL-terminate the resultant dst string.
///
/// dst and src must be NUL-terminated.
///
/// Returns the total length of the string tried to be created, a.k.a,
/// initial dst_strlen + src_strlen.

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t	dst_strlen;
	size_t	src_strlen;
	int		i;

	dst_strlen = ft_strlen(dst);
	src_strlen = ft_strlen(src);
	if (dstsize <= ft_strlen(dst))
		return (dstsize + src_strlen);
	i = -1;
	while ((size_t)++i < dstsize - dst_strlen - 1 && src[i])
		dst[dst_strlen + i] = src[i];
	dst[dst_strlen + i] = '\0';
	return (dst_strlen + src_strlen);
}
