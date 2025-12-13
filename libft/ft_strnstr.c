/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 10:34:41 by mkanat            #+#    #+#             */
/*   Updated: 2025/06/28 11:36:31 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	k;

	i = 0;
	if (*little == '\0')
		return ((char *)big);
	while (big[i] && i < len)
	{
		k = 0;
		while (i + k < len && big[k + i] == little[k] && little[k])
		{
			if (little[k + 1] == '\0')
				return ((char *)(big + i));
			k++;
		}
		i++;
	}
	return (NULL);
}
