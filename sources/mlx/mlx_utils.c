/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 18:01:46 by paboute           #+#    #+#             */
/*   Updated: 2025/12/11 14:48:31 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cleaner.h"
#include "../../includes/struct/simulation.h"
#include "../../includes/struct/mlx_data.h"

void	mlx_data_cleaner(t_data_mlx **mlx_data)
{
	int	i;

	if (!mlx_data || !*mlx_data || !(*mlx_data)->mlx_ptr)
		return ;
	i = -1;
	while (++i < 4)
	{
		if ((*mlx_data)->textures[i].img)
			mlx_destroy_image((*mlx_data)->mlx_ptr,
				(*mlx_data)->textures[i].img);
	}
	if ((*mlx_data)->img)
		mlx_destroy_image((*mlx_data)->mlx_ptr, (*mlx_data)->img);
	if ((*mlx_data)->mlx_win)
	{
		mlx_clear_window((*mlx_data)->mlx_ptr, (*mlx_data)->mlx_win);
		mlx_destroy_window((*mlx_data)->mlx_ptr, (*mlx_data)->mlx_win);
	}
	mlx_destroy_display((*mlx_data)->mlx_ptr);
	free((*mlx_data)->mlx_ptr);
	free(*mlx_data);
	*mlx_data = NULL;
}

/*
Global cleaning function. Calls all necessary sub-cleaners for MLX and map data.
*/
void	clean_all(t_simu *simu)
{
	if (!simu)
		return ;
	if (simu->mlx_data)
		mlx_data_cleaner(&simu->mlx_data);
	if (simu->map)
		map_cleaner(&simu->map);
}

/*
Handles errors by cleaning all allocated memory and exiting the program.
*/
void	ft_mlx_error_clean(t_simu *simu, char *msg)
{
	clean_all(simu);
	ft_putstr_fd(msg, 2);
	exit(EXIT_FAILURE);
}
