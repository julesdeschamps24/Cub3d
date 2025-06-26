/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   sprintf_u.c										:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/28 01:55:31 by judescha		  #+#	#+#			 */
/*   Updated: 2025/02/04 21:13:47 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_sprintf.h"

static int	size_need(unsigned int u)
{
	int	i;

	i = 0;
	if (u == 0)
		return (1);
	while (u != 0)
	{
		if (u <= 9)
			u = 0;
		else
			u /= 10;
		i++;
	}
	return (i);
}

static void	write_char(char *str, int i, char c)
{
	char	tmp;

	tmp = str[i];
	str[i] = c;
	i++;
	str[i] = tmp;
}

static void	conversion(char *str, unsigned int u, int i)
{
	const char	*base = "0123456789";

	write_char(str, i, base[u % 10]);
	str[i] = base[u % 10];
	if (u > 10)
	{
		i++;
		conversion(str, u / 10, i);
	}
}

static void	exchange_num(char *str, int i, int j)
{
	char	tmp;
	int		end;
	int		start;

	start = j - i;
	end = j;
	while (start < end)
	{
		while (start < end - 1)
		{
			tmp = str[start + 1];
			str[start + 1] = str[start];
			str[start] = tmp;
			start++;
		}
		end--;
		start = j - i;
	}
}

int	sprintf_u(char *s, unsigned int u, int j)
{
	int	i;

	i = size_need(u);
	conversion(s, u, j);
	s[j + i] = '\0';
	exchange_num(s, i, (i + j));
	return (i);
}
