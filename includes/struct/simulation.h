/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:17:12 by praucq            #+#    #+#             */
/*   Updated: 2025/11/29 18:14:27 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../../mlx_linux/mlx.h"
# include "mlx_data.h"
# include "map.h"
# include "init.h"

typedef struct s_simu
{
	int			x_calc;		// Coords used for calculations only
	int			y_calc;		//
	double		x_view;	// location of point of view.
	double		y_view;	//
	double		angle;		// Where we look at.	0.0 => north	90.0 => east
	double		dir;		// [0 ; 90 ; 180 ; 270] => [straight ; right ; back ; left]
	int			index_x;		// case where we are before movement.
	int			index_y;		//
	t_map		*map;	// ALL the data obtained for the .cub file
	double		wall_size;
	double		char_size;
	double		coll_radius;	// Dependant from wall_size (more accurately to cell_size but we expect them to be equal))
	t_data_mlx	*mlx_data;	// for mlx
}				t_simu;

#endif