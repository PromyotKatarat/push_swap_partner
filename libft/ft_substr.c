/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 15:15:11 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/16 13:59:08 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_min(size_t a, size_t b)
{
	if (a > b)
		return (b);
	else
		return (a);
}

/// Allocates memory (using malloc(3)) and returns a
/// substring from the string ’s’.
/// The substring starts at index ’start’ and has a
/// maximum length of ’len’
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	int		i;

	if (!s || !ft_strlen(s) || !len || (start > ft_strlen(s) - 1))
		return (ft_strdup(""));
	sub = malloc(sizeof(char) * ft_min((ft_strlen(s) - start), len) + 1);
	if (!sub)
		return (NULL);
	i = -1;
	while ((size_t)++i < ft_min(ft_strlen(s) - start, len))
		sub[i] = s[start + i];
	sub[i] = '\0';
	return (sub);
}
