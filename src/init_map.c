/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:34:20 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/10 14:34:21 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../so_long.h"

void	place_player(t_data *game, int i, int j)
{
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
		(j * 32), (i * 32));
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->player,
		(j * 32), (i * 32));
	game->player_pos_x = (j);
	game->player_pos_y = (i);
}

void	place_collectible(t_data *game, int i, int j)
{
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
		(j * 32), (i * 32));
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->collectible,
		(j * 32), (i * 32));
	game->collectible_pos_y[game->count_collectible - 1] = i;
	game->collectible_pos_x[game->count_collectible - 1] = j;
	game->count_collectible--;
}

void	place_exit(t_data *game, int i, int j)
{
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
		(j * 32), (i * 32));
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->exit,
		(j * 32), (i * 32));
	game->exit_pos_y = i;
	game->exit_pos_x = j;
}

void	place_wall(t_data *game, int i, int j)
{
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
		(j * 32), (i * 32));
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->wall,
		(j * 32), (i * 32));
}
