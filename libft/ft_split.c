/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 12:44:53 by kzin-min          #+#    #+#             */
/*   Updated: 2026/09/16 13:58:00 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char const *s, char c)
{
	size_t	count;
	int		in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && in_word == 0)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

static char	*extract_word(char const *s, char c, size_t *i)
{
	size_t	start;
	size_t	len;

	while (s[*i] == c)
		(*i)++;
	start = *i;
	len = 0;
	while (s[*i] != c && s[*i] != '\0')
	{
		len++;
		(*i)++;
	}
	return (ft_substr(s, start, len));
}

static void	free_all(char **arr, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

char	**ft_split(char const *s, char c)
{
	char	**result;
	size_t	nwords;
	size_t	i;
	size_t	j;

	nwords = count_words(s, c);
	result = malloc(sizeof(char *) * (nwords + 1));
	if (result == NULL)
		return (NULL);
	i = 0;
	j = 0;
	while (j < nwords)
	{
		result[j] = extract_word(s, c, &i);
		if (result[j] == NULL)
		{
			free_all(result, j);
			return (NULL);
		}
		j++;
	}
	result[j] = NULL;
	return (result);
}
