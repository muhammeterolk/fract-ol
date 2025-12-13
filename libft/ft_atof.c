/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 00:00:00 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/06 17:00:35 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_skip_wspace(const char *str)
{
	size_t	i;

	i = 0;
	while ((str[i] >= '\t' && str[i] <= '\r') || str[i] == ' ')
		i++;
	return (i);
}

size_t	ft_get_sign(const char *str, size_t i, int *sign)
{
	*sign = 1;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			*sign = -1;
		i++;
	}
	return (i);
}

size_t	ft_parse_integer(const char *str, size_t i, double *result)
{
	*result = 0.0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		*result = *result * 10.0 + (str[i] - '0');
		i++;
	}
	return (i);
}

size_t	ft_parse_fraction(const char *str, size_t i, double *fraction)
{
	double	divisor;

	*fraction = 0.0;
	divisor = 1.0;
	if (str[i] == '.')
	{
		i++;
		while (str[i] >= '0' && str[i] <= '9')
		{
			*fraction = *fraction * 10.0 + (str[i] - '0');
			divisor *= 10.0;
			i++;
		}
		*fraction = *fraction / divisor;
	}
	return (i);
}

double	ft_atof(const char *str)
{
	double	result;
	double	fraction;
	int		sign;
	size_t	i;

	i = ft_skip_wspace(str);
	i = ft_get_sign(str, i, &sign);
	i = ft_parse_integer(str, i, &result);
	i = ft_parse_fraction(str, i, &fraction);
	return (sign * (result + fraction));
}
