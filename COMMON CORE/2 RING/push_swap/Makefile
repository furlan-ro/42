# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/07 15:41:03 by rfurlan-          #+#    #+#              #
#    Updated: 2025/10/07 16:05:14 by rfurlan-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror -g

# Directories
LIBFT_DIR = libft
FT_PRINTF_DIR = ft_printf
COMMANDS_DIR = commands
SRCS_DIR = srcs
OBJS_DIR = objs

# Libraries
LIBFT = $(LIBFT_DIR)/libft.a
FT_PRINTF = $(FT_PRINTF_DIR)/libftprintf.a

# Source files from commands directory
COMMANDS_SRCS = $(COMMANDS_DIR)/push.c \
                $(COMMANDS_DIR)/reverse_rotate.c \
                $(COMMANDS_DIR)/rotate.c \
                $(COMMANDS_DIR)/sort_small.c \
                $(COMMANDS_DIR)/sort_stacks.c \
                $(COMMANDS_DIR)/sort_utils.c \
                $(COMMANDS_DIR)/swap.c

# Source files from srcs directory
SRCS_FILES = $(SRCS_DIR)/handle_errors.c \
             $(SRCS_DIR)/init_a_to_b.c \
             $(SRCS_DIR)/init_b_to_a.c \
             $(SRCS_DIR)/push_swap.c \
             $(SRCS_DIR)/split.c \
             $(SRCS_DIR)/stack_init.c \
             $(SRCS_DIR)/stack_utils.c

# All source files
SRCS = $(COMMANDS_SRCS) $(SRCS_FILES)

# Object files (maintaining directory structure)
COMMANDS_OBJS = $(COMMANDS_SRCS:$(COMMANDS_DIR)/%.c=$(OBJS_DIR)/commands/%.o)
SRCS_OBJS = $(SRCS_FILES:$(SRCS_DIR)/%.c=$(OBJS_DIR)/srcs/%.o)
OBJS = $(COMMANDS_OBJS) $(SRCS_OBJS)

