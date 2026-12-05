NAME = codexion
INC	= -I.
SRCS = src/main.c \
		src/parse.c \
		src/init_struct.c \
		src/init_destroy_mtx.c \
		src/thread_routine.c \
		src/thread_routine_monitor.c \
		src/thread_routine_solo.c \
		src/thread_routine_coders.c \
		src/thread_routine_request.c \
		src/thread_routine_log.c \
		src/utils.c
OBJS = $(SRCS:.c=.o)
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

.PHONY: all clean fclean re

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
