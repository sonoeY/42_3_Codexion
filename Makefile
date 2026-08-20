NAME = codexion
SRCS = main.c
OBJS = $(SRCS:.c=.o)
CC = cc
# FLAG = -Wall -Wextra -Werror -pthread
FLAG = -Wall -Wextra -Werror

.PHONY: all clean fclean

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all
