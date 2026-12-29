#ifndef SERVER_H
#define SERVER_H

#include "store.h"

#define MAX_LINE 1024

// Listens on the port and serves clients forever.
// Only returns if something goes wrong, and then returns -1.
int startServer(int port, int numThreads, store *db);

// Talks to one client until it disconnects, then closes the socket.
void handleClient(int clientFd, store *db);

#endif
