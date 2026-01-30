/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 22:34:11 by mubersan          #+#    #+#             */
/*   Updated: 2026/01/19 22:37:02 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

void	get_texture_pixel_from(t_data *data, int x, int y, int color)
{
	int	pixel;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	pixel = y * data->tex->line_len + x * data->tex->bpp / 8;
	data->tex->addr[pixel] = color & 0xFF;
	data->tex->addr[pixel + 1] = (color >> 8) & 0xFF;
	data->tex->addr[pixel + 2] = (color >> 16) & 0xFF;
}

void	clear_draw(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			get_texture_pixel_from(data, x, y, 0x000000);
			x++;
		}
		y++;
	}
}

int	get_color(t_texture *tex, int x, int y)
{
	char	*pixel_ptr;
	int		final_color;

	if (x < 0 || x >= tex->width || y < 0 || y >= tex->height)
		return (0x000000);
	pixel_ptr = tex->addr + (y * tex->line_len + x * (tex->bpp / 8));
	final_color = *(unsigned int *)pixel_ptr;
	return (final_color);
}

void	check_texture_file(t_data *data, const char *path)
{
	int	fd;

	if (!path)
	{
		printf("Error: Texture file NULL not found or invalid.\n");
		cleanup_and_exit(data, 1);
	}
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		printf("Error: Texture file %s not found or invalid.\n", path);
		cleanup_and_exit(data, 1);
	}
	close(fd);
}

void	load_single_texture(t_data *data, int i, const char *path)
{
	data->textures[i].img = mlx_xpm_file_to_image(data->mlx,
			(char *)path,
			&data->textures[i].width,
			&data->textures[i].height);
	if (!data->textures[i].img)
	{
		printf("Error: Failed to load texture %s.\n", path);
		cleanup_and_exit(data, 1);
	}
	data->textures[i].addr = mlx_get_data_addr(data->textures[i].img,
			&data->textures[i].bpp,
			&data->textures[i].line_len,
			&data->textures[i].endian);
}
