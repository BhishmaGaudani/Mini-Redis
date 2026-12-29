// This file is complete. It sets everything up and starts the server.

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#include "persistence.h"
#include "server.h"
#include "store.h"

#define DEFAULT_PORT 6379
#define DEFAULT_LOG "miniRedis.log"
#define START_BUCKETS 16
#define NUM_THREADS 32

int main(int argc, char **argv) {
    int port = DEFAULT_PORT;
    const char *logPath = DEFAULT_LOG;

    if (argc > 1) {
        port = atoi(argv[1]);
    }
    if (argc > 2) {
        logPath = argv[2];
    }
    if (port <= 0 || port > 65535) {
        fprintf(stderr, "Usage: %s [port] [logFile]\n", argv[0]);
        return 1;
    }

    // Without this, writing to a client that has left would kill the server.
    signal(SIGPIPE, SIG_IGN);

    store db;
    pthread_mutex_init(&db.lock, NULL);

    db.table = createTable(START_BUCKETS);
    if (db.table == NULL) {
        fprintf(stderr, "Could not create the hash table. Is step 1 finished?\n");
        return 1;
    }

    // Load the old data first, then open the log for new changes.
    if (replayLog(db.table, logPath) != 0) {
        fprintf(stderr, "Could not read %s\n", logPath);
        return 1;
    }
    db.logFile = openLog(logPath);
    if (db.logFile == NULL) {
        fprintf(stderr, "Warning: no log file, so data will not be saved (step 6)\n");
    }

    printf("Starting Mini Redis on port %d\n", port);
    fflush(stdout);
    startServer(port, NUM_THREADS, &db);

    fprintf(stderr, "The server stopped. Is step 2 finished?\n");
    if (db.logFile != NULL) {
        fclose(db.logFile);
    }
    freeTable(db.table);
    pthread_mutex_destroy(&db.lock);
    return 1;
}
