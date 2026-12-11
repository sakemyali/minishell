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

SRC = main.c banner.c tokenizer.c tokenizer_utils.c \
      parser.c parser_utils.c \
      execute_pipeline.c exec_pipeline.c exec_utils.c exec_child.c \
      builtin.c builtin_echo.c builtin_cd.c builtin_pwd.c builtin_exit.c builtin_export.c builtin_unset.c builtin_env.c builtin_export_utils.c \
      minishell_loop.c minishell_loop_utils.c \
      env_init.c env_list.c env_export.c env_to_array.c \
      expand_cmd.c expand_cmd_utils.c \
      get_var_name.c get_cmd_path.c \
      str_join_free.c \
      char_join.c \
      process_heredocs.c process_heredocs_utils.c \
      free_cmds.c free_tokens.c free_env.c \
      redir.c \
      signals.c \
      ft_strndup.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	make -C libft
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -lreadline -lhistory -o $(NAME)

clean:
	rm -f $(OBJ)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

