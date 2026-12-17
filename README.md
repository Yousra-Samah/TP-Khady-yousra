### TP Synthèse Programmation Système
## Objectifs : Réaliser un micro shell, affichant les codes de sortie et les temps d’exécution des programmes lancés.

Binome : Ndeye Khady KEBE et Yousra SAMAH

# Création du microshell *enseash* pas à pas.

1. Affichage du message de bienvenue

<img width="371" height="93" alt="image" src="https://github.com/user-attachments/assets/e4f0fd06-ba0d-4b0d-8ff2-d86dce68790a" />

L’affichage du message d’accueil se fait à l’aide de deux appels à la fonction write(), qui permet d’écrire directement dans le terminal 

2.Exécution de la commande saisie et retour au prompt (REPL : read–eval–print loop)

<img width="613" height="130" alt="image" src="https://github.com/user-attachments/assets/a1a6a966-d062-4cc1-a6a7-c67ad38f1bfc" />

La commande *fortune* génère des citations aléatoires de tailles variables et la commande *date* permet d'afficher la date et l'heure.

Le principe de fonctionnement du * REPL *:

La commande est écrite sur le shell et lue par par le processeur parent.

|-> Si la commande entré est valide : un processus fils est crée pour l'exécuter à travers un *fork().*

   |
   
   |-----> Le processus père attend la fin de l'exécution fils pour pouvoir permettre à nouveau la saisie de commande
   
|-> Si la commande n'existe pas ,un message d'erreur est généré et le processus père re-apparait. 

3.Gestion de sortie .
Nous avons programmé la sortie de tel façon à ce que si le mot *exit* est saisie nous sortons du shell. Par défaut, Ctrl+D aussi génère une fin de lecture entrainant la sortie du shell. Leur fonction est donc equivalente.
<img width="392" height="112" alt="image" src="https://github.com/user-attachments/assets/e6715577-9736-4c63-91e7-ba7161d385c3" /> <img width="352" height="93" alt="image" src="https://github.com/user-attachments/assets/08dcdf1d-e4f2-4eb7-9c26-908e43416c69" />


4.Affichage du code de retour
<img width="957" height="277" alt="image" src="https://github.com/user-attachments/assets/d271a294-baf6-4927-a7fc-d25bc1bf4340" />
5. Mesure du temps d'execution
<img width="942" height="282" alt="image" src="https://github.com/user-attachments/assets/ad55452d-ad09-4096-ae16-f0e729ca6134" />

























## Annexe – Principales fonctions utilisées

| Fonction | Rôle |
|---|---|
| `write()` | Afficher un message dans le terminal. |
| `read()` | Lire la commande saisie par l'utilisateur. |
| `fork()` | Créer un processus fils. |
| `execlp()` | Exécuter une commande. |
| `wait()` | Attendre la fin du processus fils. |
| `exit()` | Terminer un processus. |
| `WIFEXITED()` | Vérifier si le processus s'est terminé normalement. |
| `WEXITSTATUS()` | Récupérer le code de retour. |
| `WIFSIGNALED()` | Vérifier si le processus a été arrêté par un signal. |
| `WTERMSIG()` | Récupérer le numéro du signal. |
| `clock_gettime()` | Mesurer le temps d'exécution. |
| `execvp()` | Exécuter une commande avec ses arguments. |
| `dup2()` | Rediriger les entrées et les sorties. |
| `pipe()` | Permettre la communication entre deux processus. |





#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 256
#define MAX_PROMPT_LEN 128
#define MAX_ARGS 64
#define MS_PER_SEC 1000L
#define NS_PER_MS 1000000L
#define EXIT_CMD "exit"
#define EXIT_CMD_LEN 4
#define DELIMS " \t"

static int parse_args(char *line, char *argv[], size_t max_args)
{
    size_t argc = 0;
    char *saveptr = NULL;
    char *token = strtok_r(line, DELIMS, &saveptr);

    while (token != NULL && argc < max_args - 1) {
        argv[argc++] = token;
        token = strtok_r(NULL, DELIMS, &saveptr);
    }
    argv[argc] = NULL;
    return (int)argc;
}

static long elapsed_ms(const struct timespec *start, const struct timespec *end)
{
    return ((long)(end->tv_sec - start->tv_sec) * MS_PER_SEC) +
           ((end->tv_nsec - start->tv_nsec) / NS_PER_MS);
}

int main(void)
{
    char buffer[MAX_CMD_LEN];
    char prompt[MAX_PROMPT_LEN];
    char *argv[MAX_ARGS];
    struct timespec t_start, t_end;
    int status = 0;
    int has_status = 0;
    int is_signal = 0;
    int code = 0;
    long ms = 0;

    const char *welcome = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
    write(STDOUT_FILENO, welcome, strnlen(welcome, MAX_CMD_LEN));

    while (1) {
        if (!has_status) {
            snprintf(prompt, sizeof(prompt), "enseash %% ");
        } else if (is_signal) {
            snprintf(prompt, sizeof(prompt), "enseash [sign:%d|%ldms] %% ", code, ms);
        } else {
            snprintf(prompt, sizeof(prompt), "enseash [exit:%d|%ldms] %% ", code, ms);
        }
        write(STDOUT_FILENO, prompt, strnlen(prompt, sizeof(prompt)));

        ssize_t n = read(STDIN_FILENO, buffer, MAX_CMD_LEN - 1);
        if (n <= 0) {
            const char *bye = "Bye bye...\n";
            write(STDOUT_FILENO, bye, strnlen(bye, MAX_CMD_LEN));
            break;
        }

        buffer[n] = '\0';
        char *nl = strchr(buffer, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }

        if (strncmp(buffer, EXIT_CMD, EXIT_CMD_LEN) == 0 && buffer[EXIT_CMD_LEN] == '\0') {
            const char *bye = "Bye bye...\n";
            write(STDOUT_FILENO, bye, strnlen(bye, MAX_CMD_LEN));
            break;
        }

        int argc = parse_args(buffer, argv, MAX_ARGS);
        if (argc == 0) {
            continue;
        }

        clock_gettime(CLOCK_MONOTONIC, &t_start);
        pid_t pid = fork();
        if (pid == 0) {
            /* Child runs the command with its arguments */
            execvp(argv[0], argv);
            _exit(EXIT_FAILURE);
        }

        wait(&status);
        clock_gettime(CLOCK_MONOTONIC, &t_end);
        ms = elapsed_ms(&t_start, &t_end);
        has_status = 1;

        if (WIFEXITED(status)) {
            is_signal = 0;
            code = WEXITSTATUS(status);
        } else if (WIFSIGNALED(status)) {
            is_signal = 1;
            code = WTERMSIG(status);
        }
    }

    return EXIT_SUCCESS;
}








