/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 13:31:06 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/03 16:57:41 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t len)
{
	int				i;
	unsigned char	*s_char;

	i = -1;
	s_char = (unsigned char *)s;
	while ((size_t)++i < len)
		s_char[i] = c;
	return (s = s_char);
}
