// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   hooks.c                                            :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/12/03 13:26:17 by praucq            #+#    #+#             */
// /*   Updated: 2025/12/03 18:29:02 by praucq           ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

// #include "../includes/main.h"

// /*
// Reset any active moving type.
// Once this function is called, the program forget any current movement.
// */
// static int	normal(int key, t_simu *simu)
// {
// 	(void)key;
// 	simu->dir = 0;
// 	simu->mlx->right = 0;
// 	simu->mlx->left = 0;
// 	simu->mlx->forward = 0;
// 	simu->mlx->back = 0;
// 	simu->mlx->rotate_left = 0;
// 	simu->mlx->rotate_right = 0;
// 	return (0);
// }

// /*
// Activate one of the 6 moving type (4 directions + 2 rotations availabe)
// if the corresponding key is pressed and maintained.
// Also calls close_program1() whenever escape is pressed.

// As of December 3rd, 18h, it only allows for one of the
// 6 moving type to be active at once.
// It automatically invalidate any other pressed keys whenever :
// 	-one more key is pressed. Now recognizing ONLY this key as pressed.
// 	-any key is released. Losing any information about other keys being pressed.
// Could be modified to allow for combined keys being pressed.
// */
// int	change_dir(int key, t_simu *simu)
// {
// 	normal(key, simu);
// 	if (key == XK_a)
// 	{
// 		simu->dir = 3.141592653589793 * 3 / 4;
// 		simu->mlx->left = 1;
// 	}
// 	else if (key == XK_d)
// 	{
// 		simu->dir = 3.141592653589793 / 4;
// 		simu->mlx->right = 1;
// 	}
// 	else if (key == XK_w)
// 		simu->mlx->forward = 1;
// 	else if (key == XK_s)
// 	{
// 		simu->dir = 3.141592653589793 / 2;
// 		simu->mlx->back = 1;
// 	}
// 	else if (key == XK_q)
// 		simu->mlx->rotate_left = 1;
// 	else if (key == XK_e)
// 		simu->mlx->rotate_right = 1;
// 	if (key == XK_Escape)
// 		close_program1(key, simu);
// 	return (0);
// }

// /*
// To be called after mlx is initialized properly and all datas have been loaded.
// Allows for the controls and EVERYTHING until the program exit.

// Still requires adding the graphism management,
// We might still need a intermediate function that will launch moving()
// and then whatever rendering you are doing.
// */
// void	activate_hooks(t_simu *simu)
// {
// 	mlx_loop_hook(simu->mlx->mlx_ptr, moving, simu); // Still missing the rendering function's call, for nowm only the moving is done.
// 	//mlx_hook(simu->mlx->mlx_win, KeyPress, KeyPressMask, close_program1, simu); //Checked in change_dir for now
// 	mlx_hook(simu->mlx->mlx_win, 17, (0L), close_program2, simu); // exit through clicking on cross
// 	mlx_hook(simu->mlx->mlx_win, KeyPress, KeyPressMask, change_dir, simu);
// 	mlx_hook(simu->mlx->mlx_win, KeyRelease, KeyReleaseMask, normal, simu);
// 	mlx_loop(simu->mlx->mlx_ptr);
// }
