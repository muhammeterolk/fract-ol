/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mandelbrot.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:23:15 by mkanat            #+#    #+#             */
/*   Updated: 2025/11/07 21:25:55 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minilibx-linux/mlx.h"
#include "fractol.h"

void	set_mandelbrot(t_rectangle *rec)
{
	double	resolution;

	resolution = ((double)WIDTH / (double)HEIGHT);
	rec->min_x = -2.0;
	rec->max_x = 1.0;
	rec->gap_x = ((rec->max_x) - (rec->min_x));
	rec->gap_y = (rec->gap_x / resolution);
	rec->min_y = -(rec->gap_y * 0.5);
	rec->max_y = (rec->gap_y * 0.5);
}

int	m_escape_time(t_mandelbrot *mb, double c_re, double c_im, int max_iter)
{
	mb->a = 0;
	mb->b = 0;
	while (max_iter > 0)
	{
		mb->a_square = mb->a * mb->a;
		mb->b_square = mb->b * mb->b;
		if (mb->a_square + mb->b_square > 4)
			break ;
		mb->twoab = 2 * (mb->a * mb->b);
		mb->a = mb->a_square - mb->b_square + c_re;
		mb->b = mb->twoab + c_im;
		max_iter--;
	}
	return (max_iter);
}

int	mandelbrot_iter(double c_re, double c_im, int max_iter)
{
	t_mandelbrot	mb;

	return (m_escape_time(&mb, c_re, c_im, max_iter));
}

void	mandelbrot_redraw(t_mlx *mlx)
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
			iter = mandelbrot_iter(re, im, MAX_ITER);
			color_value = new_color(iter, MAX_ITER);
			put_pixel(mlx, p.x, p.y, color_value);
			p.x++;
		}
		p.y++;
	}
}

void	mandelbrot(t_mlx *mlx)
{
	set_mandelbrot(&mlx->rec);
	mandelbrot_redraw(mlx);
}
