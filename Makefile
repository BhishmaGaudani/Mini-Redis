CC = gcc
CFLAGS = -std=c11 -D_GNU_SOURCE -Wall -Wextra -g -pthread -Iinclude

SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:src/%.c=build/%.o)
HEADERS = $(wildcard include/*.h)

# Build the server
miniRedis: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

build/%.o: src/%.c $(HEADERS)
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

# Build and start the server on port 6379
run: miniRedis
	./miniRedis

# Step 1: hash table tests
build/testHashTable: tests/testHashTable.c src/hashTable.c $(HEADERS)
	@mkdir -p build
	$(CC) $(CFLAGS) -o $@ tests/testHashTable.c src/hashTable.c

testTable: build/testHashTable
	./build/testHashTable

# Step 1: same tests, but also look for memory leaks
testLeaks: build/testHashTable
	valgrind --leak-check=full --error-exitcode=1 ./build/testHashTable

# Steps 2 to 6: these start the real server and talk to it
testPing: miniRedis
	bash tests/testServer.sh ping

testCommands: miniRedis
	bash tests/testServer.sh commands

testClients: miniRedis
	bash tests/testServer.sh clients

testExpiry: miniRedis
	bash tests/testServer.sh expiry

testRecovery: miniRedis
	bash tests/testServer.sh recovery

# Everything
test: testTable testPing testCommands testClients testExpiry testRecovery

clean:
	rm -rf build miniRedis

.PHONY: run test testTable testLeaks testPing testCommands testClients testExpiry testRecovery clean
