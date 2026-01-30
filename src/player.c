/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 22:38:35 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/27 19:30:33 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	place_player_from_map(t_player *player, char **map)
{
	int		r;
	int		c;
	char	ch;

	if (!player || !map)
		return ;
	r = 0;
	while (map[r])
	{
		c = 0;
		while (map[r][c])
		{
			ch = map[r][c];
			if (ch == 'N' || ch == 'S' || ch == 'E' || ch == 'W')
			{
				set_player_position(player, r, c, ch);
				map[r][c] = '0';
				return ;
			}
			c++;
		}
		r++;
	}
}

static void	update_angle(t_player *player)
{
	float	angle_speed;

	angle_speed = 0.03;
	if (player->left_rotate)
		player->angle -= angle_speed;
	if (player->right_rotate)
		player->angle += angle_speed;
	if (player->angle > 2 * PI)
		player->angle = 0;
	if (player->angle < 0)
		player->angle = 2 * PI;
}

static void	move_forward_backward(t_data *data, float cos_a, float sin_a)
{
	float	new_x;
	float	new_y;

	if (data->player->up)
	{
		new_x = data->player->x + cos_a * SPEED;
		new_y = data->player->y + sin_a * SPEED;
	}
	else if (data->player->down)
	{
		new_x = data->player->x - cos_a * SPEED;
		new_y = data->player->y - sin_a * SPEED;
	}
	else
		return ;
	if (!is_wall(data->map->map, new_x, data->player->y))
		data->player->x = new_x;
	if (!is_wall(data->map->map, data->player->x, new_y))
		data->player->y = new_y;
}

static void	move_left_right(t_data *data, float cos_a, float sin_a)
{
	float	new_x;
	float	new_y;

	if (data->player->left)
	{
		new_x = data->player->x + sin_a * SPEED;
		new_y = data->player->y - cos_a * SPEED;
	}
	else if (data->player->right)
	{
		new_x = data->player->x - sin_a * SPEED;
		new_y = data->player->y + cos_a * SPEED;
	}
	else
		return ;
	if (!is_wall(data->map->map, new_x, data->player->y))
		data->player->x = new_x;
	if (!is_wall(data->map->map, data->player->x, new_y))
		data->player->y = new_y;
}

void	move(t_data *data)
{
	float	cos_angle;
	float	sin_angle;

	update_angle(data->player);
	cos_angle = cos(data->player->angle);
	sin_angle = sin(data->player->angle);
	move_forward_backward(data, cos_angle, sin_angle);
	move_left_right(data, cos_angle, sin_angle);
}
