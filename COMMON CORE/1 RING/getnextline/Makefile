# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/29 15:52:42 by rfurlan-          #+#    #+#              #
#    Updated: 2025/07/29 15:52:44 by rfurlan-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/29 10:00:00 by rfurlan-          #+#    #+#              #
#    Updated: 2025/07/29 10:00:00 by rfurlan-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = gnl_test

CC = cc
CFLAGS = -Wall -Wextra -Werror -D BUFFER_SIZE=42
DEBUGFLAGS = -g -fsanitize=address

SRCS = get_next_line.c \
       get_next_line_utils.c \
       main.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)
	rm -f test*.txt

re: fclean all

# Regras para testar com diferentes BUFFER_SIZE
test1: fclean
	$(CC) $(CFLAGS) -D BUFFER_SIZE=1 $(SRCS) -o $(NAME)
	@echo "Testando com BUFFER_SIZE=1"
	./$(NAME) test1.txt

test10: fclean
	$(CC) $(CFLAGS) -D BUFFER_SIZE=10 $(SRCS) -o $(NAME)
	@echo "Testando com BUFFER_SIZE=10"
	./$(NAME) test1.txt

test1000: fclean
	$(CC) $(CFLAGS) -D BUFFER_SIZE=1000 $(SRCS) -o $(NAME)
	@echo "Testando com BUFFER_SIZE=1000"
	./$(NAME) test1.txt

# Regra para debug com valgrind
debug: fclean
	$(CC) $(CFLAGS) $(DEBUGFLAGS) $(SRCS) -o $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all ./$(NAME) test1.txt

# Cria arquivos de teste
create_tests:
	@echo "Criando arquivos de teste..."
	@echo -n "" > empty.txt
	@echo -n "a" > one_char.txt
	@echo -n "Hello World" > no_newline.txt
	@echo "Primeira linha" > one_line.txt
	@echo "Linha 1\nLinha 2\nLinha 3" > multiple_lines.txt
	@echo "\n\n\n" > only_newlines.txt
	@echo "Lorem ipsum dolor sit amet, consectetur adipiscing elit.\nSed do eiusmod tempor incididunt ut labore et dolore magna aliqua.\nUt enim ad minim veniam, quis nostrud exercitation ullamco laboris." > test1.txt

# Testa todos os arquivos
test_all: create_tests all
	@echo "\n=== Testando arquivo vazio ==="
	./$(NAME) empty.txt
	@echo "\n=== Testando arquivo com um caractere ==="
	./$(NAME) one_char.txt
	@echo "\n=== Testando arquivo sem newline ==="
	./$(NAME) no_newline.txt
	@echo "\n=== Testando arquivo com uma linha ==="
	./$(NAME) one_line.txt
	@echo "\n=== Testando arquivo com múltiplas linhas ==="
	./$(NAME) multiple_lines.txt
	@echo "\n=== Testando arquivo só com newlines ==="
	./$(NAME) only_newlines.txt

# Norminette
norm:
	norminette -R CheckForbiddenSourceHeader *.c *.h

.PHONY: all clean fclean re test1 test10 test1000 debug create_tests test_all norm
