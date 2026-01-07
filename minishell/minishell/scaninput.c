#include "header.h"

char *ext_cmd[200];
int flag = 0;
char last_cmd[25];
extern Slist *head;
pid_t child_pid,ret;
pid_t pid;

void scan_input(char *prompt, char *input_string)
{
    extract_external_commands(ext_cmd);
    signal(SIGINT,signal_handler); // Handle Ctrl+C
    signal(SIGTSTP,signal_handler); // Handle Ctrl+Z
    while(1)
    {
        last_cmd[0] = '\0';
        printf(ANSI_COLOR_GREEN "\n%s "ANSI_COLOR_RESET,prompt);
        scanf(" %[^\n]",input_string);
        if (strncmp(input_string, "PS1=", 4) == 0)
        {
            if(strchr(input_string,' ') == NULL)
                strcpy(prompt, input_string + 4);
        }
        else
        {
            char *cmd = get_command(input_string);
            int cmd_type = check_command_type(cmd);
            if(cmd_type == BUILTIN)
                execute_internal_commands(input_string);
            else if(cmd_type == EXTERNAL)
            {
                 
                strcpy(last_cmd,input_string);
                pid = fork();
                if(pid > 0)
                {
                    flag = 1;
                    int status;
                    child_pid = pid;   // Track child PID
                    ret = waitpid(pid,&status,WUNTRACED);
                    flag = 0;
                }
                else if(pid == 0)
                {
                    signal(SIGINT,SIG_DFL);
                    signal(SIGTSTP,SIG_DFL);
                    execute_external_commands(input_string);
                }
            }
            else if(strncmp(input_string,"fg",2) == 0) //foreground jobs
            {
                if (head == NULL)
                {
                    printf("No jobs to foreground\n");
                    continue;
                }
                kill(head->pid,SIGCONT);
                int status;
                printf("%s\n",head->arr);
                pid_t pid1 = waitpid(head->pid,&status,WUNTRACED);
                delete_node(&head,pid1);
            }
            else if(strncmp(input_string,"bg",2) == 0)  //background jobs
            {
                if (head == NULL)
                {
                    printf("No jobs to background\n");
                    continue;
                }

                kill(head->pid,SIGCONT);
                printf("%s\n",head->arr);
                signal(SIGCHLD,signal_handler);
            }
            else if(strncmp(input_string,"jobs",4) == 0)
            {
                if (head == NULL)
                {
                    printf("No background jobs\n");
                    continue;
                }
                int i = 1;
                print_list(head, &i);
            }
            else
                printf("no_cmd\n");
        }
    }
}

void extract_external_commands(char **external_commands)
{
    int fd = open("ext_cmd.txt",O_RDONLY);
    if(fd == -1)
    {
        perror("File doesnot exist\n");
        return;
    }
    char buf[30];
    char ch;
    int i = 0, count = 0;
    while(read(fd,&ch,1) > 0)
    {
        if(ch == '\n')
        {
            buf[i] = '\0';
            ext_cmd[count] = malloc(i + 1);
            strcpy(ext_cmd[count],buf);
            count++;
            i = 0;
        }
        else
        {
            buf[i] = ch;
            i++;
        }   
        
    }
    if (i > 0)
    {
        buf[i] = '\0';
        ext_cmd[count] = malloc(i + 1);
        strcpy(ext_cmd[count], buf);
        count++;
    }
    external_commands[count] = NULL; 
    close(fd);
}

char *get_command(char *input_string)
{
    static char cmd[20];
    int i = 0, j = 0;

    while(input_string[i] != '\0' && input_string[i] != ' ')
    {
        cmd[j++] = input_string[i++];
    }
    cmd[j] = '\0';
    return cmd;
}

int check_command_type(char *command)
{
    char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};

    for (int i = 0; builtins[i] != NULL; i++)
    {
        if (strcmp(builtins[i], command) == 0)
            return BUILTIN;
    }
    for (int i = 0; ext_cmd[i] != NULL; i++)
    {
        if (strcmp(ext_cmd[i], command) == 0)
            return EXTERNAL;
    }
    return NO_COMMAND;
}

void execute_internal_commands(char *input_string)
{
    if(strncmp(input_string,"exit",4) == 0)
    {
        exit(0);
    }
    else if(strncmp(input_string,"pwd",3) == 0)
    {
        char str[50];
        getcwd(str,50);
        printf("%s\n",str);
    }
    else if(strncmp(input_string,"cd",2) == 0)
    {
        chdir(input_string + 3);
    }
    else if(strncmp(input_string,"echo",4) == 0)
    {
        if(strstr(input_string,"$$") != NULL)
        {
            printf("%d\n",getpid());
        }
        else if(strstr(input_string,"$SHELL") != NULL)
        {
            printf("%s\n",getenv("SHELL"));
        }
        else if(strstr(input_string,"$?") != NULL)
        {
            printf("%d\n",ret);
        }
    }
}

void print_list(Slist *head, int *job_id)
{
    if (head == NULL)
        return;
    print_list(head->link, job_id);
    printf("[%d] Stopped\t%s\n", (*job_id)++, head->arr);
}