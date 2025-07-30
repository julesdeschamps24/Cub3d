/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/29 02:42:27 by judescha          #+#    #+#             */
/*   Updated: 2025/07/30 03:23:46 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	texture_parsing(char **file, t_args *args)
{
	int	i;

	i = extract_all_identifier(*file, args);
	if (i == -1)
		return (-1);
	*file += i;
	return (0);
}
