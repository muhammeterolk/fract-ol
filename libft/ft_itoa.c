/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 13:38:17 by mkanat            #+#    #+#             */
/*   Updated: 2025/06/27 16:28:12 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

static	int	ft_digit_num(int n)
{
	int		digit;
	long	num;

	num = (long)n;
	digit = 0;
	if (num < 0)
	{
		digit = 1 ;
		num = -num;
	}
	if (num == 0)
		return (1);
	while (num > 0)
	{
		num /= 10;
		digit++;
	}
	return (digit);
}

char	*ft_itoa(int n)
{
	char	*str;
	int		end;
	long	number;

	end = ft_digit_num(n);
	number = (long)n;
	str = (char *)malloc(sizeof(char) * (end + 1));
	if (!str)
		return (NULL);
	if (number < 0)
	{
		str[0] = '-';
		number = -number;
	}
	str[end] = '\0';
	end--;
	while (end >= 0)
	{
		if (str[end] == '-')
			break ;
		str[end] = (number % 10) + '0';
		number = number / 10;
		end--;
	}
	return (str);
}
