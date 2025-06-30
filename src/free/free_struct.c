#include "libft.h"
#include "struct.h"

static void	free_textures(t_textures texture)
{
	int	i;

	i = 0;
	while (i < NB_CARD)
	{
		if (texture.cardinals[i].img_path != NULL)
			free(texture.cardinals[i].img_path);
		i++;
	}
}

void	free_args(t_args *args)
{
	free_textures(args->surfaces);
	free_s_array(args->game.map);
	free(args);
}
