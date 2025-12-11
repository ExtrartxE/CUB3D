/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:15:00 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 14:30:53 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/printer.h"

/*
Print most of the information contained in the structure
	*t_map given as argument.
*/
void	print_map_data(t_map *map)
{
	int	y;
	int	x;

	if (!map)
		return ;
	printf("\nThe following walls' textures paths were extracted :\nNorth : ");
	printf("%s\nEast  : %s\nSouth : %s\nWe", map->north, map->east, map->south);
	printf("st  : %s\n\nThe following RGB were extracted :\nRoof ", map->west);
	printf("  : %i,%i,%i\nGround : ", map->roof[0], map->roof[1], map->roof[2]);
	printf("%i,%i,%i\n\nThe foll", map->floor[0], map->floor[1], map->floor[2]);
	printf("owing map data were extracted :\nWidth = %i\nHeigth =", map->width);
	printf(" %i\nStart = [%i,%i]\n\n", map->height, map->start_x, map->start_y);
	printf("The following map was extracted :\n\n");
	y = map->height;
	while (--y >= 0 && map->map && map->map[y])
	{
		x = -1;
		while (++x < map->width)
			printf("%c", map->map[x][y]);
		printf("\n");
	}
}

void	print_key_infos(t_simu *simu)
{
	printf("\t\tW : %d\n", simu->mlx_data->forward);
	printf("\tA : %d", simu->mlx_data->left);
	printf("\tS : %d", simu->mlx_data->back);
	printf("\tD : %d\n", simu->mlx_data->right);
	printf("\t\brL : %d", simu->mlx_data->rotate_left);
	printf("\t\t\brR : %d\n\n", simu->mlx_data->rotate_right);
}

void	print_location_infos(t_simu *simu)
{
	printf("\t    x\t: %f          \n", simu->x_view);
	printf("\t    y\t: %f          ", simu->y_view);
	printf("\n\t  angle\t: %f\n\n", simu->angle);
}

void	print_simu_data(t_simu *simu)
{
	if (!simu)
		return ;
	printf("\033[%d;%dH", 5, 0);
	print_key_infos(simu);
	print_location_infos(simu);
}
