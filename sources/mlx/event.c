/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 18:26:25 by paboute           #+#    #+#             */
/*   Updated: 2025/12/10 16:18:33 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/simulation.h"
#include "../../includes/struct/mlx_data.h"
#include "../../includes/struct/raycasting.h"
#include "../../includes/printer.h"

/*
Closes the window and cleans all allocated resources.
*/
int	close_window_hook(t_simu *simu)
{
	clean_all(simu);
	exit(EXIT_SUCCESS);
	return (0);
}

/*
Main loop handler for updating player position and rendering.
*/
int	handle_keys(t_simu *simu)
{
	int	x;

	update_player_state(simu);
	print_simu_data(simu);
	x = 0;
	while (x < simu->mlx_data->width)
	{
		raycasting_init_step(simu, x);
		calculate_step_and_sidedist(simu);
		perform_dda(simu);
		calculate_projection(simu);
		render_wall_column(simu, x);
		x++;
	}
	mlx_put_image_to_window(simu->mlx_data->mlx_ptr,
		simu->mlx_data->mlx_win, simu->mlx_data->img, 0, 0);
	return (0);
}

/*
Sets up all hooks and starts the MLX game loop.
*/
void	start_game(t_simu *simu)
{
	printf("\033[2J");
	mlx_hook(simu->mlx_data->mlx_win, 17, 0, close_window_hook, simu);
	mlx_hook(simu->mlx_data->mlx_win, 2, 1L << 0, key_press, simu);
	mlx_hook(simu->mlx_data->mlx_win, 3, 1L << 1, key_release, simu);
	mlx_loop_hook(simu->mlx_data->mlx_ptr, handle_keys, simu);
	mlx_loop(simu->mlx_data->mlx_ptr);
}
