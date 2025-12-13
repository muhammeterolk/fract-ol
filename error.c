/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:22:26 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/13 16:03:20 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "libft/libft.h"

void	print_usage_and_exit(char *error)
{
	write(2, "Error: ", 7);
	if (!ft_strncmp(error, "julia", 6))
	{
		write(2, "Julia requires 2 parameters\n", 29);
		write(2, "Usage: ./fractol julia <real> <imaginary>\n", 43);
		write(2, "Example: ./fractol julia -0.7 0.27015\n", 39);
	}
	else if (!ft_strncmp(error, "mandelbrot", 11))
	{
		write(2, "Mandelbrot takes no parameters\n", 32);
		write(2, "Usage: ./fractol mandelbrot\n", 29);
	}
	else
	{
		write(2, "Invalid arguments\n", 18);
		write(2, "Available fractals: mandelbrot, julia\n\n", 40);
		write(2, "Usage:\n", 7);
		write(2, "  ./fractol mandelbrot\n", 24);
		write(2, "  ./fractol julia <real> <imaginary>\n", 38);
		write(2, "\nExample:\n", 10);
		write(2, "  ./fractol mandelbrot\n", 24);
		write(2, "  ./fractol julia -0.7 0.27015\n", 32);
	}
	exit(1);
}
