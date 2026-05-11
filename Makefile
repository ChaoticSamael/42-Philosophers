.PHONY: all, clean, fclean, re, debug

NAME = philo
FLAGS = -Wall -Werror -Wextra
# DEBUG = -g3 -pthread
DEBUG = -g3 -fsanitize=address

all: $(NAME)

SRC = philo_main.c philo_parser.c philo_utils.c philo_time_utils.c \
philo_init.c philo_protected_vars_1.c philo_protected_vars_2.c \
philo_routine.c 

OBJ = $(SRC:%.c=obj/%.o)

$(NAME): $(OBJ)
	cc $^ -o $(NAME) 
#if hide -> @ before command




obj/%.o: %.c
	mkdir -p obj
	cc $(FLAGS) -c $^ -o $@

clean:
	rm -fr $(OBJ) | rm -rf obj/

fclean: clean
	rm -fr $(NAME)

re: fclean all

debug: 
	cc $(FLAGS) $(DEBUG) $(SRC) -o $(NAME)

FORCE:

