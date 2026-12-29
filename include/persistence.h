#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include <stdio.h>

#include "hashTable.h"

// Rebuilds the table from the log file. A missing file is not an error.
// Returns 0 on success, -1 on failure.
int replayLog(hashTable *table, const char *path);

// Opens the log so new lines go at the end. Returns NULL on failure.
FILE *openLog(const char *path);

// Each adds one line to the log. Returns 0 on success, -1 on failure.
int logSet(FILE *logFile, const char *key, const char *value, long expiresAt);
int logDelete(FILE *logFile, const char *key);

#endif
