/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <mgigot@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:34:30 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/29 14:15:17 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../so_long.h"

void	data_to_hud(t_data *game)
{
	char	*display1;

	display1 = ft_itoa(game->player_mouv);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background, 0, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background, 32, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background, 64, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background, 96, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background, 128, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->background, 160, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->wall, 0, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->wall, 32, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->wall, 64, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->wall, 96, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->wall, 128, 0);
	mlx_put_image_to_window(game->mlx, game->mlx_win, game->wall, 160, 0);
	mlx_string_put(game->mlx, game->mlx_win, 5, 0, 0x00000000, "PLAYER MOUV :");
	mlx_string_put(game->mlx, game->mlx_win, 140, 0, 0x00000000, display1);
	free (display1);
}

int	exit_game(t_data *game, char *msg, unsigned int i)
{
	if (!msg)
		ft_putstr_fd("bye bye\n", 1);
	else
		ft_putstr_fd(msg, 1);
	free_and_destroy_image(game);
	if (game->mlx && game->mlx_win)
		mlx_destroy_window(game->mlx, game->mlx_win);
	if (game->mlx)
		free(game->mlx);
	if (game->collectible_pos_x)
		free(game->collectible_pos_x);
	if (game->collectible_pos_y)
		free(game->collectible_pos_y);
	if (game->map)
		free(game->map);
	if (game->map_cpy)
		free(game->map_cpy);
	free_full_map(game, game->full_map, game->full_map2);
	if (i == 0)
		exit(0);
	else
		exit(1);
}

void	*free_full_map(t_data *game, char **p1, char **p2)
{
	int	i;

	i = 0;
	if (p1 && *p1 != NULL)
	{
		while (game->full_map[i] != NULL)
		{
			if (game->full_map[i])
				free(game->full_map[i]);
			i++;
		}
	}
	i = 0;
	if (p2 && *p2 != NULL)
	{
		while (game->full_map2[i] != NULL)
		{
			if (game->full_map2[i])
				free(game->full_map2[i]);
			i++;
		}
	}
	return (NULL);
}

void	*free_and_destroy_image(t_data *game)
{
	if (game->player && game->mlx)
		mlx_destroy_image(game->mlx, game->player);
	if (game->wall && game->mlx)
		mlx_destroy_image(game->mlx, game->wall);
	if (game->collectible && game->mlx)
		mlx_destroy_image(game->mlx, game->collectible);
	if (game->background && game->mlx)
		mlx_destroy_image(game->mlx, game->background);
	if (game->exit && game->mlx)
		mlx_destroy_image(game->mlx, game->exit);
	return (NULL);
}

int	main(int argc, char **argv)
{
	t_data	game;

	if (argc != 2)
	{
		ft_putstr_fd("le jeu a besoin d'une seul map pour fonctionner\n", 1);
		exit(1);
	}
	is_ber_file(argv[1]);
	ft_memset(&game, 0, sizeof(t_data));
	count_object(&game, argv[1]);
	check_map(&game, game.player_pos_y, game.player_pos_x);
	game.mlx = mlx_init();
	if (!game.mlx)
		exit_game(&game, "erreur de syncronisation\n", 1);
	game.mlx_win = mlx_new_window(game.mlx, (game.map_len - 1) * 32,
			game.i * 32, "SO_LONG");
	if (!game.mlx_win)
		exit_game(&game, "probleme mlx\n", 1);
	init_image(&game);
	init_map(&game, argv[1]);
	mlx_hook(game.mlx_win, 2, (1L << 0), move, &game);
	mlx_hook(game.mlx_win, 17, (1L << 17),
		leave_game, &game);
	mlx_loop(game.mlx);
}
