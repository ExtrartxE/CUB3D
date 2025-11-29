/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_data.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 14:23:01 by paboute           #+#    #+#             */
/*   Updated: 2025/11/29 18:20:52 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MLX_DATA_H
# define MLX_DATA_H

typedef struct s_simu	t_simu;

# include "../error.h"

# define MAX_W 1440
# define MAX_H 900
# define MIN_W 640
# define MIN_H 480

typedef struct s_img
{
    void    *img;
    int     *addr;
    int     width;
    int     height;
    int     bits_per_pixel;
    int     line_length;
    int     endian;
}   t_img;

typedef struct s_data_mlx
{
	void	*mlx_ptr;
	void	*mlx_win;
	void	*img;
	int		*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	//for 4 textures (NO, SO, EA, WE)
	t_img   textures[4];
	//flag for movement control
	int		forward;
	int		back;
	int		left;
	int		right;
	int		rotate_left;
	int		rotate_right;
	//windows dimensions
	int		width;
	int		height;
}	t_data_mlx;

//mlx_utils.c
void	clean_all(t_simu *simu);
void	mlx_data_cleaner(t_data_mlx **mlx_data);
void	ft_mlx_error_clean(t_simu *simu, char *msg);
int		close_window_hook(t_simu *simu);
#endif