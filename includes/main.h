/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 13:29:36 by praucq            #+#    #+#             */
/*   Updated: 2025/12/10 15:10:04 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# include <fcntl.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <math.h>

# include "../mlx_linux/mlx.h"
//# include "../mlx_linux/mlx_int.h"

# include "../libft/libft.h"
# include "../gnl/ft_get_next_line.h"

# include "struct/map.h"
# include "struct/simulation.h"
# include "struct/mlx_data.h"
# include "parser.h"

# include "hooks.h"
# include "walking.h"
# include "collision.h"

# include "utils.h"
# include "printer.h"

# include "error.h"
# include "cleaner.h"

# define ROT_SPD 0.00390625
# define MOV_SPD 1.0
# define PI 3.141592653589793

#endif
