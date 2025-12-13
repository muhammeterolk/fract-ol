/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 15:53:50 by mkanat            #+#    #+#             */
/*   Updated: 2025/06/27 15:15:27 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*iter;

	iter = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		iter[i] = (unsigned char)c;
		i++;
	}
	return (s);
}
