/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:22:59 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/13 15:22:13 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "mlx.h"
#include "fractol.h"

int	esc_hook(int code, void *param)
{
	t_mlx	*mlx;

	mlx = (t_mlx *)param;
	if (code == 65307)
	{
		if (mlx->image)
			mlx_destroy_image(mlx->starter, mlx->image);
		if (mlx->window)
			mlx_destroy_window(mlx->starter, mlx->window);
		if (mlx->starter)
		{
			mlx_destroy_display(mlx->starter);
			free(mlx->starter);
		}
		exit(0);
	}
	return (0);
}

int	x_hook(void *param)
{
	t_mlx	*mlx;

	mlx = (t_mlx *)param;
	if (mlx->image)
		mlx_destroy_image(mlx->starter, mlx->image);
	if (mlx->window)
		mlx_destroy_window(mlx->starter, mlx->window);
	if (mlx->starter)
	{
		mlx_destroy_display(mlx->starter);
		free(mlx->starter);
	}
	exit(0);
	return (0);
}

void	for_redraw(t_mlx *mlx, int button)
{
	if (button == 4)
		mlx->mouse.factor = 1.1;
	else
		mlx->mouse.factor = 0.9;
	mlx->mouse.old_w = mlx->rec.max_x - mlx->rec.min_x;
	mlx->mouse.old_h = mlx->rec.max_y - mlx->rec.min_y;
	mlx->mouse.new_w = mlx->mouse.old_w * mlx->mouse.factor;
	mlx->mouse.new_h = mlx->mouse.old_h * mlx->mouse.factor;
	mlx->mouse.reduction_x = (mlx->mouse.new_w - mlx->mouse.old_w) / 2.0;
	mlx->mouse.reduction_y = (mlx->mouse.new_h - mlx->mouse.old_h) / 2.0;
	mlx->rec.min_x += mlx->mouse.reduction_x;
	mlx->rec.min_y += mlx->mouse.reduction_y;
	mlx->rec.max_x -= mlx->mouse.reduction_x;
	mlx->rec.max_y -= mlx->mouse.reduction_y;
	if (mlx->type == MANDELBROT)
		mandelbrot_redraw(mlx);
	else
		julia_redraw(mlx, &mlx->julia_params);
	mlx_put_image_to_window(mlx->starter, mlx->window, mlx->image, 0, 0);
}

int	mouse_hook(int button, int x, int y, void *param)
{
	t_mlx	*mlx;

	mlx = (t_mlx *)param;
	(void)x;
	(void)y;
	if (button == 4 || button == 5)
		for_redraw(mlx, button);
	return (0);
}
