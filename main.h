#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <stdio_ext.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>

#define SUCCESS 0
#define FAILURE -1

#define INTERNAL 1
#define EXTERNAL 2
#define ECHO 3

#define MAX_CMDS  50

typedef struct
{
    int job_id;
    pid_t pid;
    char cmd[100];
    char state[20];
} job_t;

extern job_t jobs[100];
extern int count;

void getword(char *input, char *cmd);
int check_command_type(char *input);
void extract_commands(char *input, char args[10][100], char *cmd[]);
void cd_cmd(char *prompt);


int execute_internal_command(char *input);
int execute_external_command(char *input);
int echo(char *input);
int execute_n_pipes(int argc, char *argv[]);

void signal_handler(int signum);
void init_signal_handlers(void);

void check_bg_jobs();
void add_job(pid_t pid, const char *cmd, const char *state);
void remove_job(pid_t pid);
void print_jobs();

#endif