/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 12:24:38 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/22 20:18:13 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*handle_edge(const char *s, int c)
{
	if (!c)
		return ((char *)s);
	else
		return (0);
}

char	*ft_strrchr(const char *s, int c)
{
	int				len;
	char			*tmp;
	unsigned char	uc;

	uc = (unsigned char)c;
	len = ft_strlen(s);
	if (len == 0)
		handle_edge(s, uc);
	tmp = 0;
	while (len >= 0)
	{
		if ((unsigned char)s[len] == uc)
		{
			tmp = (char *)(s + len);
			return (tmp);
		}
		else
			len--;
	}
	if (len - 1 == -1)
		return (NULL);
	return (tmp);
}
