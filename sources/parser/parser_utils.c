/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: praucq <praucq@student.s19.be>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 17:08:09 by praucq            #+#    #+#             */
/*   Updated: 2025/12/11 14:31:44 by praucq           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/parser.h"

/*
Returns 1 if the char 'c' is found inside the array 'set'
Returns 0 otherwise
*/
int	ft_belongto(char c, char *set)
{
	size_t	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

/*
Returns 1 if the given char* is composed solely of spaces.
Returns 0 otherwise
*/
int	is_empty(char *str)
{
	int	reader;

	reader = 0;
	while (str[reader] && ft_belongto(str[reader], " \t\v\f\r"))
		reader++;
	if (str[reader] && str[reader] != '\n')
		return (0);
	return (1);
}

/*
Checks if the line fulfill the structure of a map's row
	Contains only :
		- 0 for floors
		- 1 for walls
		- N, E, S or W for the character
		- any spaces except \n for empty space
		- ends with either \n or \0
If it does not, returns -1
If it does, returns 0
*/
int	is_not_map_line(char *line)
{
	int	reader;

	if (!line)
		return (0);
	reader = 0;
	while (line[reader] && ft_belongto(line[reader], " \t\v\f\r01NESO"))
		reader++;
	if (line[reader] && line[reader] != '\n')
		return (-1);
	else
		return (0);
}

/*
Intended to be used in ft_strjoin_and_free.
Allows to obtain a copy of the char array 's' while freeing the original.
*/
char	*ft_strdup_and_free(char *s)
{
	char	*ret;

	ret = ft_strdup(s);
	free(s);
	return (ret);
}

/*
Returns a joined char* of the two arguments.
Also free both arguments if they exist.
*/
char	*ft_strjoin_and_free(char *s1, char *s2)
{
	size_t	ls1;
	size_t	ls2;
	size_t	i;
	char	*str;

	if (!s1 && !s2)
		return (ft_strdup(""));
	if (!s1)
		return (ft_strdup_and_free(s2));
	if (!s2)
		return (ft_strdup_and_free(s1));
	ls1 = ft_strlen(s1);
	ls2 = ft_strlen(s2);
	str = malloc((ls1 + ls2 + 1) * sizeof(char));
	if (!str)
		return (free(s1), free(s2), NULL);
	i = -1;
	while (++i < ls1)
		str[i] = s1[i];
	i = -1;
	while (++i < ls2)
		str[ls1 + i] = s2[i];
	str[ls1 + ls2] = '\0';
	return (free(s1), free(s2), str);
}
