#include "error_msg.h"
#include "libft.h"
#include "struct.h"
#include "texture.h"
#include <stdio.h>

static int	extract_cardinal(char *content, t_args *args)
{
	static const char	*directions[4] = {"NO", "SO", "WE", "EA"};
	int i;

	i = 0;

	while(content[i])
	{
		i++;
	}
	return (0);
}

static int	read_map(char *file, int fd, t_args *args)
{
	int		br;
	char	buf[BUFSIZE];

	br = read(fd, buf, sizeof(buf));
	if (br < 0)
		return (perror_return(file, 1));
	buf[br] = '\0';
	if (br == 0)
		return (error_return(ERR_EMPTY_MAP, 1));
	while (br > 0)
	{
		extract_cardinal(buf, args);
		br = read(fd, buf, sizeof(buf));
		if (br < 0)
			return (perror_return(file, 1));
		buf[br] = '\0';
	}
	return (0);
}

int	texture_parsing(char *file, int fd, t_args *args)
{
	if (read_map(file, fd, args) == 1)
		return (1);
	return (0);
}
