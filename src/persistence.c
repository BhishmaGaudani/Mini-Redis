// STEP 6: crash recovery. Test with: make testRecovery
//
// The log has one change per line:
//     SET key value expiresAt
//     DEL key

#include "persistence.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

int replayLog(hashTable *table, const char *path) {
    // TODO 1: fopen the file for reading. If it does not exist, return 0,
    //         because that just means this is the first run.
    // TODO 2: read each line with fgets and apply it with setValue or
    //         deleteValue.
    // TODO 3: for a SET that has already expired, delete the key instead.
    // TODO 4: skip a last line with no '\n'. The server crashed while
    //         writing it. (Bonus: also cut it off the file with truncate, so
    //         the next write does not get glued onto it.)
    (void)table;
    (void)path;
    return 0;
}

FILE *openLog(const char *path) {
    // TODO: open the file in append mode ("a").
    (void)path;
    return NULL;
}

int logSet(FILE *logFile, const char *key, const char *value, long expiresAt) {
    // TODO: fprintf the line, then fflush so it leaves this program.
    (void)logFile;
    (void)key;
    (void)value;
    (void)expiresAt;
    return -1;
}

int logDelete(FILE *logFile, const char *key) {
    // TODO: same idea as logSet.
    (void)logFile;
    (void)key;
    return -1;
}
