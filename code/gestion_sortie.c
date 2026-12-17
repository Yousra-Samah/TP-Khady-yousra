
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

        // a) read the command
        n = read(0, commande, 99);

        if (n <= 0)
            break;

        commande[n] = '\0';

        // remove the line break
        if (commande[n - 1] == '\n')
            commande[n - 1] = '\0';

        //Gestion de sortie _n=0 =>ctrl+D soit à la fin du fichier/
        if (n == 0 || (n > 0 && strcmp(commande, "exit") == 0))
        {
            write(1, "Bye Bye...\n", 11);
            break;
        }  

        // Ignore an empty command
        if (strlen(commande) == 0)
            continue;

        // b) Child proces creation
        pid = fork();

        if (pid == 0)
        {
            // Exécution de la commande sans argument
            char *args[] = {commande, NULL};

            execvp(commande, args);

            // if execvp fails
            write(2, "Erreur : commande introuvable.\n", 32);
            _exit(1);
        }
        else if (pid > 0)
        {
            // Le père attend la fin du fils
            waitpid(pid, NULL, 0);
        }
        else
        {
            write(2, "Erreur fork.\n", 13);
        }

        // c) Return to thebeginning of the loop
       
    }

    return 0;
}
