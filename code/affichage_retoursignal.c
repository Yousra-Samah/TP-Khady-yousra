
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>


int main()
{
    char command[100];
    int n;
    pid_t pid;
    //Parametres pour l affichage du signal
    int status;
    int code;
    char prompt[50];
    int taille;

    write(1, "Welcome in the Shell ENSEA.\n", 29);
    write(1, "For exit, type 'exit'.\n", 24);

    while (1)
    {
        // Display prompt with signal
        taille = 0;

        if (code >= 0)
            taille = snprintf(prompt, sizeof(prompt),
                            "enseash[exit:%d]%% ", code);
        else
            taille = snprintf(prompt, sizeof(prompt),
                            "enseash[sign:%d]%% ", -code);

        write(1, prompt, taille);

        // a) Read the command
        n = read(0, command, 99);

        // Manage  Ctrl+D or exit command
        if (n == 0)
        {
            write(1, "Bye Bye...\n", 11);
            break;
        }

        if (n < 0)
        {
            write(2, "Reading error.\n", 16);
            break;
        }

        command[n] = '\0';

        // Remove the line break
        if (command[n - 1] == '\n')
            command[n - 1] = '\0';

        if (strcmp(command, "exit") == 0)
        {
            write(1, "Bye Bye...\n", 11);
            break;
        }

        // Ignore an empty command
        if (strlen(command) == 0)
            continue;

        // b) Child process creation
        pid = fork();
        
        //Execute code in child process
        if (pid == 0)
        {
            // Execute the command without arguments
            char *args[] = {command, NULL};

            execvp(command, args);

            // If execvp fails
            write(2, "Error : command not found.\n", 28);
            _exit(EXIT_FAILURE);
        }
        //execute code in father process
        else if (pid > 0)
        {
            // Wait for state changes in a child process
            waitpid(pid, &status, 0);
            //return TRUE  if the child terminated normally
            if (WIFEXITED(status))

            // return the exit status of the child
                code = WEXITSTATUS(status);

            //Returns TRUE if the childd process was terminated by a signal
            else if (WIFSIGNALED(status))
                code = -WTERMSIG(status); //Return the number of the signal
        }
        else
        {
            write(2, "Erreur fork.\n", 13);
        }

        // c) Return to the beginning of the loop
    }

    return EXIT_SUCCESS;
}
