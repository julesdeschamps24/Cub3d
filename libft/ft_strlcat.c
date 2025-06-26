/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_strlcat.c									   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/11 20:07:59 by judescha		  #+#	#+#			 */
/*   Updated: 2024/10/11 23:34:26 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;

	if (size == 0)
		return (ft_strlen(src));
	i = 0;
	while ((dst[i]) && i < size)
		i++;
	j = i;
	while ((src[i - j]) && (i < size - 1))
	{
		dst[i] = *(char *)&src[i - j];
		i++;
	}
	if (j < size)
		dst[i] = '\0';
	return (ft_strlen(src) + j);
}
