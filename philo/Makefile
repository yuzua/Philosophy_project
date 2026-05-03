NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = main.c \
	parse.c \
	init_table.c \
	init_forks.c \
	init_philos.c \
	time_state.c \
	print.c \
	threads.c \
	routine.c \
	eat.c \
	waiter.c \
	meal_state.c \
	monitor.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -pthread -o $(NAME)

%.o: %.c philo.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
