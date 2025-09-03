/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_management_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 10:52:41 by judescha          #+#    #+#             */
/*   Updated: 2025/09/03 17:44:35 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"
#include "defined_values_bonus.h"
#include <math.h>

int	key_press(int keycode, t_args *args)
{
	if (keycode == ECHAP)
		end_game(args);
	else if (keycode == 'w')
		args->keys |= UP;
	else if (keycode == 's')
		args->keys |= DOWN;
	else if (keycode == 'a')
		args->keys |= LEFT;
	else if (keycode == 'd')
		args->keys |= RIGHT;
	else if (keycode == ARR_U)
		args->keys |= UP_ARR;
	else if (keycode == ARR_D)
		args->keys |= DOWN_ARR;
	else if (keycode == ARR_L)
		args->keys |= L_POV;
	else if (keycode == ARR_R)
		args->keys |= R_POV;
	else if (keycode == 'p' && !args->minimap.draw_hitbox)
		args->minimap.draw_hitbox = true;
	else if (keycode == 'p' && args->minimap.draw_hitbox)
		args->minimap.draw_hitbox = false;
	else if (keycode == 'e')
		detect_door(args);
	return (0);
}

int	key_release(int keycode, t_args *args)
{
	if (keycode == 'w')
		args->keys &= ~UP;
	else if (keycode == 's')
		args->keys &= ~DOWN;
	else if (keycode == 'a')
		args->keys &= ~LEFT;
	else if (keycode == 'd')
		args->keys &= ~RIGHT;
	else if (keycode == ARR_U)
		args->keys &= ~UP_ARR;
	else if (keycode == ARR_D)
		args->keys &= ~DOWN_ARR;
	else if (keycode == ARR_L)
		args->keys &= ~L_POV;
	else if (keycode == ARR_R)
		args->keys &= ~R_POV;
	return (0);
}

static bool	double_keypress(t_args *args)
{
	if ((args->keys & (UP | UP_ARR) && args->keys & RIGHT))
	{
		move_player(args, 'N', (args->player.speed * 0.65));
		move_player(args, 'E', (args->player.speed * 0.65));
	}
	else if ((args->keys & (UP | UP_ARR) && args->keys & LEFT))
	{
		move_player(args, 'N', (args->player.speed * 0.65));
		move_player(args, 'W', (args->player.speed * 0.65));
	}
	else if ((args->keys & (DOWN | DOWN_ARR) && args->keys & RIGHT))
	{
		move_player(args, 'S', (args->player.speed * 0.65));
		move_player(args, 'E', (args->player.speed * 0.65));
	}
	else if ((args->keys & (DOWN | DOWN_ARR) && args->keys & LEFT))
	{
		move_player(args, 'S', (args->player.speed * 0.65));
		move_player(args, 'W', (args->player.speed * 0.65));
	}
	else
		return (false);
	return (true);
}

static int	nb_keypress(t_args *args)
{
	int	nb_keys;

	nb_keys = 0;
	if (args->keys & (UP | UP_ARR))
		nb_keys++;
	if (args->keys & (DOWN | DOWN_ARR))
		nb_keys++;
	if (args->keys & LEFT)
		nb_keys++;
	if (args->keys & RIGHT)
		nb_keys++;
	return (nb_keys);
}

void	update_keys(t_args *a)
{
	if (nb_keypress(a) != 2 || double_keypress(a) == false)
	{
		if (a->keys & (UP | UP_ARR))
			move_player(a, 'N', a->player.speed);
		if (a->keys & (DOWN | DOWN_ARR))
			move_player(a, 'S', a->player.speed);
		if (a->keys & LEFT)
			move_player(a, 'W', a->player.speed);
		if (a->keys & RIGHT)
			move_player(a, 'E', a->player.speed);
	}
	if (a->keys & L_POV)
	{
		calc_player_dir(&a->player.player_dir, -0.0523, 0.9986);
		calc_player_dir(&a->raycast.cam_plane, -0.0523, 0.9986);
		a->player.orientation = (360 + (int)a->player.orientation - 3) % 360;
		a->player.orientation_rad = a->player.orientation * M_PI / 180;
	}
	if (a->keys & R_POV)
	{
		calc_player_dir(&a->player.player_dir, 0.0523, 0.9986);
		calc_player_dir(&a->raycast.cam_plane, 0.0523, 0.9986);
		a->player.orientation = (360 + (int)a->player.orientation + 3) % 360;
		a->player.orientation_rad = a->player.orientation * M_PI / 180;
	}
}
