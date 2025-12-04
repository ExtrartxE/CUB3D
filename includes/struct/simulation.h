/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:17:12 by praucq            #+#    #+#             */
/*   Updated: 2025/12/04 21:13:40 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
//# include "../../mlx_linux/mlx_int.h"

# include "../libft/libft.h"
# include "../../mlx_linux/mlx.h"
# include "mlx_data.h"

typedef struct s_map	t_map;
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
}				t_ray;


typedef struct s_data_mlx
{
	void	*mlx_ptr;
	void	*mlx_win;
	void	*img;
	int		*addr;
	int		bit_per_pixel;
	int		line_length;
	int		endian;
	t_img	textures[4];
	int		forward;
	int		back;
	int		left;
	int		right;
	int		rotate_left;
	int		rotate_right;
	int		width;
	int		height;
}	t_data_mlx;

typedef struct s_simu
{
	//Player position and view
	double	dir_x;
	double	dir_y;
	double	movespeed;
	double	rotspeed;

	//pasring and collision
	int			x_calc;		// Coords used for calculations only
	int			y_calc;		//
	double		x_view;	// location of point of view.
	double		y_view;	//
	double		angle;		// Where we look at.	0.0 => north	90.0 => east
	double		dir;		// [0 ; 90 ; 180 ; 270] => [straight ; right ; back ; left]
	int			index_x;		// case where we are before movement.
	int			index_y;		//
	double		plane_x;
	double		plane_y;
	
	double		wall_size;
	double		char_size;
	double		coll_radius;	// Dependant from wall_size (more accurately to cell_size but we expect them to be equal))

	t_map		*map;	// ALL the data obtained for the .cub file
	t_data_mlx	*mlx_data;	// for mlx
	t_ray		ray;
	
}				t_simu;


#endif