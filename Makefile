##
## EPITECH PROJECT, 2021
## Solostumper 6
## File description:
## Makefile
##

NAME	=	gameoflife

SRC	=	src/main.c\
		src/map_creator.c\
		src/game_of_life.c\
		src/file_to_string.c

OBJ	=	$(SRC:.c=.o)

CFLAGS	=	-I ./include/

$(NAME):	$(OBJ)
			gcc $(OBJ) -o $(NAME) -g3

all:	$(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all
