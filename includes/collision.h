/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 15:39:20 by praucq            #+#    #+#             */
/*   Updated: 2025/12/03 15:08:05 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COLLISION_H
# define COLLISION_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include "../libft/libft.h"

# include "struct/simulation.h"

/*	detection.c	*/
void	collision_detection(t_simu *simu);

/*	collision.c	*/
void	collision_simple(t_simu *simu, int region, int ind_x, int ind_y);
void	collision_corner(t_simu *simu, int region, int ind_x, int ind_y);

#endif