#include <unistd.h>
#include <string.h>

int main()
{
    char commande[100];
    int n;

    // Display welcome message
    write(1, "Bienvenue dans le Shell ENSEA.\n", 31);
    write(1, "Pour quitter, tapez 'exit'.\n", 28);

    while (1)
    {
        // Display prompt
        write(1, "enseash % ", 10);

        // read commande
        n = read(0, commande, 99);

        if (n <= 0)
            break;

        // Remove the line break
        commande[n - 1] = '\0';

        // Exit if user ask
        if (strcmp(commande, "exit") == 0)
            break;
    }

    return 0;
}
