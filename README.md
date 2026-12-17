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

<img width="392" height="112" alt="image" src="https://github.com/user-attachments/assets/e6715577-9736-4c63-91e7-ba7161d385c3" /> <img width="352" height="93" alt="image" src="https://github.com/user-attachments/assets/08dcdf1d-e4f2-4eb7-9c26-908e43416c69" />

Nous avons programmé la sortie de tel façon à ce que si le mot *exit* est saisie nous sortons du shell. Par défaut, Ctrl+D aussi génère une fin de lecture entrainant la sortie du shell. Leur fonction est donc equivalente.

4.Affichage du code de retour
<img width="957" height="277" alt="image" src="https://github.com/user-attachments/assets/d271a294-baf6-4927-a7fc-d25bc1bf4340" />
L'affichage du prompt évolue pour indiquer l'état de la dernière commande exécutée : [exit:X] lorsque le processus fils se termine normalement (récupéré via WIFEXITED et WEXITSTATUS), ou [sign:Y] lorsqu'il est interrompu par un signal (récupéré via WIFSIGNALED et WTERMSIG).

5. Mesure du temps d'execution

<img width="942" height="282" alt="image" src="https://github.com/user-attachments/assets/ad55452d-ad09-4096-ae16-f0e729ca6134" />

La mesure du temps d'exécution est réalisée autour du lancement et de l'attente de la commande à l'aide de clock_gettime(CLOCK_MONOTONIC, ...), puis affichée en millisecondes dans le prompt (par exemple [exit:0|...ms])

6.Execution commandes avec arguments


<img width="628" height="102" alt="image" src="https://github.com/user-attachments/assets/eaa4b75b-8a15-41ca-bf5e-35d4fec26171" />

le principe est de séparer la ligne saisie en plusieurs éléments (argv) afin de pouvoir passer une commande et ses options/arguments à execvp

7.Gestion des redirection stdin stdout avec '<'et '>'

<img width="893" height="307" alt="image" src="https://github.com/user-attachments/assets/439be900-3f70-4caf-b856-7967c81dab2d" />

Pour la question 7, je gère les redirections d'entrée < et de sortie > dans le processus fils juste avant execvp.
Quand je vois >, j'ouvre le fichier suivant en écriture avec open(..., O_WRONLY | O_CREAT | O_TRUNC, 0644), puis je fais dup2(fd, STDOUT_FILENO) pour que la sortie standard pointe vers ce fichier au lieu de l'écran, et je ferme fd.
Quand je vois <, j'ouvre le fichier en lecture (O_RDONLY) et je fais dup2(fd, STDIN_FILENO) pour que la commande lise dans le fichier.
Je retire ensuite les symboles et noms de fichiers de argv pour que execvp ne reçoive que la commande et ses vrais arguments, sans toucher aux descripteurs du processus parent. »


8. Gestion de la redirection de type pipe avec ‘|’
<img width="925" height="176" alt="image" src="https://github.com/user-attachments/assets/0eacc578-dbba-4c2f-9069-f7b5f872a22a" />










Pour la question 8, avec cmd1 | cmd2, la sortie de la première commande doit devenir l'entrée de la seconde.
    Je crée d'abord un tube avec pipe(pipefd) : pipefd[0] sert à lire et pipefd[1] sert à écrire.
    Je crée un premier fils pour cmd1 : il ferme pipefd[0], redirige STDOUT_FILENO vers pipefd[1] avec dup2, ferme pipefd[1] et appelle execvp.
    Je crée un second fils pour cmd2 : il ferme pipefd[1], redirige STDIN_FILENO vers pipefd[0] avec dup2, ferme pipefd[0] et appelle execvp.
    Très important : dans le processus parent, je ferme aussi pipefd[0] et pipefd[1] ; sinon le processus qui lit sur le pipe ne reçoit jamais la fin de fichier (EOF) et reste bloqué. Enfin j'attends les fils avec waitpid pour calculer le temps et afficher le statut. 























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






