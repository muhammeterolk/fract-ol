/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkanat <mkanat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 15:22:53 by mkanat            #+#    #+#             */
/*   Updated: 2025/12/13 16:43:50 by mkanat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# define WIDTH  800
# define HEIGHT 600
# define MAX_ITER 100

typedef enum e_fractal_type
{
	MANDELBROT,
	JULIA
}	t_fractal_type;

typedef struct s_julia_params
{
	double	re;
	double	im;
}	t_julia_params;

typedef struct s_mandelbrot
{
	double	a;
	double	b;
	double	a_square;
	double	b_square;
	double	twoab;
}	t_mandelbrot;

typedef struct s_rectangle
{
	double	min_x;
	double	min_y;
	double	max_x;
	double	max_y;
	double	gap_x;
	double	gap_y;
	double	scale_x;
	double	scale_y;
}	t_rectangle;

typedef struct s_color
{
	int		r;
	int		g;
	int		b;
}	t_color;

typedef struct s_palette
{
	t_color	clr[7];
	double	range[7];
}	t_palette;

typedef struct s_mouse
{
	double	old_h;
	double	old_w;
	double	new_h;
	double	new_w;
	double	factor;
	double	reduction_x;
	double	reduction_y;
}	t_mouse;

typedef struct s_mlx
{
	t_rectangle		rec;
	t_fractal_type	type;
	t_julia_params	julia_params;
	t_mouse			mouse;
	void			*starter;
	void			*window;
	void			*image;
	char			*image_data;
	int				bpp;	
	int				line_len;
	int				endian;
}	t_mlx;

typedef struct s_pixel
{
	int	x;
	int	y;
}	t_pixel;	

void	print_usage_and_exit(char *error);
void	is_number(int ac, char **av);
void	complx_pxl_trans(t_rectangle *rec, double *re, double *im, t_pixel *m);
void	julia(char **av, t_mlx *mlx, t_julia_params *jp);
void	julia_redraw(t_mlx *mlx, t_julia_params *jp);
void	mandelbrot(t_mlx *mlx);
void	mandelbrot_redraw(t_mlx *mlx);
void	set_mandelbrot(t_rectangle *rec);
void	set_julia(t_rectangle *rec);
void	parse_julia(char **av, t_julia_params *jp);
int		m_escape_time(t_mandelbrot *mb, double c_re, double c_im, int max_iter);
int		j_esc_time(double z_re, double z_im, t_julia_params *jp, int max_itr);
int		mandelbrot_iter(double c_re, double c_im, int max_iter);
void	put_pixel(t_mlx *mlx, int x, int y, int color);
void	app(t_palette *p);
void	app2(t_palette *p);
int		new_color(int iter, int max_iter);
int		app_setting(t_mlx *mlx);
int		esc_hook(int code, void *param);
int		x_hook(void *param);
int		mouse_hook(int button, int x, int y, void *param);

#endif