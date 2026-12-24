/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 15:54:06 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/10 15:57:10 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// Iterates through the list 'lst' and applies the function 'f'
/// to the content of each node.
void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	t_list	*curr;
	t_list	*next;

	if (!lst)
		return ;
	curr = lst;
	while (curr)
	{
		next = curr->next;
		f(curr->content);
		curr = next;
	}
}
