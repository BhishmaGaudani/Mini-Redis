// STEP 1: the hash table. Test with: make testTable
// STEP 5: expiry.            Test with: make testExpiry

#include "hashTable.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

hashTable *createTable(int numBuckets) {
    // TODO 1: malloc the hashTable.
    // TODO 2: calloc the buckets array, so every bucket starts as NULL.
    // TODO 3: set numBuckets and numEntries, then return the table.
    //         If a malloc fails, free what you already have and return NULL.
    (void)numBuckets;
    return NULL;
}

unsigned long hashKey(const char *key) {
    // TODO: use the djb2 hash. Start with hash = 5381, then for every
    //       character do: hash = hash * 33 + character
    (void)key;
    return 0;
}

// TODO: write a helper here called resizeTable that doubles numBuckets.
//       Every entry must move, because hashKey(key) % numBuckets changes.
//       Make it static, since only this file uses it.

int setValue(hashTable *table, const char *key, const char *value, long expiresAt) {
    // TODO 1: look for the key in its bucket. If it is there, free the old
    //         value, save a copy of the new one (strdup), and update expiresAt.
    // TODO 2: otherwise make a new entry with copies of key and value, and
    //         put it at the front of the bucket's list.
    // TODO 3: add 1 to numEntries. If there are now more entries than
    //         buckets, resize.
    (void)table;
    (void)key;
    (void)value;
    (void)expiresAt;
    return -1;
}

char *getValue(hashTable *table, const char *key) {
    // TODO 1: walk the bucket's list and compare keys with strcmp.
    // TODO 2 (step 5): if expiresAt is not 0 and time(NULL) >= expiresAt,
    //         delete the key and return NULL.
    (void)table;
    (void)key;
    return NULL;
}

int deleteValue(hashTable *table, const char *key) {
    // TODO: find the entry while remembering the one before it, unlink it,
    //       then free its key, its value, and the entry itself.
    //       Watch out for deleting the first entry in a bucket.
    (void)table;
    (void)key;
    return 0;
}

void freeTable(hashTable *table) {
    // TODO: free every entry in every bucket, then buckets, then the table.
    //       Save the next pointer before you free an entry.
    (void)table;
}
