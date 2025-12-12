/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_setup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 16:55:45 by paboute           #+#    #+#             */
/*   Updated: 2025/12/12 04:04:02 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/simulation.h"
#include "../../includes/struct/mlx_data.h"

/*
Loads a single texture into the mlx_data structure.
*/
void	get_texture_data(t_simu *simu, int index, char *path)
{
	t_img	*tex;

	tex = &simu->mlx_data->textures[index];
	tex->img = mlx_xpm_file_to_image(simu->mlx_data->mlx_ptr,
			path, &tex->width, &tex->height);
	if (!tex->img)
		ft_mlx_error_clean(simu, "Error\nFailed to load texture file.\n");
	tex->addr = (int *)mlx_get_data_addr(tex->img,
			&tex->bits_per_pixel, &tex->line_length, &tex->endian);
}

/*
Loads all wall textures.
*/
static void	load_all_textures(t_simu *simu)
{
	get_texture_data(simu, 0, simu->map->north);
	get_texture_data(simu, 1, simu->map->south);
	get_texture_data(simu, 2, simu->map->east);
	get_texture_data(simu, 3, simu->map->west);
}

/*
Sets mlx window dimensions within allowed min/max.
*/
static void	set_window_dimensions(t_data_mlx *mlx, int screen_w, int screen_h)
{
	if (screen_w > MAX_W)
		mlx->width = MAX_W;
	else if (screen_w < MIN_W)
		mlx->width = MIN_W;
	else
		mlx->width = screen_w;
	if (screen_h > MAX_H)
		mlx->height = MAX_H;
	else if (screen_h < MIN_H)
		mlx->height = MIN_H;
	else
		mlx->height = screen_h;
}

/*
Initializes mlx pointers, window, and main image.
*/
int	init_mlx_pointers_and_window(t_simu *simu)
{
	t_data_mlx	*mlx;
	int			screen_w;
	int			screen_h;

	mlx = simu->mlx_data;
	mlx->mlx_ptr = mlx_init();
	if (!mlx->mlx_ptr)
		ft_mlx_error_clean(simu, "Error\nProblem with mlx init\n");
	mlx_get_screen_size(mlx->mlx_ptr, &screen_w, &screen_h);
	set_window_dimensions(mlx, screen_w, screen_h);
	mlx->img = mlx_new_image(mlx->mlx_ptr, mlx->width, mlx->height);
	if (!mlx->img)
		ft_mlx_error_clean(simu, "Error\nImage creation failed\n");
	mlx->addr = (int *)mlx_get_data_addr(mlx->img,
			&mlx->bits_per_pixel, &mlx->line_length, &mlx->endian);
	mlx->mlx_win = mlx_new_window(mlx->mlx_ptr, mlx->width,
			mlx->height, "cub3D");
	if (!mlx->mlx_win)
		ft_mlx_error_clean(simu, "Error\nWindow creation failed\n");
	return (0);
}

/*
Initializes mlx and loads all textures.
*/
int	init_mlx(t_simu *simu)
{
	init_mlx_pointers_and_window(simu);
	load_all_textures(simu);
	return (0);
}
