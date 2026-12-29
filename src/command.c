// STEP 2: PING.           Test with: make testPing
// STEP 3: SET, GET, DEL.  Test with: make testCommands
// STEP 5: SET with EX.    Test with: make testExpiry
// STEP 6: write to log.   Test with: make testRecovery

#include "command.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "persistence.h"

void executeCommand(store *db, char *line, char *reply, int replySize) {
    // TODO 1: split line into words with strtok_r. Do not use strtok, because
    //         it is not safe with threads.
    // TODO 2: PING             -> "PONG"
    // TODO 3: SET key value    -> "OK"
    //         GET key          -> the value, or "(nil)"
    //         DEL key          -> "1" or "0"
    //         Lock db's mutex before touching the table and unlock it after.
    //         For GET, copy the value into reply before you unlock.
    // TODO 4: anything else, or missing words -> a message starting with "ERR"
    // TODO 5 (step 5): SET key value EX seconds
    //         expiresAt = time(NULL) + seconds. Reject 0 and negative numbers.
    // TODO 6 (step 6): while still holding the lock, and before you change the
    //         table, call logSet or logDelete if db's logFile is not NULL.
    (void)db;
    (void)line;
    snprintf(reply, replySize, "ERR not written yet");
}
