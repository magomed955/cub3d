/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 22:34:25 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/27 19:34:59 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	cast_ray_loop(t_data *data, int *grid_x, int *grid_y)
{
	int	hit_wall;

	hit_wall = 0;
	while (!hit_wall)
	{
		if (data->ray->side_dist_x < data->ray->side_dist_y)
		{
			data->ray->side_dist_x += data->ray->delta_dist_x;
			*grid_x += data->ray->step_x;
			data->ray->side = 0;
		}
		else
		{
			data->ray->side_dist_y += data->ray->delta_dist_y;
			*grid_y += data->ray->step_y;
			data->ray->side = 1;
		}
		if (data->map->map[*grid_y][*grid_x] == '1')
			hit_wall = 1;
	}
}

float	calc_vertical_hit(t_data *data, int grid_x, t_texture *tex,
	float *dist)
{
	float	inter;

	if (data->ray->ray_dir_x > 0)
		*tex = data->textures[EAST];
	else
		*tex = data->textures[WEST];
	*dist = (grid_x - data->player->x / TILE_SIZE + (1 - data->ray->step_x) / 2)
		/ data->ray->ray_dir_x;
	inter = data->player->y / TILE_SIZE + (*dist * data->ray->ray_dir_y);
	return (inter);
}

void	calc_tex_x(t_data *data, float inter)
{
	inter -= floor(inter);
	data->wall->tex_x = (int)(inter * (float)TILE_SIZE);
	if (data->ray->side == 0 && data->ray->ray_dir_x > 0)
		data->wall->tex_x = TILE_SIZE - data->wall->tex_x - 1;
	if (data->ray->side == 1 && data->ray->ray_dir_y < 0)
		data->wall->tex_x = TILE_SIZE - data->wall->tex_x - 1;
}

void	calc_wall_height(t_data *data, float dist)
{
	float	corrected;

	dist *= TILE_SIZE;
	corrected = dist * cos(data->ray->ray_angle - data->player->angle);
	data->wall->wall_height = (TILE_SIZE / corrected) * (WIDTH / 2);
}

void	init_ray_x(t_data *data, int grid_x, float player_pos_x)
{
	if (data->ray->ray_dir_x < 0)
	{
		data->ray->step_x = -1;
		data->ray->side_dist_x = (player_pos_x - grid_x)
			* data->ray->delta_dist_x;
	}
	else
	{
		data->ray->step_x = 1;
		data->ray->side_dist_x = (grid_x + 1.0 - player_pos_x)
			* data->ray->delta_dist_x;
	}
}
