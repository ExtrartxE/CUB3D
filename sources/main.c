/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:21:01 by praucq            #+#    #+#             */
/*   Updated: 2025/12/04 21:14:19 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/main.h"
#include "../includes/parser.h"
#include "../includes/printer.h"
#include "../includes/struct/simulation.h"

/*
Simply check if the file given by the path can be opened.
If it can, returns the file descriptor 'fd'
Otherwise, calls error_fd(),
	which will in turn print an error msg and abort the program.
*/
static	int	check_file_path_validity(char *path)
{
	int	pl;
	int	fd;

	pl = ft_strlen(path);
	if (pl < 4 || path[pl - 4] != '.' || path[pl - 3] != 'c'
		|| path[pl - 2] != 'u' || path[pl - 1] != 'b')
		error_msg("Error\nNot a '.cub' file.\n");
	fd = open(path, O_RDONLY);
	if (fd == -1)
		error_fd();
	return (fd);
}

int	main(int ac, char **av)
{
	int		fd;
	t_simu	simu;

	if (ac != 2)
		error_msg("Error\nProgram usage : ./cub3d <filename.cub>\n");
	init_simu_state(&simu);
	fd = check_file_path_validity(av[1]);
	simu.map = texture_and_validity_parser(fd);
	init_data_mlx(&simu);
	init_mlx(&simu);
	init_player_state(&simu);
	start_game(&simu);
	return (0);
}
