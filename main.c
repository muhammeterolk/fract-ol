/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:23:09 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/13 16:38:20 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include "minilibx-linux/mlx.h"
#include "libft/libft.h"

void	parse_args(int ac, char **s, t_fractal_type *type)
{
	if (ac == 2 && !ft_strncmp(s[1], "mandelbrot", 11))
		*type = MANDELBROT;
	else if (ac == 4 && !ft_strncmp(s[1], "julia", 6))
	{
		is_number(ac, s);
		*type = JULIA;
	}
	else if (!ft_strncmp(s[1], "julia", 6))
		print_usage_and_exit("julia");
	else if (!ft_strncmp(s[1], "mandelbrot", 11))
		print_usage_and_exit("mandelbrot");
	else
		print_usage_and_exit("incorrect usage");
}

int	app_setting(t_mlx *mlx)
{
	mlx->starter = mlx_init();
	if (!mlx->starter)
		return (0);
	mlx->window = mlx_new_window (mlx->starter, WIDTH, HEIGHT, "fractol");
	if (!mlx->window)
	{
		mlx_destroy_display(mlx->starter);
		return (0);
	}
	mlx->image = mlx_new_image(mlx->starter, WIDTH, HEIGHT);
	if (!mlx->image)
	{
		mlx_destroy_window(mlx->starter, mlx->window);
		mlx_destroy_display(mlx->starter);
		return (0);
	}
	mlx->image_data = mlx_get_data_addr(mlx->image, &mlx->bpp,
			&mlx->line_len, &mlx->endian);
	return (1);
}

int	main(int ac, char **av)
{
	t_mlx	mlx;

	if (ac == 1)
		print_usage_and_exit("incorrect usage");
	parse_args (ac, av, &mlx.type);
	if (!app_setting(&mlx))
		return (1);
	if (mlx.type == MANDELBROT)
		mandelbrot(&mlx);
	else
		julia(av, &mlx, &mlx.julia_params);
	mlx_put_image_to_window(mlx.starter, mlx.window, mlx.image, 0, 0);
	mlx_hook(mlx.window, 2, 1, esc_hook, &mlx);
	mlx_hook(mlx.window, 17, 0, x_hook, &mlx);
	mlx_hook(mlx.window, 4, 4, mouse_hook, &mlx);
	mlx_hook(mlx.window, 5, 4, mouse_hook, &mlx);
	mlx_loop(mlx.starter);
}
