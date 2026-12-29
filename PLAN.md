# Build plan

Finish one step, get its test passing, commit, then move on.

| Done | Step | File to write | Test |
|---|---|---|---|
| [ ] | 1. Hash table | `src/hashTable.c` | `make testTable`, then `make testLeaks` |
| [ ] | 2. Server that answers `PING` | `src/server.c`, `src/command.c` | `make testPing` |
| [ ] | 3. `SET`, `GET`, `DEL` | `src/command.c` | `make testCommands` |
| [ ] | 4. Many clients at once | `src/threadPool.c`, `src/server.c` | `make testClients` |
| [ ] | 5. Key expiry | `src/hashTable.c`, `src/command.c` | `make testExpiry` |
| [ ] | 6. Crash recovery | `src/persistence.c`, `src/command.c` | `make testRecovery` |
| [ ] | 7. Speed test and README | your own benchmark | requests per second |

`src/main.c` is already complete. Every other file in `src/` has TODO comments
telling you what to write.

## How the files fit together

```
client -> server.c -> threadPool.c -> command.c -> hashTable.c   (memory)
                                          |
                                          +-----> persistence.c  (disk)
```

## Things that commonly go wrong

- **Partial reads:** one `read()` may return half a command, or two commands.
  Keep a buffer and only act on a full line.
- **Returning a pointer after unlocking:** another thread may free that value.
  Copy it into the reply while you still hold the lock.
- **Losing the log:** `fprintf` keeps data in a buffer inside your program.
  Call `fflush` after each write, or `kill -9` will lose it.
- **Expiry in the log:** save the time the key expires, not the number of
  seconds. Otherwise a restart gives old keys extra life.
