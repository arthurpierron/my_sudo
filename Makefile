##
## EPITECH PROJECT, 2024
## makefile
## File description:
## day10
##

SRC = sudo.c \
	  parse_sudoers.c \
	  my_str_to_word_array.c \
	  my_strlen.c \
	  my_strncpy.c \
	  handle_password.c \
	  exec.c \
	  handle_flags.c \

OBJ = $(SRC:.c=.o)

NAME = my_sudo

all:    $(NAME)

CFLAGS = -Wall -W -Wextra -lcrypt

$(NAME): $(OBJ)
	gcc -o $(NAME) $(OBJ) $(CFLAGS)

clean:
	rm -f *.o

fclean: clean
	rm -f $(NAME)

re:	fclean all

bin:	$(OBJ)
		gcc -o test $(OBJ) $(CFLAGS)
		sudo chown root:root test
		sudo chmod u+s ./test
