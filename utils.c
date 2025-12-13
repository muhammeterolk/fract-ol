/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:23:19 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/13 16:40:41 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	complx_pxl_trans(t_rectangle *rec, double *re, double *im, t_pixel *m)
{
	rec->scale_x = (rec->max_x - rec->min_x) / (double)(WIDTH - 1);
	rec->scale_y = (rec->max_y - rec->min_y) / (double)(HEIGHT - 1);
	*re = rec->min_x + m->x * rec->scale_x;
	*im = rec->min_y + m->y * rec->scale_y;
}

int	check_param_format(char *param)
{
	int	i;
	int	control;

	i = 0;
	control = 0;
	if (param[i] == '+' || param[i] == '-')
		i++;
	while (param[i])
	{
		if (param[i] >= '0' && param[i] <= '9')
			i++;
		else if (param[i] == '.' && control == 0)
		{
			control++;
			i++;
		}
		else
			return (0);
	}
	if (i == 0 || (i == 1 && (param[0] == '+' || param[0] == '-')))
		return (0);
	return (1);
}

void	is_number(int ac, char **av)
{
	int	param;

	if (ac != 4)
		return ;
	param = 2;
	while (param <= 3)
	{
		if (!check_param_format(av[param]))
			print_usage_and_exit("julia");
		param++;
	}
}
