#include "cub3d.h"
#include "defined_values.h"
#include "struct.h"
#include <stdio.h>

int	key_press(int keycode, t_args *args)
{
	if (keycode == ECHAP)
		end_game(args);
	if (keycode == 'w')
		args->keys |= UP;
	if (keycode == 's')
		args->keys |= DOWN;
	if (keycode == 'a')
		args->keys |= LEFT;
	if (keycode == 'd')
		args->keys |= RIGHT;
	if (keycode == ARR_U)
		args->keys |= UP_ARR;
	if (keycode == ARR_D)
		args->keys |= DOWN_ARR;
	if (keycode == ARR_L)
		args->keys |= L_POV;
	if (keycode == ARR_R)
		args->keys |= R_POV;
	return (0);
}

int	key_release(int keycode, t_args *args)
{
	if (keycode == 'w')
		args->keys &= ~UP;
	if (keycode == 's')
		args->keys &= ~DOWN;
	if (keycode == 'a')
		args->keys &= ~LEFT;
	if (keycode == 'd')
		args->keys &= ~RIGHT;
	if (keycode == ARR_U)
		args->keys &= ~UP_ARR;
	if (keycode == ARR_D)
		args->keys &= ~DOWN_ARR;
	if (keycode == ARR_L)
		args->keys &= ~L_POV;
	if (keycode == ARR_R)
		args->keys &= ~R_POV;
	return (0);
}

#include <sys/time.h>

int	update_keys(t_args *args)
{
	// struct timeval tv;
	// 
	// gettimeofday(&tv, NULL);
	// 
	// if (tv.tv_usec >= 50000660)
		// return (0);
	if ((args->keys & (UP | UP_ARR) && args->keys & RIGHT))
	{
		move_player(args, 0, (SPEED / 2));
		move_player(args, 90, (SPEED / 2));
	}
	else if ((args->keys & (UP | UP_ARR) && args->keys & LEFT))
	{
		move_player(args, 0, (SPEED / 2));
		move_player(args, -90, (SPEED / 2));
	}
	else if ((args->keys & (DOWN | DOWN_ARR) && args->keys & RIGHT))
	{
		move_player(args, 180, (SPEED / 2));
		move_player(args, 90, (SPEED / 2));
	}
	else if ((args->keys & (DOWN | DOWN_ARR) && args->keys & LEFT))
	{
		move_player(args, 180, (SPEED / 2));
		move_player(args, -90, (SPEED / 2));
	}
	else
	{
		if (args->keys & (UP | UP_ARR))
			move_player(args, 0, SPEED);
		if (args->keys & (DOWN | DOWN_ARR))
			move_player(args, 180, SPEED);
		if (args->keys & LEFT)
			move_player(args, -90, SPEED);
		if (args->keys & RIGHT)
			move_player(args, 90, SPEED);
	}
	if (args->keys & R_POV)
		args->minimap.orientation = (360 + args->minimap.orientation + 6) % 360;
	if (args->keys & L_POV)
		args->minimap.orientation = (360 + args->minimap.orientation - 6) % 360;
	return (0);
}
