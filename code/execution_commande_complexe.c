
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include<time.h>

/* DESCRIPTION
Ce programme reprend la base du programme affichage_retoursignal.
En sortie en plus de l'execution normal du bash 
nous aurons le code retour signal et la duree de l execution de la commmande 
ou de l interruption   
*/


int main()
{
    char command[100];
    int n;
    pid_t pid;
    //Parametres pour l affichage du signal
    int status;
    int code=0;
    char prompt[50];
    int taille;
    struct timespec start,finish;
    double elapsed = 0.0;

    write(1, "Welcome in the Shell ENSEA.\n", 29);
    write(1, "For exit, type 'exit'.\n", 24);

    while (1)
    {
        // Display prompt with signal
        taille = 0;
     
        if (code >= 0)
            taille = snprintf(prompt, sizeof(prompt),
                            "enseash[exit:%d|%f ms]%% ", code,elapsed);
        else
            taille = snprintf(prompt, sizeof(prompt),
                            "enseash[sign:%d|%f ms]%% ", -code,elapsed);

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

        clock_gettime(CLOCK_MONOTONIC, &start);    
        // b) Child process creation
        pid = fork();
        
        
        if (pid == 0)
        {
            // Array to store the command and its arguments
            char *args[20];
            int i = 0;

            // Split the input command using spaces as delimiters
            char *token = strtok(command, " ");

            // Store each token in the arguments array
            while (token != NULL && i < 19)
            {
                args[i] = token;
                i++;

                // Get the next argument
                token = strtok(NULL, " ");
            }

            // Mark the end of the arguments array
            args[i] = NULL;

            // Execute the command with its arguments
            execvp(args[0], args);

            // Display an error message if execvp fails
            write(2, "Error : command not found.\n", 28);

            // Terminate the child process with an error status
            _exit(EXIT_FAILURE);
        }


        else if (pid > 0)
        {
            // Wait for state changes in a child process
            waitpid(pid, &status, 0);
            clock_gettime(CLOCK_MONOTONIC, &finish);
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
        
        elapsed = (finish.tv_sec - start.tv_sec)*1000 +
                     (finish.tv_nsec - start.tv_nsec) / 1e6;

        // c) Return to the beginning of the loop
    }

    return EXIT_SUCCESS;
}
