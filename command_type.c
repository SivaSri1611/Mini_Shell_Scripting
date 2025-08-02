#include "main.h"

char *internal_cmds[] =  {"cd", "pwd", "jobs", "fg", "bg", NULL};


void getword(char *input, char *cmd)
{
    //Extract first word from the input string
    int i = 0;
    
    //store input into commands array
    while(input[i] != ' ' && input[i] != '\0')
    {
        cmd[i] = input[i];
        i++;
    }
    //Add null character to terminate the command
    cmd[i] = '\0';

} 

//Check command type
int check_command_type(char *input)
{
    char cmd[MAX_CMDS];
    getword(input, cmd);
    for(int i = 0; internal_cmds[i] != NULL; i++)
    {
        if(!strcmp(cmd, internal_cmds[i]))
        {
            return INTERNAL;
        }
    }
    if(!strncmp(cmd, "echo", 4))
    {
        return ECHO;
    }
    return EXTERNAL;
    
    
}
