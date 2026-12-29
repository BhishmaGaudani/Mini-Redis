// STEP 1: the hash table. Test with: make testTable
// STEP 5: expiry.            Test with: make testExpiry

#include "hashTable.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

hashTable *createTable(int numBuckets) {
    if (numBuckets <= 0) {
        return NULL;
    }

    hashTable *table = malloc(sizeof(hashTable));
    if (table == NULL) {
        return NULL;
    }

    // calloc fills the array with zeros, so every bucket starts as NULL.
    (*table).buckets = calloc(numBuckets, sizeof(entry *));
    if ((*table).buckets == NULL) {
        free(table);
        return NULL;
    }

    (*table).numBuckets = numBuckets;
    (*table).numEntries = 0;
    return table;
}

// djb2 hash
unsigned long hashKey(const char *key) {
    unsigned long hash = 5381;
    for (int i = 0; key[i] != '\0'; i++) {
        hash = hash * 33 + (unsigned char)key[i];
    }
    return hash;
}

// Finds the entry for a key, or returns NULL.
static entry *findEntry(hashTable *table, const char *key) {
    int index = hashKey(key) % (*table).numBuckets;
    entry *cur = (*table).buckets[index];
    while (cur != NULL) {
        if (strcmp((*cur).key, key) == 0) {
            return cur;
        }
        cur = (*cur).next;
    }
    return NULL;
}

// Doubles the number of buckets and moves every entry to its new bucket.
static void resizeTable(hashTable *table) {
    int newNumBuckets = (*table).numBuckets * 2;
    entry **newBuckets = calloc(newNumBuckets, sizeof(entry *));
    if (newBuckets == NULL) {
        return; // the old table still works, just a little slower
    }

    for (int i = 0; i < (*table).numBuckets; i++) {
        entry *cur = (*table).buckets[i];
        while (cur != NULL) {
            entry *nextEntry = (*cur).next; // save it before changing next
            int newIndex = hashKey((*cur).key) % newNumBuckets;
            (*cur).next = newBuckets[newIndex];
            newBuckets[newIndex] = cur;
            cur = nextEntry;
        }
    }

    free((*table).buckets);
    (*table).buckets = newBuckets;
    (*table).numBuckets = newNumBuckets;
}

int setValue(hashTable *table, const char *key, const char *value, long expiresAt) {
    char *valueCopy = strdup(value);
    if (valueCopy == NULL) {
        return -1;
    }

    // Case 1: the key already exists, so replace its value.
    entry *found = findEntry(table, key);
    if (found != NULL) {
        free((*found).value);
        (*found).value = valueCopy;
        (*found).expiresAt = expiresAt;
        return 0;
    }

    // Case 2: new key, so make a new entry.
    entry *newEntry = malloc(sizeof(entry));
    if (newEntry == NULL) {
        free(valueCopy);
        return -1;
    }
    (*newEntry).key = strdup(key);
    if ((*newEntry).key == NULL) {
        free(valueCopy);
        free(newEntry);
        return -1;
    }
    (*newEntry).value = valueCopy;
    (*newEntry).expiresAt = expiresAt;

    // Put it at the front of its bucket's list.
    int index = hashKey(key) % (*table).numBuckets;
    (*newEntry).next = (*table).buckets[index];
    (*table).buckets[index] = newEntry;
    (*table).numEntries++;

    if ((*table).numEntries > (*table).numBuckets) {
        resizeTable(table);
    }
    return 0;
}

char *getValue(hashTable *table, const char *key) {
    entry *found = findEntry(table, key);
    if (found == NULL) {
        return NULL;
    }
    // TODO (step 5): if expiresAt is not 0 and time(NULL) >= expiresAt,
    //                delete the key and return NULL.
    return (*found).value;
}

int deleteValue(hashTable *table, const char *key) {
    int index = hashKey(key) % (*table).numBuckets;
    entry *prev = NULL;
    entry *cur = (*table).buckets[index];

    while (cur != NULL) {
        if (strcmp((*cur).key, key) == 0) {
            if (prev == NULL) {
                (*table).buckets[index] = (*cur).next; // first in the list
            } else {
                (*prev).next = (*cur).next;
            }
            free((*cur).key);
            free((*cur).value);
            free(cur);
            (*table).numEntries--;
            return 1;
        }
        prev = cur;
        cur = (*cur).next;
    }
    return 0;
}

void freeTable(hashTable *table) {
    if (table == NULL) {
        return;
    }
    for (int i = 0; i < (*table).numBuckets; i++) {
        entry *cur = (*table).buckets[i];
        while (cur != NULL) {
            entry *nextEntry = (*cur).next; // save it before freeing cur
            free((*cur).key);
            free((*cur).value);
            free(cur);
            cur = nextEntry;
        }
    }
    free((*table).buckets);
    free(table);
}
