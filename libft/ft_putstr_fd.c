/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 15:19:44 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 09:03:04 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

/// Outputs the string 's' to the specified file descriptor
void	ft_putstr_fd(char *s, int fd)
{
	write(fd, s, ft_strlen(s));
}
