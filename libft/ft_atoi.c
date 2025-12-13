/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 10:37:54 by mkanat            #+#    #+#             */
/*   Updated: 2025/06/27 15:07:49 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>

static size_t	ft_skip_wspace(const char *nptr)
{
	size_t	i;

	i = 0;
	while ((nptr[i] >= '\t' && nptr[i] <= '\r') || nptr[i] == ' ')
		i++;
	return (i);
}

int	ft_atoi(const char *nptr)
{
	size_t	i;
	int		sign;
	long	rst;

	i = ft_skip_wspace(nptr);
	sign = 1;
	rst = 0;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	if (nptr[i] == '+' || nptr[i] == '-')
		return (0);
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		rst = (rst * 10) + (nptr[i] - '0');
		if (rst > 2147483647 && sign == 1)
			return (-1);
		if (rst > 2147483648 && sign == -1)
			return (0);
		i++;
	}
	return ((int)(rst * sign));
}
