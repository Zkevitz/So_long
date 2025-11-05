/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:32:54 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/10 14:33:04 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../so_long.h"

int	move_forward(t_data *game)
{
	if (game->full_map[game->player_pos_y - 1][game->player_pos_x] == '1')
		return (1);
	if (game->full_map[game->player_pos_y][game->player_pos_x] != 'E')
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
	else
	{
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->exit,
			game->player_pos_x * 32, game->player_pos_y * 32);
	}
	game->player_pos_y -= 1;
	game->player_mouv++;
	check_object_pos(game, game->collectible_pos_y, game->collectible_pos_x);
	if (check_if_player_win(game, game->exit_pos_y, game->exit_pos_x) == 1)
		exit_game(game, "you won, ggwp\n", 0);
	return (0);
}

int	move_backward(t_data *game)
{
	if (game->full_map[game->player_pos_y + 1][game->player_pos_x] == '1')
		return (1);
	if (game->full_map[game->player_pos_y][game->player_pos_x] != 'E')
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
	else
	{
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->exit,
			game->player_pos_x * 32, game->player_pos_y * 32);
	}
	game->player_pos_y += 1;
	game->player_mouv++;
	check_object_pos(game, game->collectible_pos_y, game->collectible_pos_x);
	if (check_if_player_win(game, game->exit_pos_y, game->exit_pos_x) == 1)
		exit_game(game, "you won, ggwp\n", 0);
	return (0);
}

int	move_left(t_data *game)
{
	if (game->full_map[game->player_pos_y][game->player_pos_x - 1] == '1')
		return (1);
	if (game->full_map[game->player_pos_y][game->player_pos_x] != 'E')
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
	else
	{
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->exit,
			game->player_pos_x * 32, game->player_pos_y * 32);
	}
	game->player_pos_x -= 1;
	game->player_mouv++;
	check_object_pos(game, game->collectible_pos_y, game->collectible_pos_x);
	if (check_if_player_win(game, game->exit_pos_y, game->exit_pos_x) == 1)
		exit_game(game, "you won, ggwp\n", 0);
	return (0);
}

int	move_right(t_data *game)
{
	if (game->full_map[game->player_pos_y][game->player_pos_x + 1] == '1')
		return (1);
	if (game->full_map[game->player_pos_y][game->player_pos_x] != 'E')
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
	else
	{
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->exit,
			game->player_pos_x * 32, game->player_pos_y * 32);
	}
	game->player_pos_x += 1;
	game->player_mouv++;
	check_object_pos(game, game->collectible_pos_y, game->collectible_pos_x);
	if (check_if_player_win(game, game->exit_pos_y, game->exit_pos_x) == 1)
		exit_game(game, "you won, ggwp\n", 0);
	return (0);
}

int	move(int keycode, t_data *game)
{
	if (keycode == 13)
		move_forward(game);
	if (keycode == 1)
		move_backward(game);
	if (keycode == 0)
		move_left(game);
	if (keycode == 2)
		move_right(game);
	if (keycode == 53)
	{
		exit_game(game, "bye bye\n", 0);
	}
	if (game->full_map[game->player_pos_y][game->player_pos_x] != 'E')
		mlx_put_image_to_window(game->mlx, game->mlx_win, game->background,
			game->player_pos_x * 32, game->player_pos_y * 32);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->player,
		game->player_pos_x * 32, game->player_pos_y * 32);
	data_to_hud(game);
	return (0);
}
