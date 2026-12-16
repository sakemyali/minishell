# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/27 19:21:42 by yarikawa          #+#    #+#              #
#    Updated: 2026/05/10 11:57:25 by yarikawa         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
LIBFT = libft/libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror
INC = -Iinclude -Ilibft

SRC_DIR = src
OBJ_DIR = obj

SRC = src/main.c src/banner.c src/minishell_loop.c src/minishell_loop_utils.c \
      src/lexer/tokenizer.c src/lexer/tokenizer_utils.c src/lexer/free_tokens.c \
      src/parser/parser.c src/parser/parser_utils.c src/parser/free_cmds.c \
      src/expand/expand_cmd.c src/expand/expand_cmd_utils.c src/expand/get_var_name.c \
      src/heredoc/process_heredocs.c src/heredoc/process_heredocs_utils.c \
      src/exec/execute_pipeline.c src/exec/exec_pipeline.c src/exec/exec_child.c \
      src/exec/exec_utils.c src/exec/get_cmd_path.c src/exec/redir.c \
      src/builtin/builtin.c src/builtin/builtin_echo.c src/builtin/builtin_cd.c \
      src/builtin/builtin_pwd.c src/builtin/builtin_exit.c src/builtin/builtin_export.c \
      src/builtin/builtin_export_utils.c src/builtin/builtin_unset.c src/builtin/builtin_env.c \
      src/env/env_init.c src/env/env_list.c src/env/env_export.c src/env/env_to_array.c \
      src/env/free_env.c \
      src/signals/signals.c \
      src/utils/char_join.c src/utils/str_join_free.c src/utils/ft_strndup.c

OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	make -C libft
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -lreadline -lhistory -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

