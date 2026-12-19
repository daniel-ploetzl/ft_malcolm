NAME	= ft_malcolm

CC		= cc
CFLAGS	= -Werror -Wall -Wextra -pedantic

SRC_DIR	=	src/
OBJ_DIR	=	obj/
INC		=	-I ./inc
HEADER 	=	inc/network.h

SRC		=	main.c \
			parser.c \
			spoofer.c \

SRCS	=	$(addprefix $(SRC_DIR), $(SRC))
OBJS	=	$(patsubst $(SRC_DIR)%, $(OBJ_DIR)%, $(SRCS:.c=.o))

MAKEFLAGS	+= --jobs

all: $(NAME)

$(NAME) : $(OBJS)
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(INC)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c $(HEADER) Makefile | $(OBJ_DIR)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
