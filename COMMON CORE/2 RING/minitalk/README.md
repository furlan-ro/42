minitalk — message exchange with signals

Overview

`minitalk` is a small client/server project where messages are sent bit by bit using UNIX signals. The server reconstructs the text and prints it back once the transmission is complete.

What to expect

- A server that prints its PID and waits for incoming messages.
- A client that converts characters into signals and sends them to the server.
- Signal handling that stays stable while messages are in flight.

Build

```bash
make
```

Run

1. Start the server with `./server`.
2. Copy the PID shown by the server.
3. Send a message with `./client <server_pid> "Hello world"`.

Notes

- Keep the server output readable so it is easy to test with multiple messages.
- Check how acknowledgements are handled if you implemented them.
- Add a short example session in the README if you want to show the expected flow.

Author: Rodrigo Furlan Silva
