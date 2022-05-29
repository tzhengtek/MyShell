##
## EPITECH PROJECT, 2021
## Makefile
## File description:
## Make nice stuff
##

SRC_ALL		=	len_array					\
				env path my_perror			\
				builtins/cd builtins/env	\
				builtins/history			\
				lex/dynarray lex/lex		\
				builtins/set builtins/unset	\
				builtins/alias builtins/print_aliases \
				builtins/unalias			\
				lex/free					\
				lex/find_token_type			\
				lex/valid_in_curr_word		\
				parse/get_args_from_tokens	\
				parse/separators			\
				parse/find_inst_end			\
				parse/parse					\
				parse/redirect				\
				parse/heredoc				\
				parse/replacements/handle	\
				parse/replacements/variables\
				parse/replacements/escape	\
				parse/replacements/word		\
				parse/replacements/quotes	\
				parse/replacements/handle_alias	\
				parse/replacements/get_alias\
				parse/process				\
				builtins/repeat				\
				parse/replacements/history	\
				parse/replacements/backtick	\
				history/history \
				history/write_history \
				builtins/var_extras			\
				builtins/at_sign			\
				builtins/does_nothing		\

SRC_NT		=	main exec print_status				\
				builtins/exit builtins/clear		\
				fd lex/debug_token					\
				config_file							\
				get_user_input/get_user_input		\
				get_user_input/special_case			\
				get_user_input/delete_char			\
				get_user_input/insert_char			\
				get_user_input/highlight			\
				get_user_input/move_cursor			\
				get_user_input/set_shell_settings	\

SRC_TEST	=	test_replacements	\
				test_my_perror		\
				test_path			\
				test_env			\
				test_builtin_env	\
				test_cd				\
				test_lex			\

SRC_EXEC	=	$(SRC_ALL) $(SRC_NT)

OBJ_EXEC	=	$(SRC_EXEC:%=obj/%.o)
OBJ_TEST	=	$(SRC_TEST:%=obj/tests/%.o) $(SRC_ALL:%=obj/%.g.o)

CFLAGS		=
CPPFLAGS	=	-iquote include -Wall -Wextra -Wno-switch

LIBMY		=	lib/libmy.a

EXEC		=	42sh

TEST		=	unit_tests

all:	$(EXEC)

tests_run:	clean_cov $(TEST)
	./$(TEST)

obj/%.o:	sources/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

obj/%.g.o:	sources/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) --coverage -c -o $@ $<

obj/tests/%.o:	tests/%.c
	@mkdir -p $(@D)
	 $(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

$(EXEC):	$(LIBMY) $(OBJ_EXEC)
	gcc -o $(EXEC) $(OBJ_EXEC) -Llib -lmy

$(TEST):	$(LIBMY) $(OBJ_TEST)
	gcc -o $(TEST) $(OBJ_TEST) -Llib -lmy -lcriterion --coverage

$(LIBMY):
	$(MAKE) -C lib/my

clean_cov:
	find . \( -name "#*#" -or -name "*~" -or -name "*.gcda"  \) -delete

clean:	clean_cov
	find . -name "*.gcno" -delete
	rm -f $(OBJ_EXEC) $(OBJ_TEST)

fclean: clean
	rm -f $(EXEC) $(TEST)

re:	fclean all

debug:		CFLAGS += -g
debug:		fclean all

.PHONY: all tests_run clean_cov clean fclean re debug
