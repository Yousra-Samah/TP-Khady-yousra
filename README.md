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
