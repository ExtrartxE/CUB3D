# include "../../includes/struct/simulation.h"

void	start_game(t_simu *simu)
{
	mlx_hook(simu->mlx_data->mlx_win, 17, 0, close_window_hook, simu);
	mlx_hook(simu->mlx_data->mlx_win, 2, 1L<<0, key_press, simu);
	mlx_hook(simu->mlx_data->mlx_win, 3, 1L<<1, key_release, simu);
	mlx_loop_hook(simu->mlx_data->mlx_ptr, handle_keys, simu);
	mlx_loop(simu->mlx_data->mlx_ptr);
}
