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

SRC = main.c minishell_loop.c minishell_loop_utils.c signals.c tokenizer.c tokenizer_utils.c free_tokens.c parser.c parser_utils.c free_cmds.c env_init.c env_list.c env_export.c env_to_array.c free_env.c builtin.c builtin_echo.c builtin_pwd.c builtin_env.c builtin_cd.c builtin_exit.c builtin_export.c builtin_export_utils.c builtin_unset.c expand_cmd.c expand_cmd_utils.c get_var_name.c char_join.c str_join_free.c ft_strndup.c redir.c process_heredocs.c process_heredocs_utils.c get_cmd_path.c exec_utils.c exec_child.c execute_pipeline.c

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

