
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    char commande[100];
    int n;
    pid_t pid;

    write(1, "Bienvenue dans le Shell ENSEA.\n", 31);
    write(1, "Pour quitter, tapez 'exit'.\n", 28);

    while (1)
    {
        // Display prompt
        write(1, "enseash % ", 10);

        // a) Read the command
        n = read(0, commande, 99);

        // Gestion de Ctrl+D ou de la commande exit
        if (n == 0)
        {
            write(1, "Bye Bye...\n", 11);
            break;
        }

        if (n < 0)
        {
            write(2, "Erreur de lecture.\n", 20);
            break;
        }

        commande[n] = '\0';

        // Remove the line break
        if (commande[n - 1] == '\n')
            commande[n - 1] = '\0';

        if (strcmp(commande, "exit") == 0)
        {
            write(1, "Bye Bye...\n", 11);
            break;
        }

        // Ignore an empty command
        if (strlen(commande) == 0)
            continue;

        // b) Child process creation
        pid = fork();

        if (pid == 0)
        {
            // Execute the command without arguments
            char *args[] = {commande, NULL};

            execvp(commande, args);

            // If execvp fails
            write(2, "Erreur : commande introuvable.\n", 32);
            _exit(1);
        }
        else if (pid > 0)
        {
            // Parent waits for child
            waitpid(pid, NULL, 0);
        }
        else
        {
            write(2, "Erreur fork.\n", 13);
        }

        // c) Return to the beginning of the loop
    }

    return 0;
}
