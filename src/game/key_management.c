#include "cub3d.h"
#include "defined_values.h"
#include "struct.h"
#include <stdio.h>

int	key_press(int keycode, t_args *args)
{
	if (keycode == ECHAP)
		end_game(args);
	else if (keycode == 'w' || keycode == ARR_U)
		args->keys.w = true;
	else if (keycode == 's' || keycode == ARR_D)
		args->keys.s = true;
	else if (keycode == 'a')
		args->keys.a = true;
	else if (keycode == 'd')
		args->keys.d = true;
	else if (keycode == ARR_L)
		args->keys.arr_l = true;
	else if (keycode == ARR_R)
		args->keys.arr_r = true;
	return (0);
}

int	key_release(int keycode, t_args *args)
{
	if (keycode == 'w' || keycode == ARR_U)
		args->keys.w = false;
	else if (keycode == 's' || keycode == ARR_D)
		args->keys.s = false;
	else if (keycode == 'a')
		args->keys.a = false;
	else if (keycode == 'd')
		args->keys.d = false;
	else if (keycode == ARR_L)
		args->keys.arr_l = false;
	else if (keycode == ARR_R)
		args->keys.arr_r = false;
	return (0);
}

int	update_keys(t_args *args)
{
	static int	i = 0;

	i++;
	if (i % 7 == 6)
	{
		if (args->keys.w == true)
			move_player(args, 0);
		if (args->keys.s == true)
			move_player(args, 180);
		if (args->keys.a == true)
			move_player(args, -90);
		if (args->keys.d == true)
			move_player(args, 90);
		if (args->keys.arr_l == true)
			args->minimap.orientation = (360 + args->minimap.orientation - 6)
				% 360;
		if (args->keys.arr_r == true)
			args->minimap.orientation = (360 + args->minimap.orientation + 6)
				% 360;
		i = 0;
	}
	return (0);
}
