/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/10 10:50:32 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/12 09:01:48 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/// Allocates memory (using malloc( )) and returns a new node.
/// The 'content' member variable is initialized with the given
/// parameter 'content'. The variable 'next' is initialized to NULL.
t_list	*ft_lstnew(void *content)
{
	t_list	*rtn;

	rtn = malloc(sizeof(t_list));
	if (!rtn)
		return (NULL);
	if (content)
		rtn->content = content;
	else
		rtn->content = NULL;
	rtn->next = NULL;
	return (rtn);
}
