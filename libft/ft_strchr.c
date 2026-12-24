/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/03 17:46:26 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 09:03:33 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// The strchr() function locates the first occurrence of c (converted to a
/// char) in the string pointed to by s.  The terminating null character is
/// considered part of the string; therefore if c is ‘\0’, the functions locate
/// the terminating ‘\0
char	*ft_strchr(const char *s, int c)
{
	char	c_char;
	int		i;

	if (!s)
		return (NULL);
	c_char = (char)c;
	i = -1;
	while (s[++i] && s[i] != '\0')
	{
		if (s[i] == c_char)
			return ((char *)s + i);
	}
	if (s[i] == c_char)
		return ((char *)s + i);
	else
		return (NULL);
}
