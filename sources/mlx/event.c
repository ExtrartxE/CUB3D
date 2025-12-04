/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 18:26:25 by paboute           #+#    #+#             */
/*   Updated: 2025/12/04 19:00:08 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/simulation.h"
#include "../../includes/struct/mlx_data.h"

static void	update_player_state(t_simu *simu)
{

}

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
	update_player_state(simu);
	// 2. Raycasting (à coder)
	// raycasting_render(simu); 
	mlx_put_image_to_window(simu->mlx_data->mlx_ptr, simu->mlx_data->mlx_win, 
							simu->mlx_data->img, 0, 0);              
	return (0);
}

/*
Sets up all hooks and starts the MLX game loop.
*/
void	start_game(t_simu *simu)
{
	mlx_hook(simu->mlx_data->mlx_win, 17, 0, close_window_hook, simu);
	mlx_hook(simu->mlx_data->mlx_win, 2, 1L << 0, key_press, simu);
	mlx_hook(simu->mlx_data->mlx_win, 3, 1L << 1, key_release, simu);
	mlx_loop_hook(simu->mlx_data->mlx_ptr, handle_keys, simu);
	mlx_loop(simu->mlx_data->mlx_ptr);
}
