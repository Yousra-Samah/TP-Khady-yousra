
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include<time.h>
#include<fcntl.h>

/* DESCRIPTION
Allow to manage redirections stdin and stdout because of '<' and  '>'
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

        // Variables for file redirections
        int fd;

        // Split the input command using spaces
        char *token = strtok(command, " ");

        while (token != NULL && i < 19)
        {
                // Check for input redirection <
            if (strcmp(token, "<") == 0)
            {
                // Get the input filename
                token = strtok(NULL, " ");
                //Chek if there are a input
                if (token == NULL)
                {
                    write(2, "Missing input file.\n", 20);
                    _exit(EXIT_FAILURE);
                }

                // Open the file in read-only mode
                fd = open(token, O_RDONLY);

                if (fd == -1)
                {
                    write(2, "Error opening input file.\n", 26);
                    _exit(EXIT_FAILURE);
                }

                // Redirect standard input to the file
                dup2(fd, STDIN_FILENO);

                // Close the original file descriptor
                close(fd);
            }

            // Check for output redirection >
            else if (strcmp(token, ">") == 0)
            {
                // Get the output filename
                token = strtok(NULL, " ");

                if (token == NULL)
                {
                    write(2, "Missing output file.\n", 21);
                    _exit(EXIT_FAILURE);
                }

                // Open or create the output file
                fd = open(token, O_WRONLY | O_CREAT | O_TRUNC, 0644);

                if (fd == -1)
                {
                    write(2, "Error opening output file.\n", 27);
                    _exit(EXIT_FAILURE);
                }

                // Redirect standard output to the file
                dup2(fd, STDOUT_FILENO);

                // Close the original file descriptor
                close(fd);
            }

            else
            {
                // Store the command or argument
                args[i] = token;
                i++;
            }

            // Get the next token
            token = strtok(NULL, " ");
    }

            // Mark the end of the arguments array
            args[i] = NULL;

            // Execute the command with its arguments
            if (args[0] == NULL)
            {
                write(2, "Missing command.\n", 17);
                _exit(EXIT_FAILURE);
            }

            execvp(args[0], args);

            // Display an error if execution fails
            write(2, "Error : command not found.\n", 28);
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
