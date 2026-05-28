
#include <stdio.h>

#include <stdlib.h>

#include <pthread.h>

#include <semaphore.h>

#include <unistd.h>
 
#include "barber_mode.h"
 
#define WAITING_CHAIRS 3

#define CLIENT_COUNT 8
 
static sem_t waiting_clients;

static sem_t barber_ready;

static pthread_mutex_t waiting_room_mutex;
 
static int waiting_count = 0;

static int served_clients = 0;

static int rejected_clients = 0;
 
static void *barber_thread(void *arg) {

    (void)arg;
 
    while (1) {

        sem_wait(&waiting_clients);
 
        pthread_mutex_lock(&waiting_room_mutex);
 
        if (served_clients + rejected_clients >= CLIENT_COUNT && waiting_count == 0) {

            pthread_mutex_unlock(&waiting_room_mutex);

            break;

        }
 
        waiting_count--;

        printf("Barbier: réveille, prend un client. Clients en attente: %d\n", waiting_count);
 
        sem_post(&barber_ready);
 
        pthread_mutex_unlock(&waiting_room_mutex);
 
        printf("Barbier: coupe les cheveux...\n");

        usleep(300000);
 
        pthread_mutex_lock(&waiting_room_mutex);

        served_clients++;

        printf("Barbier: client servi. Total servis: %d\n", served_clients);
 
        if (served_clients + rejected_clients >= CLIENT_COUNT && waiting_count == 0) {

            pthread_mutex_unlock(&waiting_room_mutex);

            break;

        }
 
        pthread_mutex_unlock(&waiting_room_mutex);

    }
 
    printf("Barbier: fermeture du salon.\n");

    pthread_exit(0);

}
 
static void *client_thread(void *arg) {

    int client_id = *((int *)arg);
 
    usleep((useconds_t)(client_id * 100000));
 
    printf("Client %d: arrive au salon.\n", client_id);
 
    pthread_mutex_lock(&waiting_room_mutex);
 
    if (waiting_count < WAITING_CHAIRS) {

        waiting_count++;

        printf("Client %d: attend. Clients en attente: %d\n", client_id, waiting_count);
 
        sem_post(&waiting_clients);
 
        pthread_mutex_unlock(&waiting_room_mutex);
 
        sem_wait(&barber_ready);

        printf("Client %d: est pris par le barbier.\n", client_id);

    } else {

        rejected_clients++;

        printf("Client %d: quitte le salon, aucune chaise disponible. Total rejetés: %d\n",

               client_id,

               rejected_clients);
 
        pthread_mutex_unlock(&waiting_room_mutex);

    }
 
    pthread_exit(0);

}
 
int run_barber_simulation(void) {

    pthread_t barber;

    pthread_t clients[CLIENT_COUNT];

    int client_ids[CLIENT_COUNT];
 
    waiting_count = 0;

    served_clients = 0;

    rejected_clients = 0;
 
    printf("\nSimulation du problème classique: Barbier endormi\n");

    printf("Nombre de chaises dans la salle d'attente: %d\n", WAITING_CHAIRS);

    printf("Nombre total de clients: %d\n", CLIENT_COUNT);

    printf("Synchronisation utilisée: sem_t + pthread_mutex_t\n\n");
 
    if (sem_init(&waiting_clients, 0, 0) == -1) {

        perror("sem_init waiting_clients");

        return -1;

    }
 
    if (sem_init(&barber_ready, 0, 0) == -1) {

        perror("sem_init barber_ready");

        sem_destroy(&waiting_clients);

        return -1;

    }
 
    if (pthread_mutex_init(&waiting_room_mutex, NULL) != 0) {

        perror("pthread_mutex_init");

        sem_destroy(&waiting_clients);

        sem_destroy(&barber_ready);

        return -1;

    }
 
    if (pthread_create(&barber, NULL, barber_thread, NULL) != 0) {

        perror("pthread_create barber");

        pthread_mutex_destroy(&waiting_room_mutex);

        sem_destroy(&waiting_clients);

        sem_destroy(&barber_ready);

        return -1;

    }
 
    for (int i = 0; i < CLIENT_COUNT; i++) {

        client_ids[i] = i + 1;
 
        if (pthread_create(&clients[i], NULL, client_thread, &client_ids[i]) != 0) {

            perror("pthread_create client");

            return -1;

        }

    }
 
    for (int i = 0; i < CLIENT_COUNT; i++) {

        pthread_join(clients[i], NULL);

    }
 
    sem_post(&waiting_clients);

    pthread_join(barber, NULL);
 
    printf("\nRésumé simulation barbier endormi:\n");

    printf("  Clients servis  : %d\n", served_clients);

    printf("  Clients rejetés : %d\n", rejected_clients);

    printf("  Total clients   : %d\n", CLIENT_COUNT);
 
    pthread_mutex_destroy(&waiting_room_mutex);

    sem_destroy(&waiting_clients);

    sem_destroy(&barber_ready);
 
    return 0;

}

