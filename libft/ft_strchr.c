/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 16:48:52 by mkanat            #+#    #+#             */
/*   Updated: 2025/06/28 11:37:39 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

char	*ft_strchr(const char *s, int ch)
{
	size_t	i;

	i = 0;
	while (s[i] && (unsigned char)ch != s[i])
	{
		i++;
	}
	if ((unsigned char)ch == s[i])
	{
		return ((char *)(s + i));
	}
	return (NULL);
}
