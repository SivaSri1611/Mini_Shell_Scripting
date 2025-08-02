#include "main.h"

int execute_internal_command(char * input)
{
    //0->cd   ->chdir()
    //1->pwd  -> get_current_dir_name()
    //2->jobs
    //3->fg
    //4->bg
    int i = 0;
    //Array to store commands
    char args[20][100];
    char *cmds[MAX_CMDS];


    //Tokenise the strings
    char *token = strtok(input, " ");

    while(token != NULL)
    {
        strcpy(args[i], token);
        cmds[i] = args[i];
        i++;
        token = strtok(NULL, " ");
    }
    cmds[i] = NULL;

    if(cmds[0] == NULL)
    {
        printf("Error. No commands available\n");
        return FAILURE;
    }

    //cd command
    else if(!strcmp(args[0], "cd"))
    {
        if (args[1] != NULL)
        {
            if (chdir(args[1]) != 0)
            {
                perror("chdir");
            }
        }

    }

    //pwd command
    else if(!strcmp(args[0], "pwd"))
    {
        char cur_wrk_dir[100];
        if(getcwd(cur_wrk_dir, sizeof(cur_wrk_dir)) != NULL)
        {
            printf("%s\n", cur_wrk_dir);
        }
        else
        {
            perror("pwd");
        }
    }

    //Jobs command
    else if(!strcmp(args[0], "jobs"))
    {
        check_bg_jobs();
        print_jobs();
        return SUCCESS;
    }

    //fg command
    else if(!strcmp(args[0], "fg"))
    {
        if (count <= 0 || jobs[count - 1].pid <= 0)
        {
            printf("fg: current: no such job\n");
        }
        else
        {
            pid_t pid = jobs[count - 1].pid;
            printf(" [%d]\t %s \n", count, jobs[count - 1].cmd);
            kill(pid, SIGCONT);
            int status;
            waitpid(pid, &status, WUNTRACED);
            if(WIFSTOPPED(status))
            {
                printf("[%d]\t \n", count);
                strcpy(jobs[count - 1].state, "Stopped");
            }
            else
            {
                remove_job(pid);  
            }
        }
    }

    //bg command
    else if(!strcmp(args[0], "bg"))
    {
        if (count <= 0 || jobs[count - 1].pid <= 0)
        {
            printf("bg: current: no such job\n");        
        }
        else
        {
            pid_t pid = jobs[count - 1].pid;
            printf("[%d]\t %s \n", count, jobs[count - 1].cmd);
            if(kill(pid, SIGCONT) == -1)
            {
               perror("kill");
               return FAILURE;
            }
            else
            {
               strcpy(jobs[count - 1].state, "Running");
            }
        } 
    }
    else
    {
        printf("Unknown internal command: %s\n", cmds[0]);
        return FAILURE;
    }
    return SUCCESS;

}

