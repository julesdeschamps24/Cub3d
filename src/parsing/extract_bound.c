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

static int	extract_color(char *ascii, char *file)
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
	if (file[j] && ((!ft_isspace(file[j]) && file[j] != ',') || i == 0))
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
			tmp = extract_color(ascii_color, &file[i]);
			if (tmp == -1)
				return (1);
			i += tmp;
			color[nb_color] = ft_atol(ascii_color);
			if (color[nb_color] > 255)
				return (error_return(ERR_COLOR_RANGE, 1));
			nb_color++;
		}
		if (nb_color < 3 && file[i] != ',')
			return (error_return(INPUT_PATTERN, 1));
		++i;
	}
	return (0);
}

int	extract_bound(t_args *args, char *file, int i)
{
	int	color[3];

	if (get_rgb_colors(&file[i], color) == 1)
		return (-1);
	args->surfaces.floor_color = color_value_convert(color);
	i = go_to_bound_color(file, i, 'C');
	if (i == -1)
		return (-1);
	if (get_rgb_colors(&file[i], color) == 1)
		return (-1);
	args->surfaces.ceiling_color = color_value_convert(color);
	while (file[i] && file[i] != '\n')
		i++;
	return (i);
}
