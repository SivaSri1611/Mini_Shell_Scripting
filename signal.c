#include "main.h"

// Signal handler function for SIGINT and SIGTSTP
void signal_handler(int signum)
{
    if (signum == SIGINT || signum == SIGTSTP)
    {
        write(1, "\n", 1);
    }
}

//Register the signal
void init_signal_handlers()
{
    struct sigaction var;

    var.sa_handler = signal_handler;
    sigemptyset(&var.sa_mask);
    var.sa_flags = 0;

    // Set Signal
    sigaction(SIGINT, &var, NULL); 
    sigaction(SIGTSTP, &var, NULL); 
}
