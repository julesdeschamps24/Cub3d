/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*													+:+ +:+		 +:+	 */
/*   By: adrouin <adrouin@student.42.fr>			+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2025/02/10 21:28:27 by judescha		  #+#	#+#			 */
/*   Updated: 2025/05/30 16:36:39 by adrouin          ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

# define BUFFER_SIZE 1

void		free_s_array(char **array);
int			ft_isdigit(int c);
char		*ft_strchr(const char *s, int c);
long int	ft_atol(const char *nptr);
void		*ft_memchr(const void *s, int c, size_t n);
int			ft_isalnum(int c);
char		*ft_strtrim(char const *s1, char const *set);
void		ft_striteri(char *s, void (*f)(unsigned int, char *));
char		*buffer_update(char *buffer);
char		*ft_line(char *buffer);
char		*ft_append(char *buffer, char *tmp_buf);
char		*buffer_init(int fd, char *buf);
char		*get_next_line(int fd);
void		ft_putnbr_fd(int n, int fd);
void		*ft_calloc(size_t nmemb, size_t size);
char		*ft_strmapi(char const *s, char (*f)(unsigned int, char));
char		*ft_substr(char const *s, unsigned int start, size_t len);
int			ft_isprint(int c);
char		*ft_strdup(const char *s);
char		*ft_itoa(int n);
void		*ft_memcpy(void *dest, const void *src, size_t n);
int			ft_sprintf(char *str, const char *input, ...);
int			ft_printf(const char *input, ...);
int			ft_printf_err(const char *input, ...);
char		*ft_strnstr(const char *big, const char *little, size_t len);
int			ft_tolower(int c);
int			ft_isalpha(int c);
size_t		ft_strlcpy(char *dst, const char *src, size_t size);
void		ft_putendl_fd(char *s, int fd);
size_t		ft_strlen(const char *str);
void		*ft_memset(void *s, int c, size_t n);
int			ft_memcmp(const void *s1, const void *s2, size_t n);
void		ft_putstr_fd(char *s, int fd);
int			ft_isascii(int c);
char		*ft_strjoin(char *s1, char *s2);
char		*ft_strjoin_with_size(char const *s1, size_t s1_len, char const *s2,
				size_t s2_len);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
int			ft_strcmp(char *s1, char *s2);
size_t		ft_strvlen(char **array);
void		ft_putchar_fd(char c, int fd);
char		*ft_strrchr(const char *s, int c);
char		**ft_split(char const *s, char c);
void		*ft_memmove(void *dest, const void *src, size_t n);
void		ft_bzero(void *s, size_t n);
size_t		ft_strlcat(char *dst, const char *src, size_t size);
int			ft_toupper(int c);
int			ft_isspace(char c);
char		**ft_split_space(char const *s);
void		free_s_array(char **array);
void		ft_strcat(char *dst, char *src);

#endif
