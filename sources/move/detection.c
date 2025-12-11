/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   detection.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 15:37:45 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 14:52:29 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/walking.h"
#include "../../includes/collision.h"
#include "../../includes/utils.h"

/*
Determine in which region the character will be standing after the movement.

In a single cell (walkable area from the map), the regions are :
432
501
678
*/
int	region_detection(t_simu	*simu)
{
	double	x;
	double	y;

	x = modulo(simu->x_calc, simu->wall_size);
	y = modulo(simu->y_calc, simu->wall_size);
	if (x <= simu->coll_radius && y <= simu->coll_radius)
		return (6);
	if (x <= simu->coll_radius && y < simu->wall_size - simu->coll_radius)
		return (5);
	if (x <= simu->coll_radius)
		return (4);
	if (x < simu->wall_size - simu->coll_radius && y <= simu->coll_radius)
		return (7);
	if (y <= simu->coll_radius)
		return (8);
	if (x < simu->wall_size - simu->coll_radius
		&& y < simu->wall_size - simu->coll_radius)
		return (0);
	if (x < simu->wall_size - simu->coll_radius)
		return (3);
	if (y < simu->wall_size - simu->coll_radius)
		return (1);
	return (2);
}

/*
We start with four successive and excluding check to see if a wall is
	adjacent to our cell and weither we collided with it.
	If so, we call collision_simple().
We then verify if we collided with a sharp corner,
	and if so, we call collision_corner.
*/
void	collision_detect_corner(t_simu *simu, int region, int ind_x, int ind_y)
{
	if (region == 2 && (simu->map->map[ind_x][ind_y + 1] == '1'
		|| simu->map->map[ind_x + 1][ind_y] == '1'))
		collision_simple(simu, region, ind_x, ind_y);
	else if (region == 4 && (simu->map->map[ind_x][ind_y + 1] == '1'
		|| simu->map->map[ind_x - 1][ind_y] == '1'))
		collision_simple(simu, region, ind_x, ind_y);
	else if (region == 6 && (simu->map->map[ind_x][ind_y - 1] == '1'
		|| simu->map->map[ind_x - 1][ind_y] == '1'))
		collision_simple(simu, region, ind_x, ind_y);
	else if (region == 8 && (simu->map->map[ind_x][ind_y - 1] == '1'
		|| simu->map->map[ind_x + 1][ind_y] == '1'))
		collision_simple(simu, region, ind_x, ind_y);
	else if (region == 2 && simu->map->map[ind_x + 1][ind_y + 1] == '1')
		collision_corner(simu, region, ind_x, ind_y);
	else if (region == 4 && simu->map->map[ind_x - 1][ind_y + 1] == '1')
		collision_corner(simu, region, ind_x, ind_y);
	else if (region == 6 && simu->map->map[ind_x - 1][ind_y - 1] == '1')
		collision_corner(simu, region, ind_x, ind_y);
	else if (region == 8 && simu->map->map[ind_x + 1][ind_y - 1] == '1')
		collision_corner(simu, region, ind_x, ind_y);
}

/*
Determine if we might collide with a wall in a "simple manner".
If so, calls collision_simple().

Note : a "simple manner" means their is one
	and only one possible wall to worry about.
If we are in the cell's corner, use more complex checks
	via collision_detect_corner().
*/
void	collision_detection(t_simu *simu)
{
	int		ind_x;
	int		ind_y;
	double	coll_radius;
	int		region;

	region = region_detection(simu);
	if (!region)
		return ;
	ind_x = simu->index_x;
	ind_y = simu->index_y;
	coll_radius = simu->coll_radius;
	if (region % 2)
	{
		if (region == 1 && simu->map->map[ind_x + 1][ind_y] == '1')
			collision_simple(simu, region, ind_x, ind_y);
		else if (region == 3 && simu->map->map[ind_x][ind_y + 1] == '1')
			collision_simple(simu, region, ind_x, ind_y);
		else if (region == 5 && simu->map->map[ind_x - 1][ind_y] == '1')
			collision_simple(simu, region, ind_x, ind_y);
		else if (region == 7 && simu->map->map[ind_x][ind_y - 1] == '1')
			collision_simple(simu, region, ind_x, ind_y);
	}
	else
		collision_detect_corner(simu, region, ind_x, ind_y);
}
