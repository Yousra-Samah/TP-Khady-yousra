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
#define MS_PER_SEC 1000L
#define NS_PER_MS 1000000L
#define EXIT_CMD "exit"
#define EXIT_CMD_LEN 4

typedef enum {
    STATUS_NONE,
    STATUS_EXITED,
    STATUS_SIGNALED
} cmd_status_kind_t;

typedef struct {
    cmd_status_kind_t kind;
    int code;
    long elapsed_ms;
} last_cmd_info_t;

static long compute_elapsed_ms(const struct timespec *start, const struct timespec *end)
{
    long sec_diff = (long)(end->tv_sec - start->tv_sec);
    long nsec_diff = end->tv_nsec - start->tv_nsec;
    return (sec_diff * MS_PER_SEC) + (nsec_diff / NS_PER_MS);
}

static void format_prompt(char *prompt, size_t size, const last_cmd_info_t *info)
{
    if (info->kind == STATUS_EXITED) {
        snprintf(prompt, size, "enseash [exit:%d|%ldms] %% ", info->code, info->elapsed_ms);
    } else if (info->kind == STATUS_SIGNALED) {
        snprintf(prompt, size, "enseash [sign:%d|%ldms] %% ", info->code, info->elapsed_ms);
    } else {
        snprintf(prompt, size, "enseash %% ");
    }
}

static void write_str(const char *str)
{
    size_t len = strnlen(str, MAX_CMD_LEN);
    write(STDOUT_FILENO, str, len);
}

static void execute_simple_command(const char *cmd, last_cmd_info_t *info)
{
    struct timespec start_time;
    struct timespec end_time;
    int status = 0;

    clock_gettime(CLOCK_MONOTONIC, &start_time);

    pid_t pid = fork();
    if (pid < 0) {
        write_str("fork error\n");
        return;
    }

    if (pid == 0) {
        /* Child process: execute simple command without arguments */
        char *const argv[] = { (char *)cmd, NULL };
        execvp(cmd, argv);
        _exit(EXIT_FAILURE);
    }

    /* Parent process: wait for child completion */
    if (wait(&status) < 0) {
        write_str("wait error\n");
        return;
    }

    clock_gettime(CLOCK_MONOTONIC, &end_time);
    info->elapsed_ms = compute_elapsed_ms(&start_time, &end_time);

    if (WIFEXITED(status)) {
        info->kind = STATUS_EXITED;
        info->code = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        info->kind = STATUS_SIGNALED;
        info->code = WTERMSIG(status);
    }
}

int main(void)
{
    char buffer[MAX_CMD_LEN];
    char prompt[MAX_PROMPT_LEN];
    last_cmd_info_t last_info = { .kind = STATUS_NONE, .code = 0, .elapsed_ms = 0 };

    const char *welcome = "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n";
    write(STDOUT_FILENO, welcome, strnlen(welcome, MAX_CMD_LEN));

    while (1) {
        format_prompt(prompt, sizeof(prompt), &last_info);
        write(STDOUT_FILENO, prompt, strnlen(prompt, sizeof(prompt)));

        ssize_t n = read(STDIN_FILENO, buffer, MAX_CMD_LEN - 1);
        if (n <= 0) {
            /* Ctrl+D or read error */
            const char *bye = "Bye bye...\n";
            write(STDOUT_FILENO, bye, strnlen(bye, MAX_CMD_LEN));
            break;
        }

        buffer[n] = '\0';
        char *newline = strchr(buffer, '\n');
        if (newline != NULL) {
            *newline = '\0';
        }

        if (strnlen(buffer, MAX_CMD_LEN) == 0) {
            continue;
        }

        if (strncmp(buffer, EXIT_CMD, EXIT_CMD_LEN) == 0 && buffer[EXIT_CMD_LEN] == '\0') {
            const char *bye = "Bye bye...\n";
            write(STDOUT_FILENO, bye, strnlen(bye, MAX_CMD_LEN));
            break;
        }

        execute_simple_command(buffer, &last_info);
    }

    return EXIT_SUCCESS;
}

