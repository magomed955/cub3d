/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 21:59:50 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/27 19:33:39 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	load_textures(t_data *data)
{
	const char	*paths[4];
	int			i;

	paths[0] = data->map->north_texture;
	paths[1] = data->map->south_texture;
	paths[2] = data->map->east_texture;
	paths[3] = data->map->west_texture;
	i = 0;
	while (i < 4)
	{
		check_texture_file(data, paths[i]);
		load_single_texture(data, i, paths[i]);
		i++;
	}
}

static void	draw_ceiling_and_wall(t_data *data, int col, t_texture *tex)
{
	int	y;
	int	ceil_end;
	int	floor_start;
	int	t_y;
	int	pixel;

	y = 0;
	ceil_end = HEIGHT / 2 - data->wall->wall_height / 2;
	floor_start = ceil_end + data->wall->wall_height;
	while (y < ceil_end && y < HEIGHT)
		get_texture_pixel_from(data, col, y++, data->ceiling_color);
	while (y < floor_start && y < HEIGHT)
	{
		t_y = 0;
		if (data->wall->wall_height > 0)
			t_y = (y - ceil_end) * TILE_SIZE / data->wall->wall_height;
		if (t_y < 0)
			t_y = 0;
		if (t_y >= TILE_SIZE)
			t_y = TILE_SIZE - 1;
		pixel = get_color(tex, data->wall->tex_x, t_y);
		get_texture_pixel_from(data, col, y++, pixel);
	}
}

static void	draw_floor(t_data *data, int col)
{
	int	y;

	y = (HEIGHT / 2 - data->wall->wall_height / 2) + data->wall->wall_height;
	while (y < HEIGHT)
		get_texture_pixel_from(data, col, y++, data->floor_color);
}

void	draw_wall(t_data *data, int col, t_texture *tex)
{
	draw_ceiling_and_wall(data, col, tex);
	draw_floor(data, col);
}
