/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walking.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 13:17:21 by praucq            #+#    #+#             */
/*   Updated: 2025/12/05 04:07:07 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/main.h"

/*
A modulo (%) specialized for PI
*/
static double	modulo_pi(double pouf)
{
	while (pouf < 0)
		pouf += 3.141592653589793;
	while (pouf >= 3.141592653589793)
		pouf -= 3.141592653589793;
	return (pouf);
}

/*
Calculates where the character should be if corresponding keys are pressed.
Then proceed to verify if he/she/they
	collided with a wall via collision_detection().
Any correction will be done in function called by the above mentioned function.
Then update the index of the cell we are now in.
*/
void	walking(t_simu *simu, double dir, double speed)
{
	simu->x_calc = simu->x_view + speed * sin(dir);
	simu->y_calc = simu->y_view + speed * cos(dir);
	collision_detection(simu);
	simu->index_x = (int)(simu->x_view / simu->wall_size);
	simu->index_y = (int)(simu->y_view / simu->wall_size);
}

/*
Change the angle of view if corresponding keys are pressed.
Or if a direction key is pressed, calls walking()

The last input of walking() is the walking speed,
which remains to be determined while testing.
*/
int	moving(t_simu *simu)
{
	if (simu->mlx_data->rotate_left)
		simu->angle = modulo_pi(simu->angle - 0.00390625);
	if (simu->mlx_data->rotate_right)
		simu->angle = modulo_pi(simu->angle + 0.00390625);
	if (simu->angle < 0.00390625 || simu->angle > 3.13768638)
		simu->angle = 0;
	else if (simu->angle > 0.78149191 && simu->angle < 0.78930441)
		simu->angle = 3.141592653589793 / 4;
	else if (simu->angle > 1.56689007 && simu->angle < 1.57470257)
		simu->angle = 3.141592653589793 / 2;
	else if (simu->angle > 2.35228823 && simu->angle < 2.36010073)
		simu->angle = 3.141592653589793 * 3 / 4;
	if (simu->mlx_data->forward || simu->mlx_data->back
		|| simu->mlx_data->left || simu->mlx_data->right)
		walking(simu, modulo_pi(simu->dir + simu->angle), 1);
	return (0);
}
