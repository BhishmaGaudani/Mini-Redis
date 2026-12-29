// STEP 2: one client at a time. Test with: make testPing
// STEP 4: many clients.         Test with: make testClients

#include "server.h"

#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "command.h"
#include "threadPool.h"

void handleClient(int clientFd, store *db) {
    // TODO 1: read() into a buffer in a loop until it returns 0 (client left)
    //         or -1 (error).
    // TODO 2: while the buffer has a full line (look for '\n'), cut that line
    //         out, remove a '\r' at the end if there is one, and pass it to
    //         executeCommand. Keep leftover bytes for the next read.
    // TODO 3: send the reply followed by '\n'. write() may send only part of
    //         it, so loop until everything is sent.
    // TODO 4: if a line is longer than MAX_LINE, disconnect the client.
    (void)db;
    close(clientFd);
}

int startServer(int port, int numThreads, store *db) {
    // TODO 1: socket(AF_INET, SOCK_STREAM, 0)
    // TODO 2: setsockopt with SO_REUSEADDR, so you can restart right away.
    // TODO 3: fill in a struct sockaddr_in, then bind. Use htons for the port
    //         and htonl(INADDR_LOOPBACK) for the address, so that only
    //         programs on this machine can connect.
    // TODO 4: listen
    // TODO 5: loop forever: accept a client, then call handleClient.
    // TODO 6 (step 4): create a thread pool before the loop, and call
    //         submitClient instead of handleClient.
    (void)port;
    (void)numThreads;
    (void)db;
    return -1;
}
