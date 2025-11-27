/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:49:41 by praucq            #+#    #+#             */
/*   Updated: 2025/11/05 16:04:12 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/error.h"
#include "../../includes/parser.h"
#include "../../includes/cleaner.h"

/*
Writes the given input into the error field and abort the program.
*/
void	error_msg(char *str)
{
	int	l;

	l = ft_strlen(str);
	write(2, str, l);
	exit(EXIT_FAILURE);
}

/*
To call if the initial file can not be accessed and/or opened.
Raises an error and abort the program.
*/
void	error_fd(void)
{
	ft_putstr_fd("Error\nFailed to open the file.\n", 2);
	error_msg("Please, verify existence and permissions.\n");
}

/*
Simple error raiser, cleaner launcher and program aborter
*/
void	error_map_corrupted(t_map **map, char *line, char *big, int fd)
{
	int	reader;

	map_cleaner(map);
	if (big)
		free(big);
	clean_gnl(fd);
	ft_putstr_fd("Error\nThe map parsing has started but one line does not", 2);
	ft_putstr_fd(" respect the map's allowed components.\n", 2);
	ft_putstr_fd("The problematic line is : ", 2);
	ft_putstr_fd(line, 2);
	if (line[ft_strlen(line) - 1] != '\n')
		ft_putchar_fd('\n', 2);
	reader = 0;
	while (line[reader] && ft_belongto(line[reader], "01NESW \t\v\f\r"))
		reader++;
	ft_putstr_fd("The unknown character found is : ", 2);
	write(2, &line[reader], 1);
	ft_putstr_fd("\n", 2);
	free(line);
	exit(EXIT_FAILURE);
}
