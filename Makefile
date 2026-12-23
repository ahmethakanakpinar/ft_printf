NAME		= libftprintf.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= ft_printf.c \
			  ft_printf_text.c \
			  ft_printf_number.c \
			  ft_printf_utils.c

BONUS_SRCS	= ft_printf_bonus.c \
			  ft_printf_parse_bonus.c \
			  ft_printf_text_bonus.c \
			  ft_printf_number_bonus.c \
			  ft_printf_utils_bonus.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(RM) $(NAME) .bonus
	ar rcs $(NAME) $(OBJS)

bonus: .bonus

.bonus: $(BONUS_OBJS)
	$(RM) $(NAME)
	ar rcs $(NAME) $(BONUS_OBJS)
	touch .bonus

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

%_bonus.o: %_bonus.c ft_printf_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BONUS_OBJS) .bonus

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re
