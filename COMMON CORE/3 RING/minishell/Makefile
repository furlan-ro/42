# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/20 10:40:54 by gluz-ste          #+#    #+#              #
#    Updated: 2025/12/18 11:09:22 by rfurlan-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME := minishell
CC := cc
CFLAGS := -Wall -Wextra -Werror -Iincludes -fPIE

SRC_DIR := src
SRC := \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/signals.c \
	$(SRC_DIR)/environment/env_stub.c \
	$(SRC_DIR)/environment/env_utils.c \
	$(SRC_DIR)/environment/env_management.c \
	$(SRC_DIR)/environment/exit_status.c \
	$(SRC_DIR)/parsing/parser.c \
	$(SRC_DIR)/parsing/tokenizer_utils.c \
	$(SRC_DIR)/parsing/token_creation.c \
	$(SRC_DIR)/parsing/token_extract.c \
	$(SRC_DIR)/parsing/token_extract_quoted.c \
	$(SRC_DIR)/parsing/tokenizer.c \
	$(SRC_DIR)/parsing/tokenizer_process.c \
	$(SRC_DIR)/parsing/parser_utils.c \
	$(SRC_DIR)/parsing/cmd_builder.c \
	$(SRC_DIR)/parsing/cmd_builder_utils.c \
	$(SRC_DIR)/parsing/cmd_builder_redir.c \
	$(SRC_DIR)/parsing/free_utils.c \
	$(SRC_DIR)/parsing/variable_expansion.c \
	$(SRC_DIR)/parsing/variable_expansion_utils.c \
	$(SRC_DIR)/validations/validation_utils.c \
	$(SRC_DIR)/builtins/builtins_env.c \
	$(SRC_DIR)/builtins/builtins_manager.c \
	$(SRC_DIR)/builtins/builtins_navigation.c \
	$(SRC_DIR)/builtins/builtins_exit.c \
	$(SRC_DIR)/builtins/builtins_simple.c \
	$(SRC_DIR)/execution/execution.c \
	$(SRC_DIR)/execution/execution_utils.c \
	$(SRC_DIR)/execution/execution_helpers.c \
	$(SRC_DIR)/execution/execution_fork.c \
	$(SRC_DIR)/execution/execution_command.c \
	$(SRC_DIR)/execution/pipe_execution.c \
	$(SRC_DIR)/execution/pipeline_utils.c \
	$(SRC_DIR)/execution/pipeline_helpers.c \
	$(SRC_DIR)/execution/pipe_utils.c \
	$(SRC_DIR)/execution/redirections.c

OBJ := $(SRC:.c=.o)

LIBFT_DIR := includes/libft
LIBFT := $(LIBFT_DIR)/libft.a

# Readline flags
RL_LIBS := -lreadline

# Colors
CYAN = \033[0;36m
GREEN = \033[0;32m
YELLOW = \033[1;33m
BLUE = \033[0;34m
MAGENTA = \033[0;35m
RED = \033[0;31m
BOLD = \033[1m
RESET = \033[0m

# Progress
TOTAL_FILES := $(words $(SRC))
CURRENT_FILE = 0

# ASCII Art
define HEADER
$(CYAN)
╔══════════════════════════════════════════════════════════════════════╗
║                                                                      ║
║   $(BOLD)$(YELLOW)███╗   ███╗██╗███╗   ██╗██╗███████╗██╗  ██╗███████╗██╗     ██╗$(RESET)$(CYAN)     ║
║   $(BOLD)$(YELLOW)████╗ ████║██║████╗  ██║██║██╔════╝██║  ██║██╔════╝██║     ██║$(RESET)$(CYAN)     ║
║   $(BOLD)$(YELLOW)██╔████╔██║██║██╔██╗ ██║██║███████╗███████║█████╗  ██║     ██║$(RESET)$(CYAN)     ║
║   $(BOLD)$(YELLOW)██║╚██╔╝██║██║██║╚██╗██║██║╚════██║██╔══██║██╔══╝  ██║     ██║$(RESET)$(CYAN)     ║
║   $(BOLD)$(YELLOW)██║ ╚═╝ ██║██║██║ ╚████║██║███████║██║  ██║███████╗███████╗███████╗$(RESET)$(CYAN)║
║   $(BOLD)$(YELLOW)╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝$(RESET)$(CYAN)║
║                                                                      ║
║              $(MAGENTA)Your own little bash reimplementation$(RESET)$(CYAN)                   ║
║                                                                      ║
╚══════════════════════════════════════════════════════════════════════╝
$(RESET)
endef
export HEADER

define SUCCESS
$(GREEN)
╔══════════════════════════════════════════════════════════════════════╗
║                                                                      ║
║                 $(BOLD)COMPILATION SUCCESSFUL!$(RESET)$(GREEN)                              ║
║                                                                      ║
║            $(CYAN)./$(NAME)$(GREEN) to start your shell                           ║
║                                                                      ║
║   $(YELLOW)Features: pipes | redirections | builtins | variables$(RESET)$(GREEN)              ║
║                                                                      ║
╚══════════════════════════════════════════════════════════════════════╝
$(RESET)
endef
export SUCCESS

# Rules
all: header $(NAME) success

header:
	@clear
	@echo "$$HEADER"
	@echo "$$SHELL_ART"
	@echo "$(CYAN)══════════════════════════════════════════════════════════════════════$(RESET)"
	@echo ""

$(LIBFT):
	@printf "$(YELLOW)Building libft...$(RESET) "
	@$(MAKE) -C $(LIBFT_DIR) > /dev/null 2>&1
	@printf "$(GREEN)Done!$(RESET)\n"

$(NAME): $(LIBFT) $(OBJ)
	@echo ""
	@echo "$(MAGENTA)══════════════════════════════════════════════════════════════════════$(RESET)"
	@printf "$(YELLOW)Linking objects...$(RESET) "
	@$(CC) $(CFLAGS) -o $@ $(OBJ) $(LIBFT) $(RL_LIBS)
	@printf "$(GREEN)Done!$(RESET)\n"

%.o: %.c
	@$(eval CURRENT_FILE=$(shell echo $$(($(CURRENT_FILE)+1))))
	@printf "$(CYAN)[%2d/$(TOTAL_FILES)]$(RESET) Compiling $(BLUE)%-50s$(RESET) " $(CURRENT_FILE) "$<"
	@$(CC) $(CFLAGS) -c $< -o $@ 2>&1 && printf "$(GREEN)OK$(RESET)\n" || (printf "$(RED)FAIL$(RESET)\n" && exit 1)

success:
	@echo ""
	@echo "$$SUCCESS"

clean:
	@echo "$(RED)Removing object files...$(RESET)"
	@rm -f $(OBJ)
	@$(MAKE) -C $(LIBFT_DIR) clean > /dev/null 2>&1
	@echo "$(GREEN)Clean complete!$(RESET)"

fclean: clean
	@echo "$(RED)Removing $(NAME)...$(RESET)"
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean > /dev/null 2>&1
	@echo "$(GREEN)Full clean complete!$(RESET)"

re: fclean all

.PHONY: all header success clean fclean re