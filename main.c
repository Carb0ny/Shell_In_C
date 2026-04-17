#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>
#define _GNU_SOURCE

void shellcode();
char *read_line(void);
char **split_line(char *line);
int execute(char **args);

int main(int argc, char **argv){
    shellcode();
    return 0;

}

void shellcode(){
    printf("Welcome to Carb0ny's shell in C\n");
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
#define tokens_size 1024
char **split_line(char *line)
{
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    int buff_size = tokens_size;
    char *token = NULL;
    char **tokens = malloc(sizeof(char*)*buff_size);
    if (!tokens)
    {
        fprintf(stderr, "shell: allocation error\n");
        exit(EXIT_FAILURE);
    }
    token = strtok(line, deli);
    int position = 0;
    while(token != NULL)
    {
        tokens[position] = token;
        position++;
        if(position >= buff_size)
        {
            buff_size += tokens_size;
            tokens = realloc(tokens, sizeof(char*)*buff_size);
            if (!tokens)
            {
                fprintf(stderr, "shell: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
        token = strtok(NULL, deli);
    }
    tokens[position] = NULL;
    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Time taken to split line: %f seconds\n", time_taken);
    return tokens;
}

int execute(char **args)
{
    if(args[0] == NULL)
    {
        return 1;
    }
    if(strcmp(args[0], "exit") == 0)
    {
        return 0;
    }
    else if(strcmp(args[0], "cd") == 0)
    {
        if(args[1] == NULL)
        {
            fprintf(stderr, "shell: expected argument to \"cd\"\n");
        }
        else
        {
            if(chdir(args[1]) != 0)
            {
                perror("shell");
            }
        }
    }
    else if(strcmp(args[0], "help") == 0)
    {
        printf("This is Carb0ny's shell in C\n");
    }
    else
    {
        pid_t pid = fork();
        if(pid == 0)
        {
            if(execvp(args[0], args) == -1)
            {
                perror("shell");
            }
            exit(EXIT_FAILURE);
        }
        else if(pid < 0)
        {
            perror("shell");
        }
        else
        {
            waitpid(pid, NULL, 0);
            printf("child process %d terminated\n", pid);
        }
    }
    return 1;
}