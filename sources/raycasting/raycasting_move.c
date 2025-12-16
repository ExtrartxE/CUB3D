/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_move.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 13:40:00 by paboute           #+#    #+#             */
/*   Updated: 2025/12/16 13:35:40 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/raycasting.h"
#include "../../includes/walking.h"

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
