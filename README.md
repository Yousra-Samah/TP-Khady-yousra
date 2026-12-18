### TP Synthèse Programmation Système
## Objectifs : Réaliser un micro shell, affichant les codes de sortie et les temps d’exécution des programmes lancés.

Binome : Ndeye Khady KEBE et Yousra SAMAH

# Création du microshell *enseash* pas à pas.

1. Affichage du message de bienvenue

<img width="371" height="93" alt="image" src="https://github.com/user-attachments/assets/e4f0fd06-ba0d-4b0d-8ff2-d86dce68790a" />

Cette première étape consiste à afficher un message de bienvenue au lancement du programme, suivi du prompt enseash %.
L'affichage se fait à l'aide de la fonction write(), qui permet d'écrire directement dans le terminal.

2.Exécution de la commande saisie et retour au prompt (REPL : read–eval–print loop)

<img width="613" height="130" alt="image" src="https://github.com/user-attachments/assets/a1a6a966-d062-4cc1-a6a7-c67ad38f1bfc" />

La commande fortune affiche des citations aléatoires et la commande date affiche la date et l'heure.
Le principe du REPL est simple :
      La commande saisie est lue avec read().
      Un processus fils est créé avec fork() pour exécuter la commande.
      Le processus père attend la fin de l'exécution avant d'afficher à nouveau le prompt.
      Si la commande n'existe pas, un message d'erreur s'affiche. 

3.Gestion de sortie .

<img width="392" height="112" alt="image" src="https://github.com/user-attachments/assets/e6715577-9736-4c63-91e7-ba7161d385c3" /> <img width="352" height="93" alt="image" src="https://github.com/user-attachments/assets/08dcdf1d-e4f2-4eb7-9c26-908e43416c69" />

La sortie du shell peut se faire de deux manières en saisissant la commande exit ou en utilisant le raccourci Ctrl+D.
Dans les deux cas, le message « Bye bye... » s'affiche avant la fermeture du programme.

4.Affichage du code de retour

<img width="957" height="277" alt="image" src="https://github.com/user-attachments/assets/d271a294-baf6-4927-a7fc-d25bc1bf4340" />

Le prompt affiche désormais l'état de la dernière commande exécutée :
   [exit:X] : lorsque le processus se termine normalement.
   [sign:Y] : lorsque le processus est interrompu par un signal.
Ces informations sont récupérées grâce aux macros WIFEXITED, WEXITSTATUS, WIFSIGNALED et WTERMSIG.

5. Mesure du temps d'execution

<img width="942" height="282" alt="image" src="https://github.com/user-attachments/assets/ad55452d-ad09-4096-ae16-f0e729ca6134" />

La mesure du temps d'exécution se fait à l'aide de la fonction clock_gettime().
Le principe est de récupérer le temps avant et après l'exécution de la commande, puis de calculer la différence en millisecondes.
Le résultat est ensuite affiché dans le prompt à côté du code de retour.

6.Execution commandes avec arguments

<img width="628" height="102" alt="image" src="https://github.com/user-attachments/assets/eaa4b75b-8a15-41ca-bf5e-35d4fec26171" />

Le principe est de découper la commande saisie en plusieurs éléments et de les stocker dans un tableau argv.
La fonction execvp() permet ensuite d'exécuter la commande avec ses arguments.
Cette fonctionnalité est testée avec hostname -i et fortune -s.

7.Gestion des redirection stdin stdout avec '<'et '>'

<img width="893" height="307" alt="image" src="https://github.com/user-attachments/assets/439be900-3f70-4caf-b856-7967c81dab2d" />

Les redirections permettent de modifier l'entrée ou la sortie standard d'une commande.
      > : redirige le résultat d'une commande vers un fichier.
      < : permet de lire les données depuis un fichier.

8. Gestion de la redirection de type pipe avec ‘|’
   
<img width="925" height="176" alt="image" src="https://github.com/user-attachments/assets/0eacc578-dbba-4c2f-9069-f7b5f872a22a" />

Le pipe permet de transmettre directement le résultat d'une commande à une autre commande.
La fonction pipe() crée un canal de communication entre deux processus fils. La fonction dup2() permet ensuite de relier la sortie du premier processus à l'entrée du second.
La fermeture des descripteurs inutilisés est nécessaire pour éviter le blocage du programme.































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






