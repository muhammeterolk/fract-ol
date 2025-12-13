/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   julia.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:23:03 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/13 16:13:00 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minilibx-linux/mlx.h"
#include "fractol.h"
#include "libft/libft.h"

void	parse_julia(char **av, t_julia_params *jp)
{
	if (!av[2] || !av[3] || av[2][0] == '\0' || av[3][0] == '\0')
		print_usage_and_exit("julia");
	jp->re = ft_atof(av[2]);
	jp->im = ft_atof(av[3]);
}

void	set_julia(t_rectangle *rec)
{
	double	resolution;

	resolution = ((double)WIDTH / (double)HEIGHT);
	rec->gap_x = 3.0;
	rec->gap_y = (rec->gap_x / resolution);
	rec->min_x = -(rec->gap_x * 0.5);
	rec->max_x = (rec->gap_x * 0.5);
	rec->min_y = -(rec->gap_y * 0.5);
	rec->max_y = (rec->gap_y * 0.5);
}

int	j_esc_time(double z_re, double z_im, t_julia_params *jp, int max_iter)
{
	double	a;
	double	b;
	double	a_square;
	double	b_square;
	double	twoab;

	a = z_re;
	b = z_im;
	while (max_iter)
	{
		a_square = a * a;
		b_square = b * b;
		if (a_square + b_square > 4)
			break ;
		twoab = 2 * a * b;
		a = a_square - b_square + jp->re;
		b = twoab + jp->im;
		max_iter--;
	}
	return (max_iter);
}

void	julia_redraw(t_mlx *mlx, t_julia_params *jp)
{
	t_pixel	p;
	double	re;
	double	im;
	int		iter;
	int		color_value;

	p.y = 0;
	while (p.y < HEIGHT)
	{
		p.x = 0;
		while (p.x < WIDTH)
		{
			complx_pxl_trans(&mlx->rec, &re, &im, &p);
			iter = j_esc_time(re, im, jp, MAX_ITER);
			color_value = new_color(iter, MAX_ITER);
			put_pixel(mlx, p.x, p.y, color_value);
			p.x++;
		}
		p.y++;
	}
}

void	julia(char **av, t_mlx *mlx, t_julia_params *jp)
{
	parse_julia(av, jp);
	set_julia(&mlx->rec);
	julia_redraw(mlx, jp);
}
