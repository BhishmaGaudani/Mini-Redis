#ifndef HASH_TABLE_H
#define HASH_TABLE_H

// One key and its value. Entries in the same bucket form a linked list.
typedef struct entry {
    char *key;
    char *value;
    long expiresAt;      // Unix time in seconds, 0 means it never expires
    struct entry *next;
} entry;

typedef struct hashTable {
    entry **buckets;     // array of linked lists
    int numBuckets;
    int numEntries;
} hashTable;

// Makes an empty table. Returns NULL if malloc fails.
hashTable *createTable(int numBuckets);

// Turns a key into a number.
unsigned long hashKey(const char *key);

// Adds a key, or replaces its value and expiry if it already exists.
// The table keeps its own copies of key and value.
// Returns 0 on success, -1 on failure.
int setValue(hashTable *table, const char *key, const char *value, long expiresAt);

// Returns the value, or NULL if the key is missing or expired.
// The table still owns the returned string, so do not free it.
char *getValue(hashTable *table, const char *key);

// Returns 1 if the key was deleted, 0 if it did not exist.
int deleteValue(hashTable *table, const char *key);

// Frees every entry, the buckets, and the table.
void freeTable(hashTable *table);

#endif
