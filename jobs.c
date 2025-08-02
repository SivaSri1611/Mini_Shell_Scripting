#include "main.h"

//Structure to store background jobs
job_t jobs[100];

//To store count of jobs running
int count = 0;


void check_bg_jobs()
{
    for(int i = 0; i < count; i++)
    {
        int status;
        pid_t ret;
        ret = waitpid(jobs[i].pid, &status, WNOHANG);

        if(ret > 0)
        {
            if(WIFEXITED(status) || WIFSIGNALED(status))
            {
                //Print job completion message
                printf("[%d]+  Done\t%s\n", i + 1, jobs[i].cmd);

                //Remove the completed jobs
                remove_job(jobs[i].pid);
                i--;
            }
        }

    }
}

void add_job(pid_t pid, const char *cmd, const char *state)
{
    //Store PID, commands name, job state
    jobs[count].job_id = count + 1;
    jobs[count].pid = pid;
    strcpy(jobs[count].cmd, cmd);
    strcpy(jobs[count].state, state);
    //Increment the job count
    count++;
}


void remove_job(pid_t pid)
{
    for(int i = 0; i < count; i++)
    {
        if(jobs[i].pid == pid)
        {
            //Remove the jobs and align the array
            for(int j = i; j < count - 1; j++)
            {
                jobs[j] = jobs[j + 1];
            }
            //Decrement the count
            count--;
            break;
        }
    }
}

void print_jobs()
{
    for(int i = 0; i <count; i++)
    {
       printf("[%d] %s %s\n", i + 1, jobs[i].state, jobs[i].cmd);

    }

    fflush(stdout);
}
