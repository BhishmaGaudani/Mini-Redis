#ifndef COMMAND_H
#define COMMAND_H

#include "store.h"

// Runs one command, such as "SET name Bhish", and writes the answer to reply.
// line has no newline at the end, and this function may change it.
// The reply should not end in a newline; the server adds it.
void executeCommand(store *db, char *line, char *reply, int replySize);

#endif
