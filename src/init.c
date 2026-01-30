/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmutsulk <mmutsulk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 13:55:55 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/08 13:58:15 by mmutsulk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	init_map(t_data *data)
{
	data->map = malloc(sizeof(t_map));
	if (!data->map)
		return ;
	data->map->map = NULL;
	data->map->north_texture = NULL;
	data->map->south_texture = NULL;
	data->map->east_texture = NULL;
	data->map->west_texture = NULL;
}

void	init_textures(t_data *data)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		data->textures[i].img = NULL;
		data->textures[i].addr = NULL;
		data->textures[i].width = 0;
		data->textures[i].height = 0;
		data->textures[i].bpp = 0;
		data->textures[i].line_len = 0;
		data->textures[i].endian = 0;
		i++;
	}
}

void	init_structs(t_data *data)
{
	data->player = malloc(sizeof(t_player));
	init_player(data->player);
	if (!data->map)
		init_map(data);
	init_textures(data);
	data->ray = malloc(sizeof(t_ray));
	data->wall = malloc(sizeof(t_wall));
}

void	init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return ;
	data->win = mlx_new_window(data->mlx, WIDTH, HEIGHT, "cub3d");
	if (!data->win)
		return ;
	data->img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
	if (!data->img)
		return ;
	data->tex = malloc(sizeof(t_texture_img));
	if (!data->tex)
		return ;
	data->tex->texture = data->img;
	data->tex->addr = mlx_get_data_addr(data->img, &data->tex->bpp,
			&data->tex->line_len, &data->tex->endian);
	mlx_put_image_to_window(data->mlx, data->win, data->img, 0, 0);
}
