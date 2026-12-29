// Tests for step 1. Run with: make testTable

#include <stdio.h>
#include <string.h>

#include "hashTable.h"

static int numFailed = 0;

static void check(int passed, const char *name) {
    if (passed) {
        printf("PASS  %s\n", name);
    } else {
        printf("FAIL  %s\n", name);
        numFailed++;
    }
}

static int hasValue(hashTable *table, const char *key, const char *expected) {
    char *value = getValue(table, key);
    if (value == NULL) {
        return 0;
    }
    return strcmp(value, expected) == 0;
}

int main(void) {
    hashTable *table = createTable(4);
    if (table == NULL) {
        printf("FAIL  createTable returned NULL. Start with src/hashTable.c\n");
        return 1;
    }

    check(getValue(table, "missing") == NULL, "missing key returns NULL");

    check(setValue(table, "name", "Bhish", 0) == 0, "setValue returns 0");
    check(hasValue(table, "name", "Bhish"), "get returns the saved value");

    setValue(table, "name", "Gaudani", 0);
    check(hasValue(table, "name", "Gaudani"), "set replaces an old value");
    check((*table).numEntries == 1, "replacing does not add an entry");

    char key[32] = "copied";
    char value[32] = "original";
    setValue(table, key, value, 0);
    strcpy(key, "changed");
    strcpy(value, "changed");
    check(hasValue(table, "copied", "original"), "table keeps its own copies");

    check(deleteValue(table, "name") == 1, "delete returns 1");
    check(getValue(table, "name") == NULL, "deleted key is gone");
    check(deleteValue(table, "name") == 0, "deleting again returns 0");
    deleteValue(table, "copied");
    check((*table).numEntries == 0, "table is empty after deletes");

    // Enough keys to force collisions and several resizes.
    int numKeys = 1000;
    for (int i = 0; i < numKeys; i++) {
        snprintf(key, sizeof(key), "key%d", i);
        snprintf(value, sizeof(value), "value%d", i);
        setValue(table, key, value, 0);
    }
    int numFound = 0;
    for (int i = 0; i < numKeys; i++) {
        snprintf(key, sizeof(key), "key%d", i);
        snprintf(value, sizeof(value), "value%d", i);
        if (hasValue(table, key, value)) {
            numFound++;
        }
    }
    check(numFound == numKeys, "1000 keys are all found");
    check((*table).numEntries == numKeys, "numEntries is 1000");
    check((*table).numBuckets > 4, "table grew");

    int numDeleted = 0;
    for (int i = 0; i < numKeys; i += 2) {
        snprintf(key, sizeof(key), "key%d", i);
        numDeleted += deleteValue(table, key);
    }
    check(numDeleted == numKeys / 2, "every other key is deleted");
    check(hasValue(table, "key1", "value1"), "other keys are still there");

    freeTable(table);

    if (numFailed > 0) {
        printf("\n%d failed\n", numFailed);
        return 1;
    }
    printf("\nAll hash table tests passed\n");
    return 0;
}
