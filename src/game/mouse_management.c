/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_management.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 01:08:24 by sacgarci          #+#    #+#             */
/*   Updated: 2025/08/08 01:08:24 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "struct.h"

void	mouse_managament(int button, int x, int y, t_args *args)
{
	args->mouse.last_pos.x = x;
	args->mouse.last_pos.y = y;
}
