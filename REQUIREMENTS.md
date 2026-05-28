
# Spécification technique du projet
 
## Titre
 
Parallel File Processing & Benchmarking
 
## Domaine choisi
 
Traitement de fichiers volumineux.
 
## Objectif
 
Comparer plusieurs modes d'exécution pour traiter un fichier texte volumineux et mesurer les performances.
 
Le programme calcule :
 
- nombre de lignes

- nombre de mots

- nombre de caractères

- temps d'exécution
 
## Environnement technique
 
- Système : Ubuntu Linux / WSL2

- Langage : C

- Compilateur : gcc

- Build : Makefile

- Bibliothèques : pthread, rt, POSIX IPC
 
## Compilation
 
make
 
## Exécution générale
 
./parallel_benchmark -f <fichier> -m <mode> -p <processus> -t <threads>
 
## Paramètres
 
- -f : chemin du fichier à traiter

- -m : mode d'exécution

- -p : nombre de processus

- -t : nombre de threads

- -h : aide
 
## Modes implémentés
 
### 1. sequential
 
Traitement séquentiel avec un seul processus.
 
### 2. process
 
Traitement multiprocessus avec fork().
 
Communication utilisée :
 
- pipe()

- read()

- write()
 
### 3. shm
 
Traitement multiprocessus avec mémoire partagée.
 
Techniques utilisées :
 
- mmap()

- sem_t

- sem_wait()

- sem_post()
 
### 4. mq
 
Traitement multiprocessus avec file de messages POSIX.
 
Techniques utilisées :
 
- mq_open()

- mq_send()

- mq_receive()

- mq_close()

- mq_unlink()
 
### 5. thread
 
Traitement multithread.
 
Techniques utilisées :
 
- pthread_create()

- pthread_join()
 
### 6. hybrid
 
Traitement hybride avec plusieurs processus et plusieurs threads par processus.
 
Techniques utilisées :
 
- fork()

- pipe()

- pthread_create()

- pthread_join()
 
### 7. exec
 
Recouvrement avec une solution logicielle existante.
 
Techniques utilisées :
 
- fork()

- execlp()

- waitpid()
 
Commande exécutée :
 
wc -l -w -m
 
### 8. barber
 
Simulation du problème classique du barbier endormi.
 
Techniques utilisées :
 
- sem_t

- pthread_mutex_t

- pthread_create()

- pthread_join()
 
## Communication interprocessus
 
Le projet utilise :
 
- pipe

- mémoire partagée

- message queue
 
## Synchronisation
 
Le projet utilise :
 
- waitpid()

- pthread_join()

- sémaphores POSIX

- mutex pthread
 
## Benchmarking
 
Le temps d'exécution est mesuré avec :
 
clock_gettime(CLOCK_MONOTONIC)
 
Script de benchmark :
 
./scripts/run_benchmarks.sh data/large_test.txt 4 4
 
## Génération de fichier volumineux
 
./scripts/generate_large_file.sh 100000
 
## Livrables
 
- Code source sur GitHub

- README.md

- REQUIREMENTS.md

- Vidéo démo

- Présentation

