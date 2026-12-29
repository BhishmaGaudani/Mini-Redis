# Mini Redis

An in-memory key-value database written from scratch in C. Clients connect over TCP and store, read, and delete values.

> **Status:** in progress. See [PLAN.md](PLAN.md) for what is done.

## Planned features

- Hash table that grows as data is added
- `PING`, `SET`, `GET`, `DEL`, and key expiry
- Thread pool, so many clients can connect at once
- Log file on disk, so data survives a crash

## Build and run

```bash
make          # build
make run      # start the server on port 6379
```

In a second terminal:

```bash
nc localhost 6379
```

To choose a port and log file: `./miniRedis 7000 myData.log`

## Commands

| Command | Reply |
|---|---|
| `PING` | `PONG` |
| `SET key value` | `OK` |
| `SET key value EX seconds` | `OK`, and the key disappears after that many seconds |
| `GET key` | the value, or `(nil)` |
| `DEL key` | `1` if deleted, `0` if it did not exist |

Each command is one line of text. Keys and values cannot contain spaces.

## Tests

```bash
make test        # all tests
make testLeaks   # hash table tests under Valgrind
```
