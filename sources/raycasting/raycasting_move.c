/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_move.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 13:40:00 by paboute           #+#    #+#             */
/*   Updated: 2025/12/11 14:48:13 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/raycasting.h"
#include "../../includes/walking.h"

/*
** Handles player rotation by updating the direction and camera
** plane vectors.
*/
/* static void	handle_rotation(t_simu *simu)
{
	double	old_dir_x;
	double	old_plane_x;
	double	rot_speed;

	if (simu->mlx_data->rotate_left)
		rot_speed = simu->rotspeed;
	else if (simu->mlx_data->rotate_right)
		rot_speed = -simu->rotspeed;
	else
		return ;
	rot_speed *= 1.0;
	old_dir_x = simu->dir_x;
	old_plane_x = simu->plane_x;
	simu->dir_x = simu->dir_x * cos(rot_speed)
		- simu->dir_y * sin(rot_speed);
	simu->dir_y = old_dir_x * sin(rot_speed)
		+ simu->dir_y * cos(rot_speed);
	simu->plane_x = simu->plane_x * cos(rot_speed)
		- simu->plane_y * sin(rot_speed);
	simu->plane_y = old_plane_x * sin(rot_speed)
		+ simu->plane_y * cos(rot_speed);
} */

/*
** Handles forward/backward movement with collision check.
*/
/* static void	handle_forward_back(t_simu *simu)
{
	double	ms;

	ms = simu->movespeed;
	if (simu->mlx_data->forward == 1)
	{
		if (simu->map->map[(int)(simu->x_view + simu->dir_x * ms * 2)]
			[(int)simu->y_view] == '0')
			simu->x_view += simu->dir_x * ms;
		if (simu->map->map[(int)simu->x_view]
			[(int)(simu->y_view + simu->dir_y * ms * 2)] == '0')
			simu->y_view += simu->dir_y * ms;
	}
	if (simu->mlx_data->back == 1)
	{
		if (simu->map->map[(int)(simu->x_view - simu->dir_x * ms * 2)]
			[(int)simu->y_view] == '0')
			simu->x_view -= simu->dir_x * ms;
		if (simu->map->map[(int)simu->x_view]
			[(int)(simu->y_view - simu->dir_y * ms * 2)] == '0')
			simu->y_view -= simu->dir_y * ms;
	}
} */

/*
** Handles left/right strafing with collision check.
*/
/* static void	handle_strafe(t_simu *simu)
{
	double	ms;

	ms = simu->movespeed;
	if (simu->mlx_data->right == 1)
	{
		if (simu->map->map[(int)(simu->x_view + simu->dir_y * ms * 2)]
			[(int)simu->y_view] == '0')
			simu->x_view += simu->dir_y * ms;
		if (simu->map->map[(int)simu->x_view]
			[(int)(simu->y_view - simu->dir_x * ms * 2)] == '0')
			simu->y_view -= simu->dir_x * ms;
	}
	if (simu->mlx_data->left == 1)
	{
		if (simu->map->map[(int)(simu->x_view - simu->dir_y * ms * 2)]
			[(int)simu->y_view] == '0')
			simu->x_view -= simu->dir_y * ms;
		if (simu->map->map[(int)simu->x_view]
			[(int)(simu->y_view + simu->dir_x * ms * 2)] == '0')
			simu->y_view += simu->dir_x * ms;
	}
} */

/*
** Master movement update function.
*/
void	update_player_state(t_simu *simu)
{
	moving(simu);
	simu->dir_x = cos(simu->angle);
	simu->dir_y = sin(simu->angle);
	simu->plane_x = sin(simu->angle) * FOV_FACTOR;
	simu->plane_y = -cos(simu->angle) * FOV_FACTOR;
}

/* void	update_player_state(t_simu *simu)
{
	handle_forward_back(simu);
	handle_strafe(simu);
	handle_rotation(simu);
} */
