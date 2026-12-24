/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 16:05:11 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/16 13:54:48 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// Iterates through the list ’lst’, applies the
/// function ’f’ to each node’s content, and creates
/// a new list resulting of the successive applications
/// of the function ’f’. The ’del’ function is used to
/// delete the content of a node if needed
///
/// 'del' condition, if creation of a new node fails, 'del'
/// the entire list
t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*head;
	t_list	*body;
	void	*content;

	if (!lst || !f || !del)
		return (NULL);
	head = NULL;
	while (lst)
	{
		content = f(lst->content);
		body = ft_lstnew(content);
		if (!body)
		{
			del(content);
			ft_lstclear(&head, del);
			return (NULL);
		}
		ft_lstadd_back(&head, body);
		lst = lst->next;
	}
	return (head);
}
