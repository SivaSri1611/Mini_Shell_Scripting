#include "main.h"

extern int exit_status;

int execute_external_command(char *input)
{
    char *cmd[MAX_CMDS];

    int i = 0, bg_flag = 0;
    char job_cmd[50];
    strcpy(job_cmd, input);
    
    //Tokenise the strings
    cmd[i] = strtok(input, " ");
    while (cmd[i] != NULL && i < MAX_CMDS - 1)
    {
        i++;
        cmd[i] = strtok(NULL, " ");
    }
    cmd[i] = NULL;

    //if cmd array is empty, then it is invalid
    if(cmd[0] == NULL)
    {
        printf("Invalid command\n");
        return FAILURE;
    }

    //Create child process
    int pid = fork();

    //Child process to execute commands
    if(pid == 0)
    {
        //Execute the command
        execvp(cmd[0], cmd);
        //If execvp fails, it return error no
        perror("execvp failed");
        exit(errno);
    }
    //Parent process
    else if(pid > 0)
    {
        int status;
        pid_t wpid;

        //wait for child to complete the execution
        while (1) 
        {
            wpid = waitpid(pid, &status, WUNTRACED);
            if (wpid == -1 && errno == EINTR)
                continue;
            break;
        }

        //If child exited normally
        if (WIFEXITED(status))
        {
            exit_status = WEXITSTATUS(status);
        }
        //If child was terminated by signal
        else if (WIFSIGNALED(status))
        {
            exit_status = 128 + WTERMSIG(status);
            printf("The child %d exited abnormally by signal %d\n", pid, WTERMSIG(status));
        }

        //If child was stopped by a signal
        else if (WIFSTOPPED(status))
        {
            exit_status = 128 + WSTOPSIG(status);
            add_job(pid, job_cmd, "Stopped");
            printf("[%d]+ %d Stopped %s\n", count, pid, job_cmd);
        }
    }
    
    else
    {
        perror("fork");
        return FAILURE;
    }

    return SUCCESS;


    
}