/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 17:10:55 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/10 10:46:44 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <unistd.h>

/* Token types */
typedef enum e_token_type
{
	TOK_WORD,
	TOK_PIPE,
	TOK_REDIR_IN,
	TOK_REDIR_OUT,
	TOK_REDIR_APP,
	TOK_REDIR_HDOC
}					t_token_type;

/* Redirection types */
typedef enum e_redir_type
{
	R_IN,
	R_OUT,
	R_APP,
	R_HDOC
}					t_redir_type;

/* Token structure */
typedef struct s_token
{
	t_token_type	type;
	char			*value;
	struct s_token	*next;
}					t_token;

/* Redirection structure */
typedef struct s_redir
{
	t_redir_type	type;
	char			*target;
	struct s_redir	*next;
}					t_redir;

/* Pipe execution context */
typedef struct s_pipe_ctx
{
	int				**pipes;
	pid_t			*pids;
	int				cmd_index;
	int				num_cmds;
	char			**env;
}					t_pipe_ctx;

/* Command structure */
typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	struct s_cmd	*next;
}					t_cmd;

/* Environment helpers */
char				**init_env(char **envp);
void				clear_env_vars(char **env);
int					count_env_vars(char **env);
char				**allocate_new_env(char **old_env, int new_size);
char				*create_env_string(char *name, char *value);

int					is_valid_identifier(char *name);
int					is_numeric_string(char *str);

/* Signal handling */
void				handle_sigint(int sig);
void				handle_sigquit(int sig);
void				init_signals(void);
void				reset_signals(void);
void				ignore_signals(void);

/* Parsing functions */
t_cmd				*parse_line(const char *input, int *syntax_error,
						char **env);
void				debug_print_cmds(t_cmd *cmds);
void				free_cmds(t_cmd **cmds);
void				free_tokens(t_token **tokens);

/* Tokenizer utilities */
int					is_whitespace(char c);
int					is_quote(char c);
int					is_operator(char c);
int					is_special_char(char c);

/* Token creation */
t_token				*create_token(t_token_type type, char *value);
void				add_token_at_end_of_stack(t_token **head,
						t_token *new_token);
t_token_type		get_operator_type(const char *str, int *len);
char				*extract_word(const char *str, int *len);
char				*extract_quoted(const char *str, int *len);
char				*extract_and_expand_quoted(const char *str, int *len,
						char **env);

/* Tokenizer */
t_token				*tokenize(const char *input, char **env);
int					process_token(const char *input, int *i, t_token **tokens,
						char **env);
int					process_operator(const char *input, int *i,
						t_token **tokens, char **env);
int					process_word_complete(const char *input, int *i,
						t_token **tokens, char **env);

/* Parser utilities */
int					count_words_until_pipe(t_token *tokens);
int					validate_syntax(t_token *tokens);
t_cmd				*create_cmd(void);
void				add_cmd_back(t_cmd **head, t_cmd *new_cmd);

/* Command builder */
t_cmd				*build_cmd_from_tokens(t_token **tokens);
t_cmd				*build_all_cmds(t_token *tokens);

/* Environment management (returns new env pointer if modified) */
char				**set_env_var(char **env, char *name, char *value);
char				**unset_env_var(char **env, char *name);
int					find_env_var_index(char **env, char *name);

/* Built-ins */
int					builtin_echo(char **args);
int					builtin_cd(char **args, char ***env);
int					builtin_pwd(void);
int					builtin_export(char **args, char ***env);
int					builtin_unset(char **args, char ***env);
int					builtin_env(char **env);
int					builtin_exit(char **args, char **env);
int					execute_builtin(char **args, char ***env);
int					is_builtin(char *command);

/* Execution functions */
char				*find_command_path(char *command, char **env);
int					execute_external_command(char **args, char **env);
int					handle_child_process(char *command_path, char **args,
						char **env);
int					handle_parent_process(pid_t pid, char *command_path);
int					handle_fork_error(char *command_path);
int					check_command_error(char *command);
int					handle_command_not_found(char *command);
int					fork_and_execute(char *command_path, char **args,
						char **env);
int					execute_command(char **args, char **env);
int					execute_pipeline(t_cmd *cmds, char **env);
int					execute_multi_cmd_pipeline(t_cmd *cmds, char **env);
int					apply_redirections(t_redir *redirs);
int					count_commands(t_cmd *cmds);
void				close_pipes(int **pipes, int num_pipes);
void				free_pipes(int **pipes, int num_pipes);
int					**create_pipes(int num_pipes);
void				add_redir_back(t_redir **head, t_redir *new_redir);
char				**allocate_argv(int word_count);
int					process_word_token(t_cmd *cmd, t_token **curr, int *i);
int					process_redir_token(t_cmd *cmd, t_token **curr);
int					execute_fork_loop(t_cmd *cmds, t_pipe_ctx *ctx);

/* Main helpers */
void				execute_ast(t_cmd *ast, char ***env);
int					process_input(char *input, char ***env);
void				handle_signals(char ***env);
void				shell_loop(char ***env);

/* Variable expansion */
char				*expand_variables(char *str, char **env);

/* Exit status management */
void				update_exit_status(char ***env, int status);
char				*get_exit_status(char **env);
void				init_exit_status(char ***env);

/* Variable expansion helpers */
char				*get_var_value(char *var_name, char **env);
int					get_var_name_len(char *str);
char				*extract_var_name(char *str, int start, int len);
int					find_next_dollar(char *str, int start);
char				*build_result(char *orig, char *replacement, int start,
						int end);

#endif