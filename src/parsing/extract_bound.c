/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   extract_bound.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/30 03:23:32 by judescha          #+#    #+#             */
/*   Updated: 2025/07/30 03:23:32 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include <stdio.h>

static int	color_value_convert(int *rgb)
{
	int	color;

	color = rgb[RED] << 16;
	color += rgb[GREEN] << 8;
	color += rgb[BLUE];
	return (color);
}

static int	extract_color(char *ascii, char *file, int nb_color)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (file[j] == '0')
		j++;
	if (ft_isspace(file[j]) || file[j] == ',')
		j--;
	while (file[j] && i < 3 && ft_isdigit(file[j]))
	{
		ascii[i] = file[j];
		++j;
		++i;
	}
	if (file[j] && ((nb_color < 2 && file[j] != ',')
			|| (nb_color == 2 && !ft_isspace(file[j]))))
		return (error_return(ERR_COLOR_RANGE, -1));
	ascii[i] = '\0';
	return (j);
}

static int	get_rgb_colors(char *file, int *color)
{
	int		i;
	int		tmp;
	int		nb_color;
	char	ascii_color[4];

	i = 0;
	nb_color = 0;
	while (file[i] && nb_color < 3)
	{
		if (ft_isdigit(file[i]))
		{
			tmp = extract_color(ascii_color, &file[i], nb_color);
			if (tmp == -1)
				return (-1);
			i += tmp;
			color[nb_color] = ft_atol(ascii_color);
			if (color[nb_color] > 255)
				return (error_return(ERR_COLOR_RANGE, -1));
			nb_color++;
		}
		if (!ft_isdigit(file[i]) && !ft_isdigit(file[i - 1]))
			return (error_return(INPUT_PATTERN, -1));
		++i;
	}
	return (i - 1);
}

int	extract_bound(t_args *args, char *file, int id)
{
	int	i;
	int	color[3];

	i = get_rgb_colors(file, color);
	if (i == -1)
		return (-1);
	if (id == 4)
		args->surfaces.floor_color = color_value_convert(color);
	if (id == 5)
		args->surfaces.ceiling_color = color_value_convert(color);
	return (i);
}
