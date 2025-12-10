/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 13:00:00 by paboute           #+#    #+#             */
/*   Updated: 2025/12/10 14:59:17 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

# include "simulation.h"
# include <math.h>

# define FOV_FACTOR 0.66

typedef struct s_texture_vars
{
	int		tex_x;
	double	step;
	double	tex_pos;
}			t_texture_vars;

// init_states.c + utils.c
void	raycasting_init_step(t_simu *simu, int x);
void	calculate_step_and_sidedist(t_simu *simu);
void	perform_dda(t_simu *simu);
void	calculate_projection(t_simu *simu);
void	draw_wall(t_simu *simu);

//raycasting_move.c
void	update_player_state(t_simu *simu);

//render.c 
void	put_pixel_to_image(t_simu *simu, int x, int y, int color);
void	render_wall_column(t_simu *simu, int x);

//render2.c
void	draw_ceiling_floor(t_simu *simu, int x, int *y);
#endif
