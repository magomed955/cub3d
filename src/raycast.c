/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 13:24:49 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/29 14:57:15 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

static void	init_ray_y(t_data *data, int grid_y, float player_pos_y)
{
	if (data->ray->ray_dir_y < 0)
	{
		data->ray->step_y = -1;
		data->ray->side_dist_y = (player_pos_y - grid_y)
			* data->ray->delta_dist_y;
	}
	else
	{
		data->ray->step_y = 1;
		data->ray->side_dist_y = (grid_y + 1.0 - player_pos_y)
			* data->ray->delta_dist_y;
	}
}

static void	init_ray(t_data *data, int grid_x, int grid_y)
{
	float	player_pos_x;
	float	player_pos_y;

	player_pos_x = data->player->x / TILE_SIZE;
	player_pos_y = data->player->y / TILE_SIZE;
	init_ray_x(data, grid_x, player_pos_x);
	init_ray_y(data, grid_y, player_pos_y);
}

static float	calc_horizontal_hit(t_data *data, int grid_y, t_texture *tex,
		float *dist)
{
	float	inter;

	if (data->ray->ray_dir_y > 0)
		*tex = data->textures[SOUTH];
	else
		*tex = data->textures[NORTH];
	*dist = (grid_y - data->player->y / TILE_SIZE + (1 - data->ray->step_y) / 2)
		/ data->ray->ray_dir_y;
	inter = data->player->x / TILE_SIZE + (*dist * data->ray->ray_dir_x);
	return (inter);
}

static void	calc_wall_internal(t_data *data, int grid_x, int grid_y,
		int pixel_col)
{
	t_texture	selected_texture;
	float		intersection;
	float		distance;

	if (data->ray->side == 0)
		intersection = calc_vertical_hit(data, grid_x, &selected_texture,
				&distance);
	else
		intersection = calc_horizontal_hit(data, grid_y, &selected_texture,
				&distance);
	calc_tex_x(data, intersection);
	calc_wall_height(data, distance);
	draw_wall(data, pixel_col, &selected_texture);
}

void	raycast(t_data *data)
{
	int		column_index;
	float	initial_angle;
	float	angle_increment;
	int		current_grid_x;
	int		current_grid_y;

	column_index = 0;
	initial_angle = data->player->angle - (FOV / 2);
	angle_increment = FOV / WIDTH;
	data->ray->proj_plane = WIDTH / (2.0 * tan(FOV / 2));
	while (column_index < WIDTH)
	{
		current_grid_x = (int)(data->player->x / TILE_SIZE);
		current_grid_y = (int)(data->player->y / TILE_SIZE);
		data->ray->ray_angle = initial_angle + column_index * angle_increment;
		data->ray->ray_dir_x = cos(data->ray->ray_angle);
		data->ray->ray_dir_y = sin(data->ray->ray_angle);
		data->ray->delta_dist_x = fabs(1 / data->ray->ray_dir_x);
		data->ray->delta_dist_y = fabs(1 / data->ray->ray_dir_y);
		init_ray(data, current_grid_x, current_grid_y);
		cast_ray_loop(data, &current_grid_x, &current_grid_y);
		calc_wall_internal(data, current_grid_x, current_grid_y, column_index);
		column_index++;
	}
}
