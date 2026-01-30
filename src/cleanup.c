/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/12 11:47:29 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/19 21:44:34 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	free_mlx_resources(t_data *data)
{
	int	i;

	if (!data)
		return ;
	if (!data->mlx)
		return ;
	if (data->img)
		mlx_destroy_image(data->mlx, data->img);
	i = 0;
	while (i < 4)
	{
		if (data->textures[i].img)
			mlx_destroy_image(data->mlx, data->textures[i].img);
		i++;
	}
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	if (data->mlx)
	{
		mlx_destroy_display(data->mlx);
		free(data->mlx);
		data->mlx = NULL;
	}
}

void	cleanup_and_exit(t_data *data, int code)
{
	if (!data)
		exit(code);
	free_mlx_resources(data);
	if (data->map)
	{
		if (data->map->map)
			free_map(data->map->map);
		free(data->map->north_texture);
		free(data->map->south_texture);
		free(data->map->east_texture);
		free(data->map->west_texture);
		free(data->map);
	}
	free(data->player);
	free(data->ray);
	free(data->wall);
	free(data->tex);
	exit(code);
}

int	handle_close(t_data *data)
{
	cleanup_and_exit(data, 0);
	return (0);
}
