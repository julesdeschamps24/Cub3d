/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_strrchr.c									   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/14 02:32:42 by judescha		  #+#	#+#			 */
/*   Updated: 2024/10/26 02:35:20 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

static size_t	total_occ(const char *s, int c)
{
	size_t	i;
	size_t	final_occ;

	i = 0;
	final_occ = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			final_occ++;
		i++;
	}
	return (final_occ);
}

char	*ft_strrchr(const char *s, int c)
{
	size_t	i;
	size_t	occ;

	i = 0;
	occ = 0;
	if (s[i] == (char)c)
		occ++;
	while (s[i] != (char)c || occ < total_occ(s, c))
	{
		if (s[i] == '\0')
			return (NULL);
		i++;
		if (s[i] == (char)c)
			occ++;
	}
	return ((char *)&s[i]);
}
