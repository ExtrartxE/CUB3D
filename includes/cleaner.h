/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleaner.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 18:43:49 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 14:58:54 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLEANER_H
# define CLEANER_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../libft/libft.h"
# include "../gnl/ft_get_next_line.h"

# include "struct/map.h"
# include "struct/simulation.h"

/*	cleaner.c	*/
void	map_cleaner(t_map **map);
void	clean_gnl(int fd);
void	try_free(void *stuff);
void	free_split(char **table);

#endif
