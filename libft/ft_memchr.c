/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 15:44:39 by mkanat            #+#    #+#             */
/*   Updated: 2025/06/27 15:15:07 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*iter;
	size_t				i;

	iter = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		if (iter[i] == (unsigned char)c)
			return ((void *)(iter + i));
		i++;
	}
	return (NULL);
}
