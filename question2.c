#include <unistd.h>
#include <sys/wait.h>

#define SIZE 1024
#define WELCOME "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "

int main(void)
{
    char command[SIZE];
    ssize_t n;

    write(1, WELCOME, sizeof(WELCOME) - 1);

    while (1)
    {
        write(1, PROMPT, sizeof(PROMPT) - 1);

        // Read command
        n = read(0, command, SIZE - 1);

        if (n <= 0)
            break;

        command[n - 1] = '\0';

        if (command[0] == '\0')
            continue;

        // Execute command
        if (fork() == 0)
        {
            execlp(command, command, NULL);
            _exit(1);
        }

        wait(NULL);
    }

    return 0;
}