#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 3

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

sem_t empty_slots;
sem_t full;
sem_t mutex;

// Producer
void* producer(void* arg) {
    int id = *((int*)arg);
    int item;

    for(int i = 0; i < 5; i++) {
        item = rand() % 100;

        sem_wait(&empty_slots);
        sem_wait(&mutex);

        buffer[in] = item;
        printf("Producer %d produced %d at %d\n", id, item, in);

        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&full);

        sleep(1);
    }
    return NULL;
}

// Consumer
void* consumer(void* arg) {
    int id = *((int*)arg);
    int item;

    for(int i = 0; i < 5; i++) {

        sem_wait(&full);
        sem_wait(&mutex);

        item = buffer[out];
        printf("Consumer %d consumed %d from %d\n", id, item, out);

        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&empty_slots);

        sleep(1);
    }
    return NULL;
}

int main() {

    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];

    int p_ids[NUM_PRODUCERS];
    int c_ids[NUM_CONSUMERS];

    // Initialize semaphores
    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);

    // Create producer threads
    for(int i = 0; i < NUM_PRODUCERS; i++) {
        p_ids[i] = i + 1;
        pthread_create(&producers[i], NULL, producer, &p_ids[i]);
    }

    // Create consumer threads
    for(int i = 0; i < NUM_CONSUMERS; i++) {
        c_ids[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer, &c_ids[i]);
    }

    // Join threads
    for(int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    for(int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Destroy semaphores
    sem_destroy(&empty_slots);
    sem_destroy(&full);
    sem_destroy(&mutex);

    return 0;
}