/* REQUIREMENTS:
            1.Customizable promt
            2.Special Variable
            3.External Command Execution
            4.Internal Command Execution
            5.Signal Handling
*/


#include "main.h"

int exit_status;
int flag = 0;

//To execute echo commands
int echo(char *input)
{
    //Print the exit status of last command
    if(!strcmp(input + 5, "$?"))
    {
        printf("%d\n", exit_status);
    }

    //Print the current Shell's PID
    else if(!strcmp(input + 5,"$$"))
    {
        printf("%d\n", getpid());
    }
    //Print the path
    else if(!strcmp(input + 5, "$SHELL"))
    {
        char *path = getenv("SHELL");
        if(path != NULL)
        {
            printf("%s\n", path);
            return SUCCESS;

        }
        else
        {
            perror("getenv");
        }
    }
    else
    {
        printf("%s\n", input + 5);
    }
    return SUCCESS;
}

//To execute cd command
void cd_cmd(char *prompt)
{
    // Find slash in the prompt
    char *slash = strrchr(prompt, '/');

    //Remove the last directory and add prompt symbol
    if (slash != NULL && slash != prompt)
    {
        *slash = '\0';
        strcat(prompt, "$"); 
    }
    else
    {
        strcpy(prompt, "minishell$");
    }

}

int main()
{
    char input[500], prompt[50] = "minishell$ ";
    int ret;

    //Handle the signal
    init_signal_handlers();

    while(1)
    {

        //Check for backgound running jobs
        check_bg_jobs();

        //Print the prompt;
        printf("%s ", prompt);
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) 
        {
            continue;
        }

        input[strlen(input) - 1] = '\0';

        if(!strcmp(input, "exit"))
        {
            exit(0);
        }

        if(!strncmp(input, "PS1=", 4))
        {
            //Check if this input has PS1=NEW_PROMPT
            strcpy(prompt, input + 4);
            strcat(prompt, "$");
            flag = 1;
            continue;
        }

        if(!strcmp(input, "cd ..") && flag)
        {
            cd_cmd(prompt);
            continue;
        }

        if(!strcmp(input, "cd .") && flag)
        {
            continue;
        }

        if (input[0] == '\0') 
        {
            continue;
        }

        //If pipe is found execute using n_pipes
        if(strchr(input, '|'))
        {
            char pipe_cmds[10][100];
            char *cmd[100];

            //Split commands
            int i = 0;
            char *token = strtok(input, " ");

            while(token != NULL)
            {
                strcpy(pipe_cmds[i], token);
                cmd[i] = pipe_cmds[i];
                i++;
                token = strtok(NULL, " ");
            }
            cmd[i] = NULL;
            int argc = 0;
            while(cmd[argc] != NULL)
            {
                argc++;
            }
            execute_n_pipes(argc, cmd);
            continue;
        }

        //Check command type
        ret = check_command_type(input);

        if(ret == INTERNAL)
        {
            execute_internal_command(input);
        }
        else if(ret == EXTERNAL)
        {
            execute_external_command(input);
        }
        else if(ret == ECHO)
        {
            echo(input);
        }
        else
        {
            printf("%s: Command not found\n", input);
        }
    }

}