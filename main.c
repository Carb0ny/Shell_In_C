#include <stdio.h>
#include <string.h>
#include <stdlib.h>


void shellcode();
char *read_line(void);
char **split_line(char *line);
int execute(char **args);

int main(int argc, char **argv){
    shellcode();
    return 0;

}

void shellcode(){
    char *line;
    char **args;
    int status;
    do
    {
        printf("shell> ");
        line = read_line();
        args = split_line(line);
        status = execute(args);

        free(line);
        free(args);
    } while (status);

}

char *read_line(void)
{
    int buff_size = 1024;
    char *buffer = malloc(sizeof(char)*buff_size);
    int c = 0;
    int position = 0;
    while(1)
    {
        c = getchar();
        if(c == EOF || c == '\n')
        {
            buffer[position] = '\0';
            return buffer;
        }
        else
        {
            buffer[position] = c;
        }
        position++;
        if(position >= buff_size)
        {
            buff_size += buff_size;
            buffer = realloc(buffer, sizeof(char)*buff_size);
        }
    }
}

#define deli " \t\r\n\a"
char **split_line(char *line)
{
    char *token = NULL;
    char **tokens = malloc(1024);
    token = strtok(line, deli);
    int position = 0;
    while(token != NULL)
    {
        tokens[position] = token;
        position++;
        token = strtok(NULL, deli);
    }
    tokens[position] = NULL;
    return tokens;
}

int execute(char **args)
{
    int i = 0;
    while(args[i])
    {
        printf("%s\n", args[i]);
        i++;
    }
    return 1;
}