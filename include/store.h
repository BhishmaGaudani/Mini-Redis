#ifndef STORE_H
#define STORE_H

#include <pthread.h>
#include <stdio.h>

#include "hashTable.h"

// Everything the worker threads share.
// Hold the lock whenever you use table or logFile.
typedef struct store {
    hashTable *table;
    FILE *logFile;       // NULL until step 6 is written
    pthread_mutex_t lock;
} store;

#endif
