/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map copy.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 14:34:26 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 14:53:14 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/struct/map.h"
#include "../../includes/parser.h"

/*
Converts R, G, B components (0-255) into a single ARGB integer color value.
*/
static int	rgb_to_int(int r, int g, int b)
{
	return (0xFF << 24 | r << 16 | g << 8 | b);
}

/*
Initializes an empty map.
If an error occurs during the mallocs, returns NULL.
*/
t_map	*create_empty_map(void)
{
	t_map	*ret;

	ret = (t_map *)ft_calloc(1, sizeof(t_map));
	if (!ret)
		return (NULL);
	ret->floor = (int *)ft_calloc(3, sizeof(int));
	if (!ret->floor)
		return (free(ret), NULL);
	ret->roof = (int *)ft_calloc(3, sizeof(int));
	if (!ret->roof)
		return (free(ret->floor), free(ret), NULL);
	ret->floor[0] = -1;
	ret->roof[0] = -1;
	ret->north = NULL;
	ret->east = NULL;
	ret->south = NULL;
	ret->west = NULL;
	ret->map = NULL;
	ret->height = 0;
	ret->width = 0;
	ret->elem_parsed = 0;
	ret->start_x = -1;
	ret->start_y = -1;
	return (ret);
}

/*
If all 3 values found in rgb[3] are between 0 and 255 :
	Returns 0.
Returns -1 otherwise.
*/
static	int	check_valid_rgb(int *rgb)
{
	if (rgb[0] < 0 || rgb[0] > 255)
		return (-1);
	if (rgb[1] < 0 || rgb[1] > 255)
		return (-1);
	if (rgb[2] < 0 || rgb[2] > 255)
		return (-1);
	return (0);
}

/*
Taking the string "RRR,GGG,BBB" representing a color,
extracts each component and atoi them into t_map->roof[3].

If no problem occured, returns 0.
If a R, G or B value is not between 0 and 255, returns -1.
*/
int	set_roof(t_map **map, char *rgb)
{
	int	i;
	int	reading;

	i = 0;
	reading = 0;
	while (i < 3 && rgb[reading])
	{
		if (!ft_isdigit(rgb[reading]))
			return (-1);
		(*map)->roof[i++] = ft_atoi(&rgb[reading]);
		while (rgb[reading] && rgb[reading] != ',')
			reading++;
		if (rgb[reading] == ',')
			reading++;
		while (rgb[reading] && ft_belongto(rgb[reading], " \t\v\f\r"))
			reading++;
	}
	if (rgb[reading] && !is_empty(&rgb[reading]))
		return (-1);
	if (check_valid_rgb((*map)->roof))
		return (-1);
	(*map)->roof_color = rgb_to_int((*map)->roof[0],
			(*map)->roof[1], (*map)->roof[2]);
	(*map)->elem_parsed++;
	return (0);
}

/*
Taking the string "RRR,GGG,BBB" representing a color,
extracts each component and atoi them into t_map->floor[0-2].

If a R, G or B value is not between 0 and 255, returns -1.
If no problem occured, returns 0.
*/
int	set_floor(t_map **map, char *rgb)
{
	int	i;
	int	reading;

	i = 0;
	reading = 0;
	while (i < 3 && rgb[reading])
	{
		if (!ft_isdigit(rgb[reading]))
			return (-1);
		(*map)->floor[i++] = ft_atoi(&rgb[reading]);
		while (rgb[reading] && rgb[reading] != ',')
			reading++;
		if (rgb[reading] == ',')
			reading++;
		while (rgb[reading] && ft_belongto(rgb[reading], " \t\v\f\r"))
			reading++;
	}
	if (rgb[reading] && !is_empty(&rgb[reading]))
		return (-1);
	if (check_valid_rgb((*map)->floor))
		return (-1);
	(*map)->floor_color = rgb_to_int((*map)->floor[0],
			(*map)->floor[1], (*map)->floor[2]);
	(*map)->elem_parsed++;
	return (0);
}
