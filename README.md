Question 1
#include <unistd.h>

#define WELCOME "Bienvenue dans le Shell ENSEA.\n"
#define HELP "Pour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "

int main(void)
{
    write(STDOUT_FILENO, WELCOME, sizeof(WELCOME) - 1);
    write(STDOUT_FILENO, HELP, sizeof(HELP) - 1);
    write(STDOUT_FILENO, PROMPT, sizeof(PROMPT) - 1);

    return 0;
}
