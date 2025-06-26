/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_split.c										 :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/13 02:53:20 by judescha		  #+#	#+#			 */
/*   Updated: 2025/02/03 21:26:53 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"

static size_t	count_word(char const *s, char c)
{
	size_t	i;
	size_t	in_word;
	size_t	words;

	i = 0;
	in_word = 0;
	words = 0;
	while (s[i])
	{
		if (s[i] != c)
		{
			if (in_word == 0)
			{
				words++;
				in_word = 1;
			}
		}
		else
		{
			if (s[i] == c)
				in_word = 0;
		}
		i++;
	}
	return (words);
}

static size_t	count_this_word(char *str, char c)
{
	size_t	i;

	i = 0;
	while (str[i] && str[i] != c)
		i++;
	return (i);
}

static char	*take_this_word(char *str, size_t *start, char c)
{
	size_t	len;
	char	*s;

	len = count_this_word(str + *start, c);
	s = (char *)malloc(sizeof(char) * (len + 1));
	if (!s)
		return (NULL);
	ft_strlcpy(s, str + *start, len + 1);
	s[len] = '\0';
	*start += len;
	return (s);
}

static char	**malloc_strings(char **strs, size_t words, const char *s, char c)
{
	size_t	i;
	size_t	start;
	char	*str;

	str = (char *)s;
	i = 0;
	start = 0;
	while (i < words)
	{
		while (str[start] && str[start] == c)
			start++;
		strs[i] = take_this_word(str, &start, c);
		if (!strs[i])
		{
			while (i > 0)
				free(strs[--i]);
			free(strs);
			return (NULL);
		}
		i++;
	}
	strs[i] = NULL;
	return (strs);
}

char	**ft_split(char const *s, char c)
{
	char	**strs;
	size_t	words;

	words = (count_word(s, c));
	strs = (char **)malloc(sizeof(char *) * (words + 1));
	if (!strs)
		return (NULL);
	return (malloc_strings(strs, words, s, c));
}
