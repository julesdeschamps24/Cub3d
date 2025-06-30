/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 02:42:27 by judescha          #+#    #+#             */
/*   Updated: 2025/06/29 02:42:27 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include <stdio.h>

int	go_to_bound_color(char *file, int i, char bound)
{
	while (file[i])
	{
		if ((file[i] == bound && ft_isspace(file[i + 1]) == true))
		{
			i++;
			while (file[i] && ft_isspace(file[i]))
				i++;
			if (file[i] == '\0')
				return (error_return(ERR_COLOR_RANGE, 1));
			return (i);
		}
		i++;
	}
	return (error_return(MISS_TEXTURE, -1));
}

int	texture_parsing(char **file, t_args *args)
{
	int	i;

	i = extract_all_cardinals(*file, args);
	if (i == -1)
		return (1);
	i = go_to_bound_color(*file, i, 'F');
	if (i == -1)
		return (1);
	i = extract_bound(args, *file, i);
	if (i == -1)
		return (1);
	*file += i;
	return (0);
}
