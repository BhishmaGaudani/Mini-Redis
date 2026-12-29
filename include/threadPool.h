#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <pthread.h>

#include "store.h"

#define QUEUE_SIZE 128

// A fixed set of worker threads that take clients from a shared queue.
typedef struct threadPool {
    pthread_t *threads;
    int numThreads;

    int queue[QUEUE_SIZE];   // client socket numbers, used as a circular queue
    int head;                // next client to take
    int count;               // clients waiting

    pthread_mutex_t lock;
    pthread_cond_t notEmpty; // signaled when a client is added
    pthread_cond_t notFull;  // signaled when a client is taken

    store *db;
} threadPool;

// Starts the worker threads. Returns NULL on failure.
threadPool *createPool(int numThreads, store *db);

// Adds a client to the queue. Waits if the queue is full.
void submitClient(threadPool *pool, int clientFd);

#endif
