/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:17:12 by praucq            #+#    #+#             */
/*   Updated: 2025/12/10 14:48:12 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <sys/time.h>

# include "../../mlx_linux/mlx.h"
# include "../libft/libft.h"
# include "mlx_data.h"

# ifndef PI
#  define PI 3.141592653589793
# endif

typedef struct s_map		t_map;
typedef struct s_data_mlx	t_data_mlx;

typedef struct s_ray
{
	double	camera_x;
	double	raydir_x;
	double	raydir_y;
	int		map_x;
	int		map_y;
	double	sidedist_x;
	double	sidedist_y;
	double	deltadist_x;
	double	deltadist_y;
	double	perpwalldist;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
	int		line_height;
	int		draw_start;
	int		draw_end;
	int		x;
}			t_ray;

typedef struct s_simu
{
	double		dir_x;
	double		dir_y;
	double		movespeed;
	double		rotspeed;
	double		x_calc;
	double		y_calc;
	double		x_view;
	double		y_view;
	double		angle;
	double		dir;
	int			index_x;
	int			index_y;
	double		plane_x;
	double		plane_y;
	double		wall_size;
	double		char_size;
	double		coll_radius;
	t_map		*map;
	t_data_mlx	*mlx_data;
	t_ray		ray;
}			t_simu;

#endif
