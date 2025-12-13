/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractal_print.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:22:48 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/06 12:21:01 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	put_pixel(t_mlx *mlx, int x, int y, int color)
{
	int	*pixel;
	int	bpp_bytes;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	if (mlx->bpp != 32)
		return ;
	bpp_bytes = mlx->bpp / 8;
	pixel = (int *)(mlx->image_data + ((y * mlx->line_len) + (x * bpp_bytes)));
	*pixel = color;
}

void	app(t_palette *p)
{
	p->range[0] = 0.00;
	p->range[1] = 0.16;
	p->range[2] = 0.33;
	p->range[3] = 0.50;
	p->range[4] = 0.66;
	p->range[5] = 0.83;
	p->range[6] = 1.00;
}

void	app2(t_palette *p)
{
	p->clr[0].r = 0;
	p->clr[0].g = 0;
	p->clr[0].b = 0;
	p->clr[1].r = 0;
	p->clr[1].g = 0;
	p->clr[1].b = 255;
	p->clr[2].r = 0;
	p->clr[2].g = 255;
	p->clr[2].b = 255;
	p->clr[3].r = 0;
	p->clr[3].g = 255;
	p->clr[3].b = 0;
	p->clr[4].r = 255;
	p->clr[4].g = 255;
	p->clr[4].b = 0;
	p->clr[5].r = 255;
	p->clr[5].g = 100;
	p->clr[5].b = 0;
	p->clr[6].r = 255;
	p->clr[6].g = 255;
	p->clr[6].b = 255;
}

int	new_color(int iter, int max_iter)
{
	int			i;
	double		ratio;
	double		rate;
	t_palette	p;
	t_color		c;

	if (iter == 0)
		return (0x000000);
	i = 0;
	app(&p);
	app2(&p);
	rate = (double)(max_iter - iter) / (double)max_iter;
	while (i < 6)
	{
		if (rate <= p.range[i + 1])
			break ;
		i++;
	}
	ratio = (rate - p.range[i]) / (p.range[i + 1] - p.range[i]);
	c.r = p.clr[i].r + ratio * (p.clr[i + 1].r - p.clr[i].r);
	c.g = p.clr[i].g + ratio * (p.clr[i + 1].g - p.clr[i].g);
	c.b = p.clr[i].b + ratio * (p.clr[i + 1].b - p.clr[i].b);
	return (c.r << 16 | c.g << 8 | c.b);
}
