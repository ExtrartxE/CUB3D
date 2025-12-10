/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 15:03:53 by paboute           #+#    #+#             */
/*   Updated: 2025/12/10 15:04:26 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/simulation.h"
#include "../../includes/struct/mlx_data.h"

/*Handle key press (set movement/rotation flags).*/
int	key_press(int keycode, t_simu *simu)
{
	if (keycode == KEY_ESC)
		close_window_hook(simu);
	else if (keycode == KEY_W)
		simu->mlx_data->forward = 1;
	else if (keycode == KEY_S)
		simu->mlx_data->back = 1;
	else if (keycode == KEY_A)
		simu->mlx_data->left = 1;
	else if (keycode == KEY_D)
		simu->mlx_data->right = 1;
	else if (keycode == KEY_LEFT)
		simu->mlx_data->rotate_left = 1;
	else if (keycode == KEY_RIGHT)
		simu->mlx_data->rotate_right = 1;
	return (0);
}

/*Handle key release (reset movement/rotation flags).*/
int	key_release(int keycode, t_simu *simu)
{
	if (keycode == KEY_W)
		simu->mlx_data->forward = 0;
	else if (keycode == KEY_S)
		simu->mlx_data->back = 0;
	else if (keycode == KEY_A)
		simu->mlx_data->left = 0;
	else if (keycode == KEY_D)
		simu->mlx_data->right = 0;
	else if (keycode == KEY_LEFT)
		simu->mlx_data->rotate_left = 0;
	else if (keycode == KEY_RIGHT)
		simu->mlx_data->rotate_right = 0;
	return (0);
}
