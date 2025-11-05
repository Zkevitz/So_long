/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:34:14 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/29 14:14:56 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../so_long.h"

void	init_image(t_data *game)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	put_index_to_0(game);
	game->wall = mlx_xpm_file_to_image(game->mlx, "img/wall.xpm", &i, &j);
	if (!game->wall)
		exit_game(game, "il manque une image\n", 1);
	game->player = mlx_xpm_file_to_image(game->mlx, "img/player.xpm", &i, &j);
	if (!game->player)
		exit_game(game, "il manque une image\n", 1);
	game->exit = mlx_xpm_file_to_image(game->mlx, "img/exit.xpm", &i, &j);
	if (!game->exit)
		exit_game(game, "il manque une image\n", 1);
	game->background = mlx_xpm_file_to_image(game->mlx, "img/Background.xpm",
			&i, &j);
	if (!game->background)
		exit_game(game, "il manque une image\n", 1);
	game->collectible = mlx_xpm_file_to_image(game->mlx, "img/collectible.xpm",
			&i, &j);
	if (!game->collectible)
		exit_game(game, "il manque une image\n", 1);
}

void	count_object(t_data *game, char *map)
{
	game->fd = open(map, O_RDONLY);
	if (game->fd < 0)
		return ((void)exit_game(game, "error lors de l'ouverture fichier\n", 1));
	game->map = get_next_line(game->fd);
	game->map_len = ft_strlen(game->map);
	while (game->map != NULL)
	{
		while (game->map[game->j] != '\0')
		{
			if (game->map[game->j] == 'C')
				game->count_collectible++;
			if (game->map[game->j] == 'E')
				init_exit(game, game->i, game->j);
			if (game->map[game->j] == 'P')
				init_player(game, game->i, game->j);
			game->j++;
		}
		game->map_cpy = ft_strjoin(game->map_cpy, game->map);
		game->map = get_next_line(game->fd);
		game->i++;
		game->j = 0;
	}
	game->full_map = ft_split(game->map_cpy, '\n');
	game->full_map2 = ft_split(game->map_cpy, '\n');
	game->count_collectible_cpy = game->count_collectible;
}

void	init_map(t_data *game, char *map)
{
	mem_collectible(game);
	game->fd = open(map, O_RDONLY);
	game->map = get_next_line(game->fd);
	while (game->map != NULL)
	{
		while (game->map[game->j] != '\0')
		{
			if (game->map[game->j] == '1')
				place_wall(game, game->i, game->j);
			if (game->map[game->j] == '0')
				mlx_put_image_to_window(game->mlx, game->mlx_win,
					game->background, (game->j * 32), (game->i * 32));
			if (game->map[game->j] == 'P')
				place_player(game, game->i, game->j);
			if (game->map[game->j] == 'C')
				place_collectible(game, game->i, game->j);
			if (game->map[game->j] == 'E')
				place_exit(game, game->i, game->j);
			game->j++;
		}
		free(game->map);
		game->map = get_next_line(game->fd);
		game->i++;
		game->j = 0;
	}
}

void	mem_collectible(t_data *game)
{
	game->collectible_pos_y = malloc(sizeof(int) * game->count_collectible);
	if (!game->collectible_pos_y)
		return ((void)exit_game(game, "malloc error\n", 1));
	game->collectible_pos_x = malloc(sizeof(int) * game->count_collectible);
	if (!game->collectible_pos_y)
		return ((void)exit_game(game, "malloc error\n", 1));
}
