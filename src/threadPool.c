// STEP 4: the thread pool. Test with: make testClients

#include "threadPool.h"

#include <stdlib.h>

#include "server.h"

// TODO: write the function that every worker thread runs:
//           static void *workerLoop(void *arg)
//       Loop forever:
//         1. lock the pool
//         2. while count is 0, pthread_cond_wait on notEmpty
//         3. take the client at head, move head forward, subtract 1 from count
//         4. signal notFull, then unlock
//         5. call handleClient (after unlocking, or only one client runs)

threadPool *createPool(int numThreads, store *db) {
    // TODO 1: malloc the pool and its threads array.
    // TODO 2: set head and count to 0, and set up the lock and both conditions.
    // TODO 3: pthread_create each worker, passing the pool as its argument.
    (void)numThreads;
    (void)db;
    return NULL;
}

void submitClient(threadPool *pool, int clientFd) {
    // TODO 1: lock, and while the queue is full, wait on notFull.
    // TODO 2: put clientFd at index (head + count) % QUEUE_SIZE, add 1 to count.
    // TODO 3: signal notEmpty, then unlock.
    (void)pool;
    (void)clientFd;
}
