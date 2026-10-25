NAME = codexion
INC	= -I inc
SRCS = src/main.c \
		src/parse.c \
		src/init.c \
		src/pthread.c \
		src/thread_operation.c \
		src/utils.c
OBJS = $(SRCS:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
# CC = gcc
# CFLAGS = -g -O0 -pthread

.PHONY: all clean fclean

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all
