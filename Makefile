##
## EPITECH PROJECT, 2025
## piscine
## File description:
## Makefile
##

NAME	=	setting_up

SRC		=	main.c \
        	read_map.c \
        	generate_map.c \
        	find_square.c \
        	print_map.c \
			free_map.c \
			utils.c \

OBJ		=	$(SRC:.c=.o)

all:	$(NAME)

$(NAME):	$(OBJ)
	epiclang -Wall -Wextra $(OBJ) -Iinclude -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
