#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include "defined_values.h"

// ft_strlen pour prendre n'importe qu'elle taille de message

// int	extract_rest(char *file, t_args *args)
// {
// const char	*directions[NB_XML] = {"NO", "SO", "WE", "EA"};
// int			i;
// int			j;
// int			size;
//
// i = 0;
// j = 0;
// size = ft_strlen(directions[j]);
// while (file[i] && j < NB_XML)
// {
// if (file[i] == directions[j][0])
// {
// if (ft_strncmp(&file[i], directions[j], size) == 0
// && ft_isspace(file[i + size]) == true)
// {
// if (cardinal_data(&file[i + size], args, j) == 1)
// return (-1);
// j++;
// if (j < NB_XML)
// size = ft_strlen(directions[j]);
// }
// }
// i++;
// }
// if(j < 4)
// return (error_return(MISS_TEXTURE, 1));
// return (i);
// }

static char	*cardinal_path(char *file)
{
	int		i;
	int		size;
	char	*path;

	i = 0;
	size = 0;
	while (file[i] && ft_isspace(file[i]) == false)
	{
		i++;
		size++;
	}
	i = 0;
	path = malloc(sizeof(char) * size + 1);
	if (!path)
		return (NULL);
	while (i < size)
	{
		path[i] = file[i];
		i++;
	}
	path[i] = '\0';
	return (path);
}

static int	cardinal_data(char *file, t_args *args, int j)
{
	int		i;
	char	*path;

	i = 0;
	while (file[i] && ft_isspace(file[i]) == true)
		i++;
	path = cardinal_path(&file[i]);
	if (path == NULL)
		return (1);
	args->surfaces.cardinals[j].img_path = path;
	return (0);
}

int	extract_all_cardinals(char *file, t_args *args)
{
	const char	*directions[NB_CARD] = {"NO", "SO", "WE", "EA"};
	int			i;
	int			j;

	i = 0;
	j = 0;
	while (file[i] && j < NB_CARD)
	{
		if (file[i] == directions[j][0])
		{
			if (ft_strncmp(&file[i], directions[j], 2) == 0 && ft_isspace(file[i
					+ 2]) == true)
			{
				if (cardinal_data(&file[i + 2], args, j) == 1)
					return (-1);
				j++;
			}
		}
		i++;
	}
	if (j < NB_CARD)
		return (error_return(MISS_TEXTURE, -1));
	return (i);
}
