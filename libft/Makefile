
NAME = libft.a
SOURCES = \
		  ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c ft_isprint.c ft_isspace.c\
		  ft_memcpy.c ft_memmove.c ft_memset.c ft_memchr.c ft_memcmp.c \
		  ft_strlen.c ft_strlcat.c ft_strncmp.c ft_strrchr.c ft_strchr.c ft_strlcpy.c ft_strnstr.c ft_strdup.c ft_substr.c ft_strjoin.c ft_strvlen.c\
		  ft_toupper.c ft_tolower.c \
		  ft_atol.c ft_calloc.c ft_split.c ft_itoa.c ft_bzero.c ft_split_space.c \
		  ft_putchar_fd.c ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c \
		  ft_strtrim.c ft_strmapi.c ft_striteri.c \
		  get_next_line.c \
		  ft_printf.c ft_printf_c.c ft_printf_p.c ft_printf_s.c ft_printf_u.c ft_printf_x.c ft_printf_d_i.c ft_printf_upper_x.c \
		  ft_sprintf.c edge_cases.c sprintf_d_i.c sprintf_u.c sprintf_s.c sprintf_p.c sprintf_x.c \
		  free_s_array.c \
		  ft_strcat.c \

OBJECTS = $(SOURCES:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJECTS)
	$(AR) -r $@ $?

%.o: %.c
	$(CC) -c $(CFLAGS) $?

clean:
	rm -f $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
