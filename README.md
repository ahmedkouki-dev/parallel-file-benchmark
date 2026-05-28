
# Parallel File Processing & Benchmarking
 
Projet réalisé pour le module Systèmes d'Exploitation Avancé 1.
 
## Description
 
Ce projet traite un fichier texte volumineux et compare plusieurs modes d'exécution :
 
- séquentiel

- multiprocessus avec pipe

- multiprocessus avec mémoire partagée

- multiprocessus avec message queue

- multithread

- hybride multiprocessus + multithreads

- recouvrement avec exec

- simulation du barbier endormi avec sémaphores
 
Le programme calcule :
 
- le nombre de lignes

- le nombre de mots

- le nombre de caractères

- le temps d'exécution
 
## Compilation
 
make
 
## Générer un fichier volumineux
 
./scripts/generate_large_file.sh 100000
 
## Lancer les benchmarks
 
./scripts/run_benchmarks.sh data/large_test.txt 4 4
 
## Exemples d'exécution
 
./parallel_benchmark -f data/large_test.txt -m sequential -p 1 -t 1

./parallel_benchmark -f data/large_test.txt -m process -p 4 -t 1

./parallel_benchmark -f data/large_test.txt -m shm -p 4 -t 1

./parallel_benchmark -f data/large_test.txt -m mq -p 4 -t 1

./parallel_benchmark -f data/large_test.txt -m thread -p 1 -t 4

./parallel_benchmark -f data/large_test.txt -m hybrid -p 2 -t 2

./parallel_benchmark -f data/large_test.txt -m exec -p 1 -t 1

./parallel_benchmark -f data/test.txt -m barber -p 1 -t 1
 
## Technologies utilisées
 
- C

- GCC

- Makefile

- fork

- waitpid

- pipe

- mmap

- semaphores

- message queues

- pthreads

- exec

