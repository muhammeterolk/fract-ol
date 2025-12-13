/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 10:22:09 by mkanat            #+#    #+#             */
/*   Updated: 2025/06/28 10:54:04 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static size_t	ft_countwords(const char *s, char c)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i] != c && s[i])
		{
			count++;
			while (s[i] != c && s[i])
				i++;
		}
	}
	return (count);
}

static size_t	ft_wordlen(const char *s, char c)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != c)
		len++;
	return (len);
}

static void	ft_all_free(char **arr, size_t i)
{
	while (i > 0)
	{
		i--;
		free(arr[i]);
	}
	free (arr);
}

static	int	ft_assign_words(char **arr, const char *s, char c, size_t words)
{
	size_t	i;
	size_t	k;
	size_t	len;

	i = 0;
	k = 0;
	while (k < words)
	{
		while (s[i] && s[i] == c)
			i++;
		len = ft_wordlen (&s[i], c);
		arr[k] = ft_substr(s, i, len);
		if (!arr[k])
		{
			ft_all_free(arr, k);
			return (0);
		}
		i += len;
		k++;
	}
	return (1);
}

char	**ft_split(char const	*s, char c)
{
	char	**total;
	size_t	words;

	if (!s)
		return (NULL);
	words = ft_countwords(s, c);
	total = (char **)malloc(sizeof(char *) * (words + 1));
	if (!total)
		return (NULL);
	if (!(ft_assign_words(total, s, c, words)))
		return (NULL);
	total[words] = NULL;
	return (total);
}
