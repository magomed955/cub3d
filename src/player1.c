/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 22:37:23 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/28 01:26:24 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	init_player(t_player *player)
{
	player->x = 0;
	player->y = 0;
	player->angle = 0;
	player->up = 0;
	player->down = 0;
	player->right = 0;
	player->left = 0;
	player->right_rotate = 0;
	player->left_rotate = 0;
}

int	handle_key_press(int keycode, t_data *data)
{
	if (keycode == ESC)
		cleanup_and_exit(data, 0);
	handle_movement_keys(keycode, data);
	handle_rotation_keys(keycode, data);
	return (0);
}

int	handle_key_release(int keycode, t_data *data)
{
	if (keycode == W)
		data->player->up = 0;
	if (keycode == S)
		data->player->down = 0;
	if (keycode == A)
		data->player->left = 0;
	if (keycode == D)
		data->player->right = 0;
	if (keycode == RIGHT_ARROW)
		data->player->right_rotate = 0;
	if (keycode == LEFT_ARROW)
		data->player->left_rotate = 0;
	return (0);
}

void	handle_movement_keys(int keycode, t_data *data)
{
	if (keycode == W)
		data->player->up = 1;
	else if (keycode == S)
		data->player->down = 1;
	else if (keycode == A)
		data->player->left = 1;
	else if (keycode == D)
		data->player->right = 1;
}

void	handle_rotation_keys(int keycode, t_data *data)
{
	if (keycode == RIGHT_ARROW)
		data->player->right_rotate = 1;
	else if (keycode == LEFT_ARROW)
		data->player->left_rotate = 1;
}
