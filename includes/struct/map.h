/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:13:01 by praucq            #+#    #+#             */
/*   Updated: 2025/12/10 14:46:36 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAP_H
# define MAP_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../gnl/ft_get_next_line.h"

typedef struct s_map
{
	int		height;
	int		width;
	char	*north;
	char	*east;
	char	*south;
	char	*west;
	char	**map;
	int		*floor;
	int		*roof;
	int		elem_parsed;
	int		start_x;
	int		start_y;
	int		floor_color;
	int		roof_color;
}			t_map;

t_map	*create_empty_map(void);
int		set_roof(t_map **map, char *rgb);
int		set_floor(t_map **map, char *rgb);

#endif
