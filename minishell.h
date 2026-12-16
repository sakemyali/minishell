/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yarikawa <yarikawa@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 19:21:51 by yarikawa          #+#    #+#             */
/*   Updated: 2026/05/29 20:19:49 by yarikawa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <errno.h>
# include <ctype.h>
# include "libft/libft.h"

extern volatile sig_atomic_t	g_signal;

typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_APPEND,
	T_HEREDOC
}	t_token_type;

typedef struct s_token
{
	char			*value;
	t_token_type	type;
	struct s_token	*next;
}	t_token;

typedef struct s_redir
{
	t_token_type	type;
	int				heredoc_fd;
	int				quoted;
	char			*file;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	char			**argv;
	t_redir			*redir;
	int				*quoted;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_expand
{
	int		i;
	char	quote;
}	t_expand;

typedef struct s_shell
{
	t_env	*env;
	int		last_status;
	t_cmd	*current_cmds;
	int		should_exit;
}	t_shell;

t_token	*new_token(char *value, t_token_type type);
void	add_token(t_token **list, t_token *new);
t_token	*tokenize(char *input);
t_cmd	*parse_command(t_token *tok);
t_cmd	*new_cmd(void);
t_cmd	*parse_pipeline(t_token *tok, t_shell *shell);
void	add_cmd(t_cmd **list, t_cmd *new);
t_cmd	*parse_single_command(t_token **tok);
void	execute_pipeline(t_cmd *cmds, t_shell *shell);
int		is_builtin(char *cmd);
int		exec_builtin(t_cmd *cmd, t_shell *shell);
int		builtin_echo(t_cmd *cmd, t_shell *shell);
int		builtin_pwd(t_cmd *cmd, t_shell *shell);
int		builtin_cd(t_cmd *cmd, t_shell *shell);
int		builtin_export(t_cmd *cmd, t_shell *shell);
void	exec_pipeline_fork(t_cmd *cmds, t_shell *shell);
int		builtin_unset(t_cmd *cmd, t_shell *shell);
int		builtin_env(t_cmd *cmd, t_shell *shell);
int		builtin_exit(t_cmd *cmd, t_shell *shell);
void	minishell_loop(t_shell *shell);
t_env	*init_env(char **envp);
t_env	*env_new(char *key, char *value);
void	env_add_back(t_env **env, t_env *new);
t_env	*create_env_node(char *str);
char	*ft_strdup(const char *src);
int		ft_isdigit(int c);
void	free_env_node(t_env *env);
void	env_remove_one(t_env **env, char *key);
void	env_set(t_env **env, char *key, char *value);
int		ft_strcmp(char *s1, char *s2);
void	print_export(t_env *env);
char	*env_get(t_env *env, char *key);
void	expand_cmd(t_cmd *cmd, t_shell *shell);
char	*expand_var(char *str, t_shell *shell);
char	*get_var_name(char *str, int *i);
char	*expand_heredoc_line(char *line, t_shell *shell);
char	*str_join_free(char *s1, char *s2);
char	*char_join(char *s, char c);
char	*remove_quotes(char *str);
void	sigint_prompt(int sig);
char	**env_to_array(t_env *env);
char	*get_cmd_path(char *cmd, t_env *env);
int		process_heredocs(t_cmd *cmds, t_shell *shell);
void	free_cmds(t_cmd *cmds);
t_redir	*new_redir(int type, char *file);
void	add_redir(t_cmd *cmd, t_redir *redir);
void	free_tokens(t_token *tokens);
void	free_env(t_env *env);
void	set_signal(int sig, void (*handler)(int));
int		is_space(char c);
void	setup_execution_signals(void);
char	*read_input(void);
int		process_line(char *line, t_shell *shell);
int		handle_quote(char *str, int *i, char *quote);
int		handle_exit_status(int *i, t_shell *shell, char **result);
int		handle_variable(char *str, int *i, t_shell *shell, char **result);
int		handle_dollar(char *str, t_expand *st, t_shell *shell, char **result);
void	heredoc_sigint(int sig);
int		heredoc_child(t_redir *r, int fd, t_shell *shell);
int		open_heredoc_file(int *rfd);
void	update_fds(int *in_fd, int *pipe_fd, t_cmd *cur);
void	setup_prompt_signals(void);
void	setup_child_signals(void);
void	close_heredocs(t_redir *r);
void	exec_child_process(t_cmd *cur, int in_fd, int *pipe_fd, t_shell *shell);
char	*ft_strndup(const char *s, size_t n);
void	free_split(char **arr);
int		apply_redirections(t_cmd *cmd);
int		add_arg(t_cmd *cmd, char *value);
int		export_var(t_shell *shell, char *str);
void	print_banner(void);

#endif