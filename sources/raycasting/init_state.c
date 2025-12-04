/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_state.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 19:29:10 by paboute           #+#    #+#             */
/*   Updated: 2025/12/04 19:10:44 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/simulation.h"
#include "../../includes/struct/mlx_data.h"
#include <math.h>

#define FOV_FACTOR 0.66

/*
** Convert degrees to radians.
*/
static double	deg_to_rad(double angle)
{
	return (angle * M_PI / 180.0);
}

/*
** Compute initial angle from map char and replace it by '0'.
*/
static double	get_player_angle_and_clean(t_simu *simu)
{
	char	start_char;
	double	angle;

	angle = 0.0;
	start_char = simu->map->map[simu->map->start_x][simu->map->start_y];
	if (start_char == 'E')
		angle = 0.0;
	else if (start_char == 'N')
		angle = 90.0;
	else if (start_char == 'W')
		angle = 180.0;
	else if (start_char == 'S')
		angle = 270.0;
	else
		ft_mlx_error_clean(simu, "Error\nPlayer starting orientation\n");
	simu->map->map[simu->map->start_x][simu->map->start_y] = '0';
	return (angle);
}

/*
** Allocate and initialize mlx structure.
*/
void	init_data_mlx(t_simu *simu)
{
	t_data_mlx	*mlx;

	mlx = (t_data_mlx *)ft_calloc(1, sizeof(t_data_mlx));
	if (!mlx)
		ft_mlx_error_clean(simu,
			"Error\nAllocation de la structure MLX échouée.\n");
	mlx->width = MIN_W;
	mlx->height = MIN_H;
	simu->mlx_data = mlx;
}

/*
** Initialize simu struct.
*/
void	init_simu_state(t_simu *simu)
{
	simu->map = NULL;
	simu->mlx_data = NULL;
	simu->x_view = 0.0;
	simu->y_view = 0.0;
	simu->dir_x = 0.0;
	simu->dir_y = 0.0;
	simu->plane_x = 0.0;
	simu->plane_y = 0.0;
	simu->angle = 0.0;
	simu->dir = 0.0;
	simu->x_calc = 0;
	simu->y_calc = 0;
	simu->index_x = -1;
	simu->index_y = -1;
	simu->wall_size = 0.0;
	simu->char_size = 0.0;
	simu->coll_radius = 0.0;
}

/*
** Compute initial position, direction and camera plane.
*/
void	init_player_state(t_simu *simu)
{
	double	rad_angle;

	simu->x_view = (double)simu->map->start_x + 0.5;
	simu->y_view = (double)simu->map->start_y + 0.5;
	simu->angle = get_player_angle_and_clean(simu);
	rad_angle = deg_to_rad(simu->angle);
	simu->dir_x = cos(rad_angle);
	simu->dir_y = sin(rad_angle);
	simu->plane_x = sin(rad_angle) * FOV_FACTOR;
	simu->plane_y = -cos(rad_angle) * FOV_FACTOR;
	simu->movespeed = 0.08;
	simu->rotspeed = 0.04;
	simu->wall_size = 1.0;
	simu->char_size = 0.5;
	simu->coll_radius = 0.25;
}
