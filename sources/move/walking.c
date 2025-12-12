/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walking.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 13:17:21 by praucq            #+#    #+#             */
/*   Updated: 2025/12/12 17:04:33 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/walking.h"
#include "../../includes/collision.h"

/*
A modulo (%) specialized for PI
*/
static double	modulo_2pi(double pouf)
{
	while (pouf < 0)
		pouf += 2 * PI;
	while (pouf >= 2 * PI)
		pouf -= 2 * PI;
	return (pouf);
}

/*
Calculate the walking direction depending
on the current angle and all the inputs.
*/
static double	calculate_dir(t_simu *simu)
{
	double	dir;

	if (simu->mlx_data->forward && simu->mlx_data->right
		&& !simu->mlx_data->left && !simu->mlx_data->back)
		return (modulo_2pi(simu->angle + 7 * PI / 4));
	dir = 0;
	if (simu->mlx_data->back && !simu->mlx_data->forward)
		dir = PI;
	if (simu->mlx_data->right && !simu->mlx_data->left)
	{
		if (simu->mlx_data->back && !simu->mlx_data->forward)
			dir = (dir + 3 * PI / 2) / 2;
		else
			dir = 3 * PI / 2;
	}
	else if (simu->mlx_data->left && !simu->mlx_data->right)
	{
		if ((simu->mlx_data->forward && !simu->mlx_data->back)
			|| (simu->mlx_data->back && !simu->mlx_data->forward))
			dir = (dir + PI / 2) / 2;
		else
			dir = PI / 2;
	}
	dir = modulo_2pi(simu->angle + dir);
	return (dir);
}

/*
Calculates where the character should be if corresponding keys are pressed.
Then proceed to verify if he/she/they
	collided with a wall via collision_detection().
Any correction will be done in function called by the above mentioned function.
Then update the index of the cell we are now in.
*/
void	walking(t_simu *simu)
{
	double	dir;

	dir = calculate_dir(simu);
	if (dir == 0.0 && (!simu->mlx_data->forward || simu->mlx_data->back))
		return ;
	simu->x_calc = simu->x_view + simu->movespeed * cos(dir);
	simu->y_calc = simu->y_view + simu->movespeed * sin(dir);
	simu->index_x = (int)(simu->x_calc / simu->wall_size);
	simu->index_y = (int)(simu->y_calc / simu->wall_size);
	if (simu->index_x < 1 || simu->index_x >= simu->map->width
		|| simu->index_y < 1 || simu->index_y > simu->map->height
		|| simu->map->map[simu->index_x][simu->index_y] != '0')
	{
		printf("\033[%d;%dHRespawn due to phasing through ", 15, 10);
		printf("walls.\nShould this message appears at any moment, ");
		printf("it means something went wrong with our precautions.\n");
		simu->index_x = simu->map->start_x;
		simu->index_y = simu->map->start_y;
		simu->x_view = (simu->index_x + 0.5) * simu->wall_size;
		simu->y_view = (simu->index_y + 0.5) * simu->wall_size;
		return ;
	}
	collision_detection(simu);
	simu->y_view = simu->y_calc;
	simu->x_view = simu->x_calc;
}

/*
Change the angle of view if corresponding keys are pressed.
Or if a direction key is pressed, calls walking()

The last input of walking() is the walking speed,
which remains to be determined while testing.
*/
int	moving(t_simu *simu)
{
	double	prec;

	prec = ROT_SPD * 0.9;
	if (simu->mlx_data->rotate_left && !simu->mlx_data->rotate_right)
		simu->angle = modulo_2pi(simu->angle + simu->rotspeed);
	if (simu->mlx_data->rotate_right && !simu->mlx_data->rotate_left)
		simu->angle = modulo_2pi(simu->angle - simu->rotspeed);
	if (simu->angle < prec || simu->angle > 2 * PI - prec)
		simu->angle = 0;
	else if (simu->angle > PI / 2 - prec && simu->angle < PI / 2 + prec)
		simu->angle = PI / 2;
	else if (simu->angle > PI - prec && simu->angle < PI + prec)
		simu->angle = PI;
	else if (simu->angle > 3 * PI / 2 - prec && simu->angle < 3 * PI / 2 + prec)
		simu->angle = 3 * PI / 2;
	if ((simu->mlx_data->forward || simu->mlx_data->back
			|| simu->mlx_data->left || simu->mlx_data->right)
		&& !(simu->mlx_data->forward && simu->mlx_data->back
			&& simu->mlx_data->left && simu->mlx_data->right))
		walking(simu);
	return (0);
}
