/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 13:33:18 by sacgarci          #+#    #+#             */
/*   Updated: 2025/09/03 17:47:53 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct_bonus.h"
#include <math.h>

void	calc_player_dir(t_2_vectors *dir, float sin_res, float cos_res)
{
	float	old_dir_x;

	old_dir_x = dir->x;
	dir->x = dir->x * cos_res - dir->y * sin_res;
	dir->y = old_dir_x * sin_res + dir->y * cos_res;
}
