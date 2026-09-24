NAME = codexion
SRCS = parse.c ft_atoi_strict.c utils.c
OBJS = $(SRCS:.c=.o)
FLAG = -Wall -Wextra -Werror -pthread
# FLAG = -Wall -Wextra -Werror

.PHONY: all clean fclean

all: $(NAME)

$(NAME): $(OBJS)
	cc $(FLAG) $(OBJS) -o $(NAME)

%.o: %.c
	cc $(FLAG) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all
