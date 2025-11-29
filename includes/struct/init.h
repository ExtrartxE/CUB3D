#ifndef INIT_H
# define INIT_H

typedef struct s_simu	t_simu; 
# include "mlx_data.h"

//init_data.c
void	init_simu_state(t_simu *simu);
void	init_data_mlx(t_simu *simu);
void	init_player_state(t_simu *simu);

//mlx_setup.c
int		init_mlx(t_simu *simu);
int		init_mlx_pointers_and_window(t_simu *simu);
void	get_texture_data(t_simu *simu, int index, char *path);

//event.c
void	start_game(t_simu *simu);
int		handle_keys(t_simu *simu);
int		key_press(int keycode, t_simu *simu);
int		key_release(int keycode, t_simu *simu);

#endif