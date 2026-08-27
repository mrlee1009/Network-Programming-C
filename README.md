# Read-Only TCP Server

This branch is an early Linux TCP socket programming example. It demonstrates
a blocking server that accepts one client at a time and a client that sends a
fixed message before disconnecting.

## Learning Goals

- Create TCP sockets with `socket()`
- Bind and listen on a server port
- Accept a client connection
- Connect a client to `127.0.0.1`
- Exchange data with `send()` and `read()`

## Requirements

- Linux or another POSIX-compatible environment
- GCC

## Source Files

```text
socket_programming/
|-- server.c    # Accepts a connection and reads incoming bytes
`-- client.c    # Connects locally and sends a fixed message
```

## Intended Build and Run Flow

Compile each program from the project root:

```bash
gcc -Wall -g -o server socket_programming/server.c
gcc -Wall -g -o client socket_programming/client.c
```

Start the server with a port number, then run the client with the same port in
another terminal:

```bash
./server 8080
./client 8080
```

## Current Status

This branch is preserved as a learning checkpoint. The byte-printing statement
in `server.c` is incomplete, so the server must be completed before it can be
compiled and run. Multi-client handling and POSIX threads are implemented on
the `main` branch.
