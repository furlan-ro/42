# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/15 17:18:00 by rfurlan-          #+#    #+#              #
#    Updated: 2025/09/18 16:01:20 by rfurlan-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long
CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

# Directories
LIBFT_DIR = libft
FT_PRINTF_DIR = ft_printf

# MLX Detection - adjust based on your system
ifeq ($(shell test -d minilibx-linux && echo yes), yes)
    MLX_DIR = minilibx-linux
    MLX_LIB = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
    MLX_INC = -I$(MLX_DIR)
else ifeq ($(shell test -d mlx && echo yes), yes)
    MLX_DIR = mlx
    MLX_LIB = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
    MLX_INC = -I$(MLX_DIR)
else
    MLX_DIR = .
    MLX_LIB = -lmlx -lXext -lX11 -lm
    MLX_INC = 
endif

# Source files
SRCS = main.c \
       parsing.c \
       validation.c \
       pathfinding.c \
       movement.c \
       render.c \
       render_utils.c \
       events.c \
       cleanup.c \
       map_utils.c \
       get_next_line.c \
       get_next_line_utils.c

# Object files
OBJS = $(SRCS:.c=.o)

# Libraries
LIBS = -L$(LIBFT_DIR) -lft \
       -L$(FT_PRINTF_DIR) -lftprintf \
       $(MLX_LIB)

# Compilation flags with includes
CFLAGS = -Wall -Wextra -Werror -g $(MLX_INC)

# Rules
all: $(NAME)

$(NAME): $(OBJS)
	@make -C $(LIBFT_DIR)
	@make -C $(FT_PRINTF_DIR)
	@if [ -d "$(MLX_DIR)" ] && [ "$(MLX_DIR)" != "." ]; then make -C $(MLX_DIR); fi
	@$(CC) $(OBJS) $(LIBS) -o $(NAME)
	@echo "✅ so_long compiled successfully!"

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "🔧 Compiled: $<"

clean:
	@rm -f $(OBJS)
	@make clean -C $(LIBFT_DIR)
	@make clean -C $(FT_PRINTF_DIR)
	@echo "🧹 Object files cleaned!"

fclean: clean
	@rm -f $(NAME)
	@make fclean -C $(LIBFT_DIR)
	@make fclean -C $(FT_PRINTF_DIR)
	@echo "🗑️  Executable removed!"

re: fclean all

.PHONY: all clean fclean re