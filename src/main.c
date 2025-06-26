/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/26 17:49:46 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/26 17:49:46 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "errors/errors_parsing.h"

int	main(int argc, char **argv)
{
	if (argc != 2)
		write(2, ERROR_ARGS, sizeof(ERROR_ARGS));
	parsing(argc);
}
