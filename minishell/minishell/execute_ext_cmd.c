#include "header.h"

extern int flag;
extern char last_cmd[25];
Slist *head = NULL;
extern pid_t pid;
extern pid_t child_pid;

void execute_external_commands(char *input_string)
{
    char *cmd[20];
    int k =0,pipe_flag = 0;
    char *token = strtok(input_string, " ");
    while (token != NULL)
    {
        if(strcmp(token,"|") == 0)
            pipe_flag = 1;
        cmd[k++] = token;
        token = strtok(NULL, " ");
        
    }
    cmd[k] = NULL; 

    if(!pipe_flag)
    {
        execvp(cmd[0],cmd); //handle without pipe commands
        perror("execvp failed"); 
        exit(1); 
    }
    else
    {
        npipe(k,cmd); // Handle piped commands
    }
}

void signal_handler(int sig_num)
{
    if(sig_num == SIGINT) 
    {
        if(flag != 1)
            printf(ANSI_COLOR_GREEN "minishell$ "ANSI_COLOR_RESET); 
    }
    else if(sig_num == SIGTSTP && strncmp(last_cmd,"sleep",5)==0)
    {
        if(flag != 1)
            printf(ANSI_COLOR_GREEN "minishell$ "ANSI_COLOR_RESET);
        else
        {
            insert_at_first(&head,child_pid,last_cmd);
        }
    }
    else if(sig_num == SIGCHLD)
    {
        int status;
        pid_t ret = waitpid(-1,&status,WNOHANG);
        delete_node(&head,ret); 
    }
}

void insert_at_first(Slist **head,pid_t pid,char *cmd)
{
    Slist *new = malloc(sizeof(Slist));
    if(new == NULL)
    {
        perror("memory allocation failed\n");
        return;
    }
    new->pid = pid;
    strcpy(new->arr, cmd);    
    new->link = *head;
    *head = new;
}

void delete_node(Slist **head,pid_t pid)
{
    Slist *temp = *head, *prev = NULL;
    while (temp != NULL && temp->pid != pid)
    {
        prev = temp;
        temp = temp->link;
    }

    if (temp == NULL) return;

    if (prev == NULL)
        *head = temp->link;
    else
        prev->link = temp->link;

    free(temp);
}

void npipe(int size,char *cmd[])
{
    int pipe_ind[20];
    int ind = 0;
    pipe_ind[ind++] = 0;
    for(int i = 0; i < size; i++)
    {
        if (strcmp(cmd[i], "|") == 0)
        {
            pipe_ind[ind++] = i + 1;
            cmd[i] = NULL;
        }
    }

    int pipe_fd[2];
    int fd = 0;
    for(int i = 0; i < ind; i++)
    {
        pipe(pipe_fd);
        pid_t pid = fork();
        if (pid == 0)
        {
            if (i != 0)
            {
                dup2(fd, 0); // read from previous pipe
                close(pipe_fd[0]);
            }

            if (i != ind - 1)
            {
                close(pipe_fd[0]);
                dup2(pipe_fd[1], 1); // write to pipe
                close(pipe_ind[1]);
            }

            execvp(cmd[pipe_ind[i]], &cmd[pipe_ind[i]]);
            perror("execvp failed");
            return;
        }
        else if(pid > 0)
        {
            wait(NULL);
            if (i != 0)
                close(fd);

            close(pipe_fd[1]);
            fd = pipe_fd[0];  //next process reads from here

        }
        else 
        {
            perror("fork failed\n");
            return;
        }
    }
}