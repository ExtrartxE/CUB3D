/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:17:12 by praucq            #+#    #+#             */
/*   Updated: 2025/12/03 13:48:21 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIMULATION_H
# define SIMULATION_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../../mlx_linux/mlx_int.h"

# include "../libft/libft.h"

# include "map.h"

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
	double		x_calc;
	double		y_calc;
	double		x_view;
	double		y_view;
	double		angle;
	double		dir;
	int			index_x;
	int			index_y;
	t_map		*map;
	double		wall_size;
	double		char_size;
	double		coll_radius;
	t_data_mlx	*mlx;
}				t_simu;


#endif