/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 15:00:02 by paboute           #+#    #+#             */
/*   Updated: 2025/12/10 15:00:06 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/raycasting.h"

void	draw_ceiling_floor(t_simu *simu, int x, int *y)
{
	while (*y < simu->ray.draw_start)
	{
		put_pixel_to_image(simu, x, *y, simu->map->roof_color);
		(*y)++;
	}
}
