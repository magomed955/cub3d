NAME = cub3d
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I./include -I./libft -I./get_next_line

SRCS = src/main.c src/texture.c src/player.c src/raycast.c \
	parsing/parse.c parsing/validate_map.c parsing/validate_chars.c \
	parsing/parse_textures.c parsing/parse_textures2.c src/cleanup.c src/startup.c \
	parsing/parse_textures3.c parsing/parse_map.c src/init.c \
	parsing/parse_textures4.c src/utils.c \
	src/texture2.c src/raycast2.c src/player1.c src/player2.c src/wrong_map_path.c \

OBJS = $(SRCS:.c=.o)

LIBFT = libft/libft.a
LIBS = -lmlx -lXext -lX11 -lm

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(FLAGS) $(OBJS) $(LIBS) $(LIBFT) -o $(NAME)

$(LIBFT):
	make -C libft

%.o: %.c
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS)
	make clean -C libft

fclean: clean
	rm -rf $(NAME)
	make fclean -C libft

re: fclean all

.PHONY: all clean fclean re
