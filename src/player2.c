/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 22:34:42 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/30 09:57:55 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	is_wall(char **map, float x, float y)
{
	int	mx;
	int	my;

	mx = (int)(x / TILE_SIZE);
	my = (int)(y / TILE_SIZE);
	if (my < 0 || mx < 0 || mx >= ft_strlen(map[my]))
		return (1);
	return (map[my][mx] == '1');
}

double	get_player_angle(char ch)
{
	if (ch == 'E')
		return (0.0);
	if (ch == 'S')
		return (PI / 2.0);
	if (ch == 'W')
		return (PI);
	if (ch == 'N')
		return (3.0 * PI / 2.0);
	return (0.0);
}

void	set_player_position(t_player *player, int r, int c, char ch)
{
	player->x = c * TILE_SIZE + TILE_SIZE / 2;
	player->y = r * TILE_SIZE + TILE_SIZE / 2;
	player->angle = get_player_angle(ch);
}