# Colors
GREEN = \033[0;32m
YELLOW = \033[0;33m
RED = \033[0;31m
BLUE = \033[0;34m
NC = \033[0m

# Rules
all: $(NAME)

$(NAME): $(LIBFT) $(FT_PRINTF) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft -L$(FT_PRINTF_DIR) -lftprintf -o $(NAME)
	@echo "$(GREEN)✓ push_swap compiled successfully!$(NC)"

# Compile objects from commands directory
$(OBJS_DIR)/commands/%.o: $(COMMANDS_DIR)/%.c push_swap.h | $(OBJS_DIR)/commands
	@$(CC) $(CFLAGS) -I$(LIBFT_DIR) -I$(FT_PRINTF_DIR) -c $< -o $@
	@echo "$(YELLOW)Compiling: $<$(NC)"

# Compile objects from srcs directory
$(OBJS_DIR)/srcs/%.o: $(SRCS_DIR)/%.c push_swap.h | $(OBJS_DIR)/srcs
	@$(CC) $(CFLAGS) -I$(LIBFT_DIR) -I$(FT_PRINTF_DIR) -c $< -o $@
	@echo "$(YELLOW)Compiling: $<$(NC)"

# Create object directories
$(OBJS_DIR)/commands:
	@mkdir -p $(OBJS_DIR)/commands

$(OBJS_DIR)/srcs:
	@mkdir -p $(OBJS_DIR)/srcs

# Compile libft
$(LIBFT):
	@echo "$(BLUE)Compiling libft...$(NC)"
	@make -C $(LIBFT_DIR)
	@echo "$(GREEN)✓ libft compiled$(NC)"

# Compile ft_printf
$(FT_PRINTF):
	@echo "$(BLUE)Compiling ft_printf...$(NC)"
	@make -C $(FT_PRINTF_DIR)
	@echo "$(GREEN)✓ ft_printf compiled$(NC)"

# Clean object files
clean:
	@rm -rf $(OBJS_DIR)
	@make clean -C $(LIBFT_DIR)
	@make clean -C $(FT_PRINTF_DIR)
	@echo "$(RED)✗ Object files removed$(NC)"

# Clean everything
fclean: clean
	@rm -f $(NAME)
	@make fclean -C $(LIBFT_DIR)
	@make fclean -C $(FT_PRINTF_DIR)
	@echo "$(RED)✗ Executable removed$(NC)"

# Rebuild everything
re: fclean all

# Norminette check
norm:
	@echo "$(BLUE)Checking norminette...$(NC)"
	@norminette $(COMMANDS_DIR) $(SRCS_DIR) push_swap.h
	@norminette $(LIBFT_DIR)
	@norminette $(FT_PRINTF_DIR)

# Testing rules
test: $(NAME)
	@echo "$(BLUE)========== TESTING PUSH_SWAP ==========$(NC)"
	@echo "$(YELLOW)Test 1: Already sorted$(NC)"
	@./$(NAME) 1 2 3 4 5 || echo "$(GREEN)✓ No output (already sorted)$(NC)"
	@echo "\n$(YELLOW)Test 2: 3 numbers$(NC)"
	@./$(NAME) 2 1 3
	@echo "\n$(YELLOW)Test 3: 5 numbers$(NC)"
	@./$(NAME) 5 4 3 2 1
	@echo "\n$(YELLOW)Test 4: String argument$(NC)"
	@./$(NAME) "3 2 1"

test_100: $(NAME)
	@echo "$(BLUE)Testing with 100 random numbers:$(NC)"
	@ARG=$$(seq 1 100 | shuf | tr '\n' ' '); \
	MOVES=$$(./$(NAME) $$ARG | wc -l); \
	echo "Moves: $$MOVES"; \
	if [ $$MOVES -lt 700 ]; then \
		echo "$(GREEN)✓ Excellent! (< 700 moves)$(NC)"; \
	elif [ $$MOVES -lt 900 ]; then \
		echo "$(YELLOW)○ Good (700-900 moves)$(NC)"; \
	elif [ $$MOVES -lt 1100 ]; then \
		echo "$(YELLOW)○ Acceptable (900-1100 moves)$(NC)"; \
	elif [ $$MOVES -lt 1500 ]; then \
		echo "$(RED)✗ Poor (1100-1500 moves)$(NC)"; \
	else \
		echo "$(RED)✗ Too many moves (> 1500)$(NC)"; \
	fi

test_500: $(NAME)
	@echo "$(BLUE)Testing with 500 random numbers:$(NC)"
	@ARG=$$(seq 1 500 | shuf | tr '\n' ' '); \
	MOVES=$$(./$(NAME) $$ARG | wc -l); \
	echo "Moves: $$MOVES"; \
	if [ $$MOVES -lt 5500 ]; then \
		echo "$(GREEN)✓ Excellent! (< 5500 moves)$(NC)"; \
	elif [ $$MOVES -lt 7000 ]; then \
		echo "$(YELLOW)○ Good (5500-7000 moves)$(NC)"; \
	elif [ $$MOVES -lt 8500 ]; then \
		echo "$(YELLOW)○ Acceptable (7000-8500 moves)$(NC)"; \
	elif [ $$MOVES -lt 11500 ]; then \
		echo "$(RED)✗ Poor (8500-11500 moves)$(NC)"; \
	else \
		echo "$(RED)✗ Too many moves (> 11500)$(NC)"; \
	fi

test_errors: $(NAME)
	@echo "$(BLUE)========== ERROR HANDLING TESTS ==========$(NC)"
	@echo "$(YELLOW)Test: Non-numeric input$(NC)"
	@./$(NAME) 1 2 a 2>&1 || echo "$(GREEN)✓ Error detected$(NC)"
	@echo "\n$(YELLOW)Test: Duplicate numbers$(NC)"
	@./$(NAME) 1 2 3 2 2>&1 || echo "$(GREEN)✓ Error detected$(NC)"
	@echo "\n$(YELLOW)Test: Number > INT_MAX$(NC)"
	@./$(NAME) 2147483648 2>&1 || echo "$(GREEN)✓ Error detected$(NC)"
	@echo "\n$(YELLOW)Test: Number < INT_MIN$(NC)"
	@./$(NAME) -2147483649 2>&1 || echo "$(GREEN)✓ Error detected$(NC)"
	@echo "\n$(YELLOW)Test: Empty argument$(NC)"
	@./$(NAME) "" 2>&1 && echo "$(GREEN)✓ No error (empty ignored)$(NC)" || echo "$(GREEN)✓ Handled correctly$(NC)"

# Show structure
show:
	@echo "$(BLUE)Project structure:$(NC)"
	@echo "push_swap/"
	@echo "├── push_swap.h"
	@echo "├── Makefile"
	@echo "├── $(LIBFT_DIR)/"
	@echo "├── $(FT_PRINTF_DIR)/"
	@echo "├── $(COMMANDS_DIR)/"
	@echo "│   ├── push.c"
	@echo "│   ├── reverse_rotate.c"
	@echo "│   ├── rotate.c"
	@echo "│   ├── sort_small.c"
	@echo "│   ├── sort_stacks.c"
	@echo "│   ├── sort_utils.c"
	@echo "│   └── swap.c"
	@echo "└── $(SRCS_DIR)/"
	@echo "    ├── handle_errors.c"
	@echo "    ├── init_a_to_b.c"
	@echo "    ├── init_b_to_a.c"
	@echo "    ├── push_swap.c (main)"
	@echo "    ├── split.c"
	@echo "    ├── stack_init.c"
	@echo "    └── stack_utils.c"

.PHONY: all clean fclean re norm test test_100 test_500 test_errors show