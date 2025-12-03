/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:01:36 by praucq            #+#    #+#             */
/*   Updated: 2025/12/03 18:13:56 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/main.h"

/*
Since we can not use % between two double values, I made this simple function.
*/
double	modulo(double a, double b)
{
	while (a < 0)
		a += b;
	while (a >= b)
		a -= b;
	return (a);
}
