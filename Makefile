NAME = codexion
INC	= -I inc
SRCS = src/main.c \
		src/parse.c \
		src/init_struct.c \
		src/init_destroy_mtx.c \
		src/thread_run.c \
		src/thread_log.c \
		src/thread_coder_routine.c \
# 		src/thread_dongles.c \
# 		src/dongle_queue.c \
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
# debug: CFAGS += -g -O0 -fsanitize=address
# debug: all

re: fclean all
