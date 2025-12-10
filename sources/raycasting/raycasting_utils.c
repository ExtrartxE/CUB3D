/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 12:56:55 by paboute           #+#    #+#             */
/*   Updated: 2025/12/10 15:00:53 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/raycasting.h"

void	put_pixel_to_image(t_simu *simu, int x, int y, int color)
{
	if (x >= 0 && x < simu->mlx_data->width && y >= 0
		&& y < simu->mlx_data->height)
		simu->mlx_data->addr[y * simu->mlx_data->width + x] = color;
}

void	calculate_projection(t_simu *simu)
{
	if (simu->ray.side == 0)
		simu->ray.perpwalldist = ((double)simu->ray.map_x
				- simu->x_view + (1 - simu->ray.step_x) / 2.0)
			/ simu->ray.raydir_x;
	else
		simu->ray.perpwalldist = ((double)simu->ray.map_y
				- simu->y_view + (1 - simu->ray.step_y) / 2.0)
			/ simu->ray.raydir_y;
	simu->ray.line_height = (int)(simu->mlx_data->height
			/ simu->ray.perpwalldist);
	simu->ray.draw_start = -simu->ray.line_height / 2
		+ simu->mlx_data->height / 2;
	if (simu->ray.draw_start < 0)
		simu->ray.draw_start = 0;
	simu->ray.draw_end = simu->ray.line_height / 2
		+ simu->mlx_data->height / 2;
	if (simu->ray.draw_end >= simu->mlx_data->height)
		simu->ray.draw_end = simu->mlx_data->height - 1;
}

void	perform_dda(t_simu *simu)
{
	simu->ray.hit = 0;
	while (simu->ray.hit == 0)
	{
		if (simu->ray.sidedist_x < simu->ray.sidedist_y)
		{
			simu->ray.sidedist_x += simu->ray.deltadist_x;
			simu->ray.map_x += simu->ray.step_x;
			simu->ray.side = 0;
		}
		else
		{
			simu->ray.sidedist_y += simu->ray.deltadist_y;
			simu->ray.map_y += simu->ray.step_y;
			simu->ray.side = 1;
		}
		if (simu->map->map[simu->ray.map_x][simu->ray.map_y] == '1')
			simu->ray.hit = 1;
	}
}

void	calculate_step_and_sidedist(t_simu *simu)
{
	if (simu->ray.raydir_x < 0)
	{
		simu->ray.step_x = -1;
		simu->ray.sidedist_x = (simu->x_view - simu->ray.map_x)
			* simu->ray.deltadist_x;
	}
	else
	{
		simu->ray.step_x = 1;
		simu->ray.sidedist_x = (simu->ray.map_x + 1.0 - simu->x_view)
			* simu->ray.deltadist_x;
	}
	if (simu->ray.raydir_y < 0)
	{
		simu->ray.step_y = -1;
		simu->ray.sidedist_y = (simu->y_view - simu->ray.map_y)
			* simu->ray.deltadist_y;
	}
	else
	{
		simu->ray.step_y = 1;
		simu->ray.sidedist_y = (simu->ray.map_y + 1.0 - simu->y_view)
			* simu->ray.deltadist_y;
	}
}

void	raycasting_init_step(t_simu *simu, int x)
{
	simu->ray.camera_x = 2 * x / (double)simu->mlx_data->width - 1;
	simu->ray.raydir_x = simu->dir_x + simu->plane_x
		* simu->ray.camera_x;
	simu->ray.raydir_y = simu->dir_y + simu->plane_y
		* simu->ray.camera_x;
	simu->ray.map_x = (int)simu->x_view;
	simu->ray.map_y = (int)simu->y_view;
	if (simu->ray.raydir_x == 0)
		simu->ray.deltadist_x = 1e30;
	else
		simu->ray.deltadist_x = fabs(1 / simu->ray.raydir_x);
	if (simu->ray.raydir_y == 0)
		simu->ray.deltadist_y = 1e30;
	else
		simu->ray.deltadist_y = fabs(1 / simu->ray.raydir_y);
	simu->ray.x = x;
}
