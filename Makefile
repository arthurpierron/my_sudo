##
## EPITECH PROJECT, 2024
## makefile
## File description:
## day10
##

SRC = sudo.c \

OBJ = $(SRC:.c=.o)

NAME = my_sudo

all:    $(NAME)

CFLAGS = -Wall -W -Wextra -g -lcrypt

$(NAME): $(OBJ)
	gcc -o $(NAME) $(OBJ) $(CFLAGS)

clean:
	rm -f *.o

fclean: clean
	rm -f $(NAME)

re:	fclean all
