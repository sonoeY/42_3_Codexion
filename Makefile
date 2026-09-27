NAME = codexion
INC	= -I.
SRCS = src/main.c \
		src/parse.c \
		src/utils.c
OBJS = $(SRCS:.c=.o)
FLAG = -Wall -Wextra -Werror -pthread

.PHONY: all clean fclean

all: $(NAME)

$(NAME): $(OBJS)
	cc $(FLAG) $(OBJS) -o $(NAME)

%.o: %.c
	cc $(FLAG) $(INC) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all
