# Network Programming in C

Linux TCP/IP socket programming examples written in C.

The `main` branch contains a multi-client chat server. The server creates a
POSIX thread for each connected client and broadcasts received messages to the
other clients.

## Requirements

- Linux or another POSIX-compatible environment
- GCC
- GNU Make
- POSIX Threads (`pthread`)

## Build

```bash
cd socket_programming
make
```

This creates the `server` and `client` executables.

## Run

Start the server with a port number:

```bash
./server 8080
```

Open another terminal for each client and connect using the same port:

```bash
./client 8080
```

Enter a nickname when prompted, then type messages. Enter `exit` to close a
client.

## Project Structure

```text
socket_programming/
|-- Makefile
|-- server.c    # Accepts clients and broadcasts messages using threads
`-- client.c    # Sends user input and receives messages on a separate thread
```

## Branches

- `main`: multi-threaded chat server and client
- `RO_server`: basic single-client read-only server example
