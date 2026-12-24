/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 14:14:52 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/10 15:05:56 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// Add a new node at the end of the list.
/// Allocates a new list if 'lst' is NULL.
void	ft_lstadd_back(t_list **lst, t_list *node)
{
	t_list	*curr;

	if (!lst || !node)
		return ;
	if (!(*lst))
	{
		*lst = node;
		return ;
	}
	curr = *lst;
	while (curr->next)
		curr = curr->next;
	curr->next = node;
}
