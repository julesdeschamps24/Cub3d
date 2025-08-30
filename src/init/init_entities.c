/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_entities.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:39:13 by judescha          #+#    #+#             */
/*   Updated: 2025/08/12 16:39:13 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "defined_values.h"
#include "error_msg.h"
#include "libft.h"
#include "mlx.h"
#include "mlx_manager.h"
#include "struct.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>

static int	get_nb_files(DIR *dir)
{
	int				nb_f;
	int size;
	struct dirent	*entry;

	nb_f = 0;
	entry = readdir(dir);
	while (entry != NULL)
	{
		size = ft_strlen(entry->d_name);
		if (size > 4 && ft_strncmp(&entry->d_name[size - 4], ".xpm", 5) == 0)
			nb_f++;
		entry = readdir(dir);
	}
	return (nb_f);
}

static int	fill_img_path(t_entitie *entitie, DIR *dir)
{
	int				i;
	struct dirent	*entry;
	char			*full_path;
	int				size;

	i = 0;
	entry = readdir(dir);
	while (entry != NULL)
	{
		size = ft_strlen(entry->d_name);
		if (size > 4 && ft_strncmp(&entry->d_name[size - 4], ".xpm", 5) == 0)
		{
			size = ft_strlen(entry->d_name) + ft_strlen(entitie->path) + 2;
			full_path = ft_calloc(sizeof(char), size);
			if (full_path == NULL)
			{
				entitie->sprites[i].img_path = NULL;
				return (1);
			}
			ft_sprintf(full_path, "%s/%s", entitie->path, entry->d_name);
			entitie->sprites[i].img_path = full_path;
			i++;
		}
		entry = readdir(dir);
	}
	return (0);
}

static int mlx_entitie_init(void *mlx_ptr, t_entitie *entitie)
{
	int i;

	i = 0;
	while(i < entitie->nb_img)
	{
		entitie->sprites[i].data.img = mlx_xpm_file_to_image(mlx_ptr, entitie->sprites[i].img_path, &entitie->sprites[i].img_w, &entitie->sprites[i].img_h);
		if(entitie->sprites[i].data.img == NULL)
			return (perror_return(entitie->sprites[i].img_path, 1));
		entitie->sprites[i].data.addr = mlx_get_data_addr(entitie->sprites[i].data.img, &entitie->sprites[i].data.bpp, &entitie->sprites[i].data.line_length, &entitie->sprites[i].data.endian);
		i++;
	}
	return (0);
}

int	init_entities(void *mlx_ptr, t_entitie *entitie)
{
	DIR	*dir;

	dir = opendir(entitie->path);
	if (dir == NULL)
		return (perror_return(entitie->path, 1));
	entitie->transparent_color = COLOR_KEY;
	entitie->nb_img = get_nb_files(dir);
	entitie->sprites = ft_calloc(sizeof(t_sprite), entitie->nb_img + 1);
	entitie->zbuffer = ft_calloc(sizeof(float), WIDTH);
	if (entitie->sprites == NULL || entitie->zbuffer == NULL)
	{
		closedir(dir);
		return (1);
	}
	rewinddir(dir);
	if (fill_img_path(entitie, dir) == 1)
	{
		closedir(dir);
		return (1);
	}
	closedir(dir);
	if(mlx_entitie_init(mlx_ptr, entitie) == 1)
		return (1);
	return (0);
}
