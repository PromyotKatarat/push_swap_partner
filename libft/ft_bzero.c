/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/26 14:18:20 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 08:59:54 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*buff;

	if (n == 0)
		return ;
	buff = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		buff[i] = 0;
		i++;
	}
	s = buff;
}
