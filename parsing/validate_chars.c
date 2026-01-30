/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_chars.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 15:52:04 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/29 15:51:02 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	is_allowed_char(char c)
{
	if (c == '0' || c == '1' || c == 'N' || c == 'S' || c == 'E' || c == 'W'
		|| c == ' ' || c == '\t')
		return (1);
	return (0);
}

static void	set_invalid_pos(t_invalid_pos *invalid_pos, int r, int c, char ch)
{
	if (!invalid_pos)
		return ;
	invalid_pos->row = r;
	invalid_pos->col = c;
	invalid_pos->ch = ch;
}

int	validate_map_chars(char **map, t_invalid_pos *invalid_pos)
{
	int	r;
	int	c;

	if (!map)
		return (0);
	r = 0;
	while (map[r])
	{
		c = 0;
		while (map[r][c])
		{
			if (!is_allowed_char(map[r][c]))
			{
				set_invalid_pos(invalid_pos, r, c, map[r][c]);
				return (0);
			}
			c++;
		}
		r++;
	}
	return (1);
}

void	free_map_state(t_map_state *state)
{
	size_t	i;

	if (!state || !state->lines)
		return ;
	i = 0;
	while (i < state->size)
	{
		free(state->lines[i]);
		i++;
	}
	free(state->lines);
}

int	count_players(char **map)
{
	int		r;
	int		c;
	int		count;
	char	ch;

	if (!map)
		return (0);
	r = 0;
	count = 0;
	while (map[r])
	{
		c = 0;
		while (map[r][c])
		{
			ch = map[r][c];
			if (ch == 'N' || ch == 'S' || ch == 'E' || ch == 'W')
				count++;
			c++;
		}
		r++;
	}
	return (count);
}
