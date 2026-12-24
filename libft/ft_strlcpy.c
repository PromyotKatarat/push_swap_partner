/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 02:18:15 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 08:27:22 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// NUL-terminate if there is room
///
/// src must be NUL-terminated
///
/// Returns the total length tried to be created, a.k.a, src_len

size_t	ft_strlcpy(char *dest, const char *src, size_t dstsize)
{
	int	i;

	if (src[0] == '\0')
	{
		dest[0] = '\0';
		return (0);
	}
	if (dstsize == 0 || ft_strlen(src) == 0)
		return (ft_strlen(src));
	i = -1;
	while ((size_t)++i < dstsize - 1 && src[i])
		dest[i] = src[i];
	dest[i] = '\0';
	return (ft_strlen(src));
}
