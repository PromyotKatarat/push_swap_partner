/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 01:50:14 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 09:03:56 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *str, const char *sub, size_t len)
{
	size_t	sublen;
	size_t	i;
	size_t	j;

	if (sub[0] == '\0')
		return ((char *)str);
	if (str && sub && !len)
		return (NULL);
	if (!len)
		return ((char *)str);
	i = 0;
	sublen = ft_strlen(sub);
	while (i < len && str[i])
	{
		j = 0;
		while ((i + j) < len && j < sublen && str[i + j] == sub[j])
			j++;
		if (j == sublen)
			return ((char *)str + i);
		else
			i++;
	}
	return (0);
}
