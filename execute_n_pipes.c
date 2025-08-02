#include "main.h"

int execute_n_pipes(int argc, char *argv[])
{
    //Check if arguments are sufficient or not
    if (argc < 3) 
    {
        printf("Error: No arguments passed, Provide at least one pipe or more\n");
        printf("Usage: ./pipe <command1> '|' <command2>\n");
        return FAILURE;
    }

    //to store command position
    int cmd_pos[argc];
    int cmd_count = 0;

    cmd_pos[cmd_count++] = 0;


    //Loop to find command position
    for (int i = 1; i < argc; i++) 
    {
        if (strcmp(argv[i], "|") == 0) 
        {
            argv[i] = NULL;
            if (i + 1 < argc)
            {
                cmd_pos[cmd_count++] = i + 1;
            }
        }
    }

    int prev_fd = -1;

    
    //Loop to execute the commands
    for (int i = 0; i < cmd_count; i++) 
    {
        int pipefd[2];
        //Create pipe
        if(i < cmd_count - 1)
        {
            if (pipe(pipefd) == -1) 
            {
                perror("pipe");
                return FAILURE;
            }
        }

        //Create child process
        pid_t pid = fork();
        if (pid == -1) 
        {
            perror("fork");
            return FAILURE;
        }

        //Child process
        if(pid == 0)
        {
            if (prev_fd != -1) 
            {
                dup2(prev_fd, 0);
                close(prev_fd);
            }
            
            if (i < cmd_count - 1) 
            {
                //Close the read end of pipe
                close(pipefd[0]);

                //Redirect the output to STDOUT
                dup2(pipefd[1], 1);

                //Close the write end of pipe
                close(pipefd[1]);
            }

            //Execute the command
            execvp(argv[cmd_pos[i]], &argv[cmd_pos[i]]);
            perror("execvp failed");
            exit(1);
        }

        if (prev_fd != -1)
        {
            close(prev_fd);
        }
        
        if (i < cmd_count - 1) 
        {
            // Close read end of the pipe
            close(pipefd[1]);

            //Store prev_fd read end for next command
            prev_fd = pipefd[0];
        }
        
    }
    
    //Wait for child process to complete
    for (int i = 0; i < cmd_count; i++) 
    {
        wait(NULL);
    }

    return SUCCESS;

}  