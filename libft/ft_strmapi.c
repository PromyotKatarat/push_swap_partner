/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/08 16:37:27 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/15 17:49:45 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// Applies the function f to each character of the
/// string s, passing its index as the first argument
/// and the character itself as the second. A new
/// string is created (using malloc(3)) to store the
/// results from the successive applications of f.
char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	int		i;
	char	*rtn;

	rtn = malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (!rtn)
		return (NULL);
	i = -1;
	while (s[++i])
		rtn[i] = f(i, s[i]);
	rtn[i] = '\0';
	return (rtn);
}
