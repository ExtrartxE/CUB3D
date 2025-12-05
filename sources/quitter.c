// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   quitter.c                                          :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/03 13:28:45 by praucq            #+#    #+#             */
// /*   Updated: 2025/12/03 18:15:55 by praucq           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "../includes/main.h"

// /* void	freesimu(t_simu *simu)
// {
// 	if (!simu)
// 		return ;
// 	try_free()
// } */

// /*
// Main cleaning function when closing the window.
// As of December 3rd, 18h, still incomplete since it does not clean the image.
// */
// int	close_program2(t_simu *simu)
// {
// 	mlx_clear_window(simu->mlx->mlx_ptr, simu->mlx->mlx_win);
// 	mlx_destroy_image(simu->mlx->mlx_ptr, simu->mlx->img);
// 	mlx_destroy_window(simu->mlx->mlx_ptr, simu->mlx->mlx_win);
// 	mlx_destroy_display(simu->mlx->mlx_ptr);
// 	free(simu->mlx->mlx_ptr);
// 	//freeimg(&simu->mlx->img); // Haven't checked if accurate yet.
// 	map_cleaner(&simu->map);
// 	free(simu);
// 	exit(0);
// 	return (0);
// }

// int	close_program1(int keycode, t_simu *simu)
// {
// 	if (keycode == XK_Escape)
// 	{
// 		close_program2(simu);
// 	}
// 	return (0);
// }
