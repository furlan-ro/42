# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/17 14:00:24 by rfurlan-          #+#    #+#              #
#    Updated: 2025/12/01 16:48:58 by rfurlan-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -g
RM = rm -f

SRC_DIR = src
INC_DIR = includes
OBJ_DIR = obj

# Colors
ORANGE = \033[38;5;208m
GREEN = \033[0;32m
YELLOW = \033[1;33m
CYAN = \033[0;36m
MAGENTA = \033[0;35m
BOLD = \033[1m
RESET = \033[0m

# Files
SRC_FILES = main.c \
            helpers.c \
            input_handler.c \
            dinner_setup.c \
            dinner_cleanup.c \
            lock_setup.c \
            thinker_routine.c \
            thinker_behavior.c \
            watchdog.c

SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS = $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))

TOTAL := $(words $(SRC_FILES))
CURRENT := 0

# Art
define TITLE
$(ORANGE)$(BOLD)
 ██████╗ ██╗  ██╗██╗██╗      ██████╗ ███████╗ ██████╗ ██████╗ ██╗  ██╗███████╗██████╗ ███████╗
 ██╔══██╗██║  ██║██║██║     ██╔═══██╗██╔════╝██╔═══██╗██╔══██╗██║  ██║██╔════╝██╔══██╗██╔════╝
 ██████╔╝███████║██║██║     ██║   ██║███████╗██║   ██║██████╔╝███████║█████╗  ██████╔╝███████╗
 ██╔═══╝ ██╔══██║██║██║     ██║   ██║╚════██║██║   ██║██╔═══╝ ██╔══██║██╔══╝  ██╔══██╗╚════██║
 ██║     ██║  ██║██║███████╗╚██████╔╝███████║╚██████╔╝██║     ██║  ██║███████╗██║  ██║███████║
 ╚═╝     ╚═╝  ╚═╝╚═╝╚══════╝ ╚═════╝ ╚══════╝ ╚═════╝ ╚═╝     ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝╚══════╝
$(RESET)
              $(MAGENTA)🧠 The Dining Philosophers Problem 🍝$(RESET)

                   $(YELLOW)🧔     🍴     🧔     🍴     🧔$(RESET)
                    $(CYAN)\\           |          /$(RESET)
                     $(CYAN)\\    $(MAGENTA)🍝$(CYAN)    |    $(MAGENTA)🍝$(CYAN)   /$(RESET)
                      $(CYAN)\\         |        /$(RESET)
                       $(GREEN)💤      💭      💤$(RESET)

endef
export TITLE

# Rules
all: banner $(NAME) done

banner:
	@clear
	@echo "$$TITLE"

$(NAME): $(OBJS)
	@printf "\n$(YELLOW)⚡ Linking...$(RESET) "
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@printf "$(GREEN)Done!$(RESET)\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@$(eval CURRENT=$(shell echo $$(($(CURRENT)+1))))
	@printf "$(CYAN)[%2d/%2d]$(RESET) %-40s " $(CURRENT) $(TOTAL) "$(notdir $<)"
	@$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@ 2>&1 && printf "$(GREEN)✓$(RESET)\n" || (printf "$(RED)✗$(RESET)\n"; exit 1)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

done:
	@echo ""
	@echo "$(GREEN)$(BOLD)✨ Compilation successful!$(RESET)"
	@echo "$(CYAN)Run: ./$(NAME) 5 800 200 200$(RESET)"
	@echo ""

clean:
	@$(RM) -r $(OBJ_DIR)
	@echo "$(GREEN)✓ Objects cleaned$(RESET)"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(GREEN)✓ $(NAME) removed$(RESET)"

re: fclean all

.PHONY: all banner done clean fclean re