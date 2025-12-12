/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 16:45:34 by praucq            #+#    #+#             */
/*   Updated: 2025/12/12 03:21:01 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/walking.h"
#include "../../includes/utils.h"
#include "../../includes/struct/simulation.h"

/*
Collision with a wall directly adjacent to the current cell.
Does allow for collisions with two walls in the cell corner.
*/
void	collision_simple(t_simu *simu, int region, int ind_x, int ind_y)
{
	double	coll_radius;
	
	coll_radius = simu->coll_radius;
	if ((region == 4 || region == 3 || region == 2)
		&& simu->map->map[ind_x][ind_y + 1] == '1')
		simu->y_calc = (ind_y + 1) * simu->wall_size - coll_radius;
	if ((region == 2 || region == 1 || region == 8)
		&& simu->map->map[ind_x + 1][ind_y] == '1')
		simu->x_calc = (ind_x + 1) * simu->wall_size - coll_radius;
	if ((region == 6 || region == 7 || region == 8)
		&& simu->map->map[ind_x][ind_y - 1] == '1')
		simu->y_calc = ind_y * simu->wall_size + coll_radius;
	if ((region == 4 || region == 5 || region == 6)
		&& simu->map->map[ind_x - 1][ind_y] == '1')
		simu->x_calc = ind_x * simu->wall_size + coll_radius;
}

/*
After colliding with the sharp corner,
we determine the side on which we will stand after the correction.
To do so, we "simply" check weither we are closer to
the non-colliding area of one side or the other an pick accordingly.
*/
void	collision_corner(t_simu *simu, int region, int ind_x, int ind_y)
{
	double	cell;
	double	radius;
	double	x;
	double	y;

	cell = simu->wall_size;
	radius = simu->coll_radius;
	x = simu->x_calc;
	y = simu->y_calc;
	if (region == 2 && modulo(x, cell) <= modulo(y, cell))
		simu->x_calc = (ind_x + 1) * cell - radius;
	else if (region == 2)
		simu->y_calc = (ind_y + 1) * cell - radius;
	else if (region == 6 && modulo(x, cell) >= modulo(y, cell))
		simu->x_calc = (ind_x) * cell + radius;
	else if (region == 6)
		simu->y_calc = (ind_y) * cell + radius;
	else if (region == 8 && cell - modulo(x, cell) >= modulo(y, cell))
		simu->x_calc = (ind_x + 1) * cell - radius;
	else if (region == 8)
		simu->y_calc = (ind_y) * cell + radius;
	else if (region == 4 && modulo(x, cell) >= cell - modulo(y, cell))
		simu->x_calc = (ind_x) * cell + radius;
	else if (region == 4)
		simu->y_calc = (ind_y + 1) * cell - radius;
}
