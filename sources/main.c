/*
** EPITECH PROJECT, 2022
** minishell
** File description:
** main
*/

#include "my.h"
#include "mysh.h"
#include "lex.h"

#include <termios.h>
#include <ncurses.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

static void free_tokens(struct lex_token *tokens)
{
    for (int i = 0; tokens[i].word; i++)
        free(tokens[i].word);
    free(tokens);
}

#include <sys/types.h>
#include <sys/wait.h>

bool mainloop(int *laststatus, struct tab_var *tab)
{
    char *line = NULL;
    size_t linesize = 0;
    bool ret;
    struct lex_token *tokens;
    int c;
    int len = 0;

    // static struct termios oldt, newt;
    // tcgetattr( STDIN_FILENO, &oldt);
    // newt = oldt;
    // newt.c_lflag |= ~(ICANON);
    // newt.c_lflag |= ~(ECHO);
    // tcsetattr( STDIN_FILENO, TCSANOW, &newt);

// no echo
// ioctl
// settm
// ecrit plus dans le terminal
// appuyer sur une tcgetattr(STDIN)FI:
// how to avoid pressoing entre with getchar for readinga single char

// cannonic -> \n
// pas de echo

    if (isatty(0)) {
        my_putstr("$> ");
        // while (1) {
        //     // printf("??????\n");
        //     c = getchar();
        //     if (line != NULL)
        //         len = strlen(line);
        //     // if (c == '^' && getchar() == 'D')
        //     //     return false;

        //     // if (c == 033) {
        //     //     if (getchar() == '[' && getchar() == 'D')
        //     //         printf("\033[1D");
        //     //     if (getchar() == '[' && getchar() == 'C')
        //     //         printf("\033[1D");
        //     //     continue;
        //     // }
        //     if (c == EOF)
        //         return false;
        //     if (c == 10)
        //         break;
        //     printf("%c", c);
        //     if (line != NULL)
        //         len = strlen(line);
        //     line = realloc(line, sizeof(char) * (len + 2));
        //     line[len] = c;
        //     line[len + 1] = '\0';
        //     ret = 1;
        //     // // printf("111\n");
        //     // // my_putchar(c);
        //     // printf("\033[1D");
        // }
        // sleep(2);


        // work without arrow

    }
//  else {
    // }
        ret = getline(&line, &linesize, stdin) != -1;
    // printf("%s\n", line);
    if (ret) {
        tokens = lex_line(line);
        if (handle_replacements(tokens, laststatus, *tab)) {
            free(line);
            free_tokens(tokens);
            return ret;
        }
        parse_exec_tokens(tokens, laststatus, -1, tab);
        free_tokens(tokens);
    }
    free(line);
    return ret;
}

int main(void)
{
    int laststatus = 0;
    struct tab_var tab = {NULL, 0};

    // static struct termios oldt, newt;
    // tcgetattr( STDIN_FILENO, &oldt);
    // newt = oldt;
    // newt.c_lflag |= ~(ICANON);
    // newt.c_lflag |= ~(ECHO);
    // tcsetattr( STDIN_FILENO, TCSANOW, &newt);

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    while (mainloop(&laststatus, &tab));
    if (isatty(0))
        my_putstr("exit\n");
    // tcsetattr( STDIN_FILENO, TCSANOW, &oldt);
    return laststatus;
}
