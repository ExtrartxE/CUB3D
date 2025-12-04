/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_data.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 14:23:01 by paboute           #+#    #+#             */
/*   Updated: 2025/12/04 19:11:30 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MLX_DATA_H
# define MLX_DATA_H

typedef struct s_simu	t_simu;

# include "../error.h"
# include <math.h>

# define MAX_W 1440
# define MAX_H 900
# define MIN_W 640
# define MIN_H 480

# define KEY_ESC	65307
# define KEY_W		119
# define KEY_S		115
# define KEY_D		100
# define KEY_A		97
# define KEY_LEFT	65361
# define KEY_RIGHT	65363

typedef struct s_img
{
	void	*img;
	int		*addr;
	int		width;
	int		height;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_img;

typedef struct s_data_mlx
{
	void	*mlx_ptr;
	void	*mlx_win;
	void	*img;
	int		*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;

	/* Textures NO, SO, EA, WE */
	t_img	textures[4];

	/* Movement flags */
	int		forward;
	int		back;
	int		left;
	int		right;
	int		rotate_left;
	int		rotate_right;

	/* Window dimensions */
	int		width;
	int		height;
}	t_data_mlx;

/* mlx_utils.c */
void	clean_all(t_simu *simu);
void	mlx_data_cleaner(t_data_mlx **mlx_data);
void	ft_mlx_error_clean(t_simu *simu, char *msg);
int		close_window_hook(t_simu *simu);

/* init_states.c */
//void	update_player_state(t_simu *simu);
void	init_data_mlx(t_simu *simu);
void	init_simu_state(t_simu *simu);
void	init_player_state(t_simu *simu);

/* keys.c*/
int		key_press(int keycode, t_simu *simu);
int		key_release(int keycode, t_simu *simu);

//mlx_setup.c
int		init_mlx(t_simu *simu);
int		init_mlx_pointers_and_window(t_simu *simu);
void	get_texture_data(t_simu *simu, int index, char *path);

//event.c
void	start_game(t_simu *simu);
int		handle_keys(t_simu *simu);
int		key_press(int keycode, t_simu *simu);
int		key_release(int keycode, t_simu *simu);
int		close_window_hook(t_simu *simu);

#endif
