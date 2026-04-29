NAME = minishell
LIBFT = libft_updated/libft.a

CC = cc
CFLAGS = -Wall -Wextra -Werror -g
LDFLAGS = -lreadline -lhistory -no-pie

BUILD_DIR = .build

SRCS_ROOT = main.c init.c free.c
SRCS_PARSE = parse.c parse_utils.c parse_utils_2.c parse_utils_3.c parse_utils_4.c parse_utils_5.c parse_utils_6.c remove_spaces.c quotes.c check_input1.c expand.c
SRCS_ENV = env.c env_utils.c env_utils_1.c
SRCS_BUILTINS = cd.c echo.c exit.c export.c export_sort.c pwd.c unset.c builtins_utils.c
SRCS_EXECUTOR = apply_redirections.c redir_in.c redir_out.c redir_append.c redir_heredoc.c heredoc_init.c heredoc_process.c heredoc_setup.c builtin_executor.c path_utils.c find_path.c check_access.c get_path_cmd.c exec_multiple.c exec_child.c exec_external.c signals.c single_command.c

SRCS = $(SRCS_ROOT) \
       $(addprefix parse/,$(SRCS_PARSE)) \
       $(addprefix env/,$(SRCS_ENV)) \
       $(addprefix builtins/,$(SRCS_BUILTINS)) \
       $(addprefix executor/,$(SRCS_EXECUTOR))

OBJS = $(SRCS:.c=.o)
OBJS := $(addprefix $(BUILD_DIR)/, $(OBJS))

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBFT) $(LDFLAGS)

$(LIBFT):
	$(MAKE) -C libft_updated

# Pattern rules for subdirectories
$(BUILD_DIR)/parse/%.o: parse/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -I.. -c $< -o $@

$(BUILD_DIR)/env/%.o: env/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -I.. -c $< -o $@

$(BUILD_DIR)/builtins/%.o: builtins/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -I.. -c $< -o $@

$(BUILD_DIR)/executor/%.o: executor/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -I.. -c $< -o $@

# Root level .c files
$(BUILD_DIR)/main.o: main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -c $< -o $@

$(BUILD_DIR)/init.o: init.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -c $< -o $@

$(BUILD_DIR)/free.o: free.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I. -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)/parse $(BUILD_DIR)/env $(BUILD_DIR)/builtins $(BUILD_DIR)/executor

valgrind: 
	@echo "{\n   leak readline\n   Memcheck:Leak\n...\n   fun:readline\n}\n{\n   leak add_history\n   Memcheck:Leak\n...\n   fun:add_history\n}" > readline.supp
	@valgrind --suppressions=readline.supp --leak-check=full -s --show-leak-kinds=all --track-fds=yes ./$(NAME)

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all
