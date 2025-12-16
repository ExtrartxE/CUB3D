/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 17:25:04 by paboute           #+#    #+#             */
/*   Updated: 2025/12/16 13:28:19 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/raycasting.h"

static int	select_texture(t_simu *simu)
{
	if (simu->ray.side == 0)
	{
		if (simu->ray.raydir_x > 0)
			return (3);
		return (2);
	}
	if (simu->ray.raydir_y > 0)
		return (1);
	return (0);
}

static double	calc_wall_x(t_simu *simu)
{
	double	wall_x;

	if (simu->ray.side == 0)
		wall_x = simu->y_view + simu->ray.perpwalldist
			* simu->ray.raydir_y;
	else
		wall_x = simu->x_view + simu->ray.perpwalldist
			* simu->ray.raydir_x;
	return (wall_x - floor(wall_x));
}

static t_texture_vars	get_texture_details(t_simu *simu,
		int tex_index, double wall_x)
{
	t_texture_vars	tv;
	int				tex_w;
	int				tex_h;

	tex_w = simu->mlx_data->textures[tex_index].width;
	tex_h = simu->mlx_data->textures[tex_index].height;
	tv.tex_x = (int)(wall_x * (double)tex_w);
	if ((simu->ray.side == 0 && simu->ray.raydir_x > 0)
		|| (simu->ray.side == 1 && simu->ray.raydir_y < 0))
		tv.tex_x = tex_w - tv.tex_x - 1;
	tv.step = 1.0 * tex_h / simu->ray.line_height;
	tv.tex_pos = (simu->ray.draw_start - simu->mlx_data->height / 2
			+ simu->ray.line_height / 2) * tv.step;
	return (tv);
}

static void	draw_wall(t_simu *simu, int x, int tex_index, double wall_x)
{
	t_texture_vars	tv;
	int				y;
	int				tex_y;
	int				color;
	int				tex_w;

	tv = get_texture_details(simu, tex_index, wall_x);
	y = simu->ray.draw_start;
	tex_w = simu->mlx_data->textures[tex_index].width;
	while (y < simu->ray.draw_end)
	{
		tex_y = (int)tv.tex_pos;
		tv.tex_pos += tv.step;
		color = simu->mlx_data->textures[tex_index].addr[
			tex_w * tex_y + tv.tex_x];
		put_pixel_to_image(simu, x, y, color);
		y++;
	}
	while (y < simu->mlx_data->height)
	{
		put_pixel_to_image(simu, x, y, simu->map->floor_color);
		y++;
	}
}

void	render_wall_column(t_simu *simu, int x)
{
	double	wall_x;
	int		tex_index;
	int		y;

	y = 0;
	draw_ceiling_floor(simu, x, &y);
	wall_x = calc_wall_x(simu);
	tex_index = select_texture(simu);
	draw_wall(simu, x, tex_index, wall_x);
}
