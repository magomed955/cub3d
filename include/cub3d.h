/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mubersan <mubersan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 15:12:07 by mmutsulk          #+#    #+#             */
/*   Updated: 2026/01/30 10:00:13 by mubersan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define TILE_SIZE 64
# define ESC 65307
# define LEFT_ARROW 65361
# define RIGHT_ARROW 65363
# define WIDTH 1280
# define HEIGHT 720
# define SPEED 5
# define W 119
# define S 115
# define A 97
# define D 100
# define NORTH 0
# define SOUTH 1
# define EAST 2
# define WEST 3
# define PI 3.14159265358979323846
# define FOV 1.0471975512
# include "../libft/get_next_line.h"
# include "../libft/libft.h"
# include <ctype.h>
# include <fcntl.h>
# include <math.h>
# include <mlx.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>

typedef struct s_texture
{
	char			*path;
	void			*img;
	char			*addr;
	int				bpp;
	int				line_len;
	int				endian;
	int				width;
	int				height;
}					t_texture;

typedef struct s_texture_img
{
	void			*texture;
	char			*addr;
	int				bpp;
	int				line_len;
	int				endian;
}					t_texture_img;

typedef struct s_ray
{
	float			ray_angle;
	float			ray_dir_x;
	float			ray_dir_y;
	float			delta_dist_x;
	float			delta_dist_y;
	float			side_dist_x;
	float			side_dist_y;
	int				step_x;
	int				step_y;
	float			dist;
	float			cor_dist;
	int				side;
	float			proj_plane;
}					t_ray;

typedef struct s_wall
{
	int				wall_height;
	int				wall_start;
	int				wall_end;
	int				tex_x;
}					t_wall;

typedef struct s_player
{
	float			x;
	float			y;
	float			angle;

	int				up;
	int				down;
	int				left;
	int				right;
	int				left_rotate;
	int				right_rotate;
}					t_player;

typedef struct s_map
{
	char			**map;
	char			*north_texture;
	char			*south_texture;
	char			*east_texture;
	char			*west_texture;
}					t_map;

typedef struct s_data
{
	void			*mlx;
	void			*win;
	void			*img;
	t_texture_img	*tex;
	t_texture		textures[4];
	t_player		*player;
	t_map			*map;
	t_ray			*ray;
	t_wall			*wall;
	int				floor_color;
	int				ceiling_color;
}					t_data;

typedef struct s_invalid_pos
{
	int				row;
	int				col;
	char			ch;
}					t_invalid_pos;

typedef struct s_map_state
{
	char			**lines;
	size_t			size;
	size_t			cap;
	int				in_map;
}					t_map_state;

typedef struct s_map_lines
{
	char			**lines;
	size_t			size;
	size_t			cap;
}					t_map_lines;

void				get_texture_pixel_from(t_data *data, int x, int y,
						int color);
void				clear_draw(t_data *data);
void				init_player(t_player *player);
void				place_player_from_map(t_player *player, char **map);
int					count_players(char **map);
int					is_map_enclosed(char **map);
int					validate_map_chars(char **map, t_invalid_pos *invalid_pos);
int					handle_key_press(int keycode, t_data *data);
int					handle_key_release(int keycode, t_data *data);
void				move(t_data *data);
void				load_textures(t_data *data);
int					get_color(t_texture *tex, int x, int y);
void				draw_wall(t_data *data, int column, t_texture *texture);
void				raycast(t_data *data);
int					handle_close(t_data *data);
void				cleanup_and_exit(t_data *data, int code);
char				**parse_map_file(const char *path);
void				free_map(char **map);
int					validate_map(char **parsed);
void				setup_hooks(t_data *data);
int					is_wall(char **map, float x, float y);
int					parse_rgb_color_strict(const char *str, int *out_color);
int					parse_colors(const char *path,
						t_data *data);
int					parse_textures_strict(const char *path,
						t_data *data);
int					is_valid_rgb_value(int value);
int					is_valid_number_string(const char *str);
void				trim_whitespace(char *str);
char				*get_next_token(char **str_ptr, const char *delim);
char				*ft_strtok_r(char *str, const char *delim, char **saveptr);
int					parse_rgb_token(char *token, int *out);
int					parse_rgb_values(char *copy, int *r, int *g, int *b);
int					process_color_line(char *line, t_data *data, int *has_floor,
						int *has_ceiling);
int					read_colors_from_fd(int fd, t_data *data, int *has_floor,
						int *has_ceiling);
int					is_map_line(const char *s);
int					extend_lines(t_map_state *state);
int					append_line(t_map_state *state, const char *line);
int					process_line(char *line, t_map_state *state);
char				**read_map_fd(int fd);
void				trim_newline(char *s);
char				get_map_char(char **map, int r, int c);
int					is_cell_enclosed(char **map, int r, int c);
int					is_player_or_zero(char c);
void				init_map(t_data *data);
void				init_textures(t_data *data);
void				init_structs(t_data *data);
void				init_mlx(t_data *data);
int					read_map_loop(int fd, t_map_state *state);
int					validate_colors(t_data *data, int has_floor,
						int has_ceiling);
int					loop(t_data *data);
void				init_game(t_data *data);
char				**load_and_validate_map(const char *map_path);
void				check_texture_file(t_data *data, const char *path);
void				load_single_texture(t_data *data, int i, const char *path);
void				cast_ray_loop(t_data *data, int *grid_x, int *grid_y);
float				calc_vertical_hit(t_data *data, int grid_x, t_texture *tex,
						float *dist);
void				calc_tex_x(t_data *data, float inter);
void				calc_wall_height(t_data *data, float dist);
void				init_ray_x(t_data *data, int grid_x, float player_pos_x);
void				handle_movement_keys(int keycode, t_data *data);
void				handle_rotation_keys(int keycode, t_data *data);
double				get_player_angle(char ch);
void				set_player_position(t_player *player, int r, int c,
						char ch);
int					read_textures_from_fd(int fd, t_data *data);
int					validate_textures(t_data *data);
int					is_valid_header_line(char *line);
void				free_map_state(t_map_state *state);
int					wrong_map_path(const char *map_path);

#endif
