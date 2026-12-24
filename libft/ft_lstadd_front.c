/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 12:39:54 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 09:00:17 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// Adds the node 'new' at the beginning of the list
void	ft_lstadd_front(t_list **lst, t_list *node)
{
	node->next = *lst;
	*lst = node;
}
