/*
** EPITECH PROJECT, 2022
** 42sh
** File description:
** delete_char
*/

void delete_end(char *line, int *len)
{
    line[*len - 1] = '\0';
    *len -= 1;
    printf("\033[1D");
    printf(" ");
    printf("\033[1D");
}

void delete_middle(char *line, int *len)
{
    int i = 0;

    while (i < *len - 1)
        i++;
    *len += 1;
    printf("\033[1D");
    // printf("Y");
    for (; i < *len + 2; i++) {
        printf("%c", line[i + 1]);
        line[i - 2] = line[i + 1];
    }
    printf("%c", ' ');
    printf("\033[4D");
    line[i - 1] = '\0';
    *len -= 1;
}

void delete_char(char *line, int *len)
{
    if (*len == 0)
        return;
    if (*len == strlen(line)) {
        delete_end(line, len);
    } else {
        delete_middle(line, len);
    }
}
