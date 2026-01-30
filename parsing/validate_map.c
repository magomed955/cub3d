/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 11:47:07 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/28 17:31:50 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

char	get_map_char(char **map, int r, int c)
{
	if (!map || r < 0 || !map[r])
		return (' ');
	if (c < 0 || c >= (int)ft_strlen(map[r]))
		return (' ');
	return (map[r][c]);
}

int	is_cell_enclosed(char **map, int r, int c)
{
	int	x;
	int	y;

	y = r - 1;
	while (y <= r + 1)
	{
		x = c - 1;
		while (x <= c + 1)
		{
			if (get_map_char(map, y, x) == ' ')
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}

int	is_player_or_zero(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

int	is_map_enclosed(char **map)
{
	int	r;
	int	c;

	if (!map || !map[0])
		return (0);
	r = 0;
	while (map[r])
	{
		c = 0;
		while (map[r][c])
		{
			if (is_player_or_zero(map[r][c]) && !is_cell_enclosed(map, r, c))
				return (0);
			c++;
		}
		r++;
	}
	return (1);
}

int	is_valid_header_line(char *line)
{
	trim_whitespace(line);
	if (line[0] == '\0')
		return (1);
	if (!ft_strncmp(line, "NO ", 3)
		|| !ft_strncmp(line, "SO ", 3)
		|| !ft_strncmp(line, "WE ", 3)
		|| !ft_strncmp(line, "EA ", 3)
		|| !ft_strncmp(line, "F ", 2)
		|| !ft_strncmp(line, "C ", 2))
		return (1);
	return (0);
}
