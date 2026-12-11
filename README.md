# minitalk

A client and a server in C that pass a text message from one process to another using only two signals, SIGUSR1 and SIGUSR2.

![The server types out its MINITALK banner and PID, then the client sends an English and a Japanese message and the server prints both](assets/minitalk.gif)

## Example

Start the server in one terminal. It types out a banner in pink-to-violet block letters with its PID, then prints each message it receives:

```sh
$ ./server

  ███╗   ███╗██╗███╗   ██╗██╗████████╗ █████╗ ██╗     ██╗  ██╗
  ████╗ ████║██║████╗  ██║██║╚══██╔══╝██╔══██╗██║     ██║ ██╔╝
  ██╔████╔██║██║██╔██╗ ██║██║   ██║   ███████║██║     █████╔╝
  ██║╚██╔╝██║██║██║╚██╗██║██║   ██║   ██╔══██║██║     ██╔═██╗
  ██║ ╚═╝ ██║██║██║ ╚████║██║   ██║   ██║  ██║███████╗██║  ██╗
  ╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝╚═╝   ╚═╝   ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝

  text over UNIX signals · SIGUSR1 = 1, SIGUSR2 = 0

  ● server pid 77205 · waiting for a client

こんにちは 42 🌸
```

Send a message from another terminal. The client exits once the server confirms the whole message arrived:

```sh
$ ./client 77205 'こんにちは 42 🌸'
Success signal received from server.
```

## How it works

- One signal per bit. The client walks each byte from the most significant bit down (`c & (0x80 >> bit)`) and sends SIGUSR1 for a 1 and SIGUSR2 for a 0. The character `4` (`0x34`, `00110100`) goes out as USR2 USR2 USR1 USR1 USR2 USR1 USR2 USR2.
- The server rebuilds bytes in its signal handler, which is installed with `sigaction` and `SA_SIGINFO`. It keeps three `static` variables: the bit index, the byte being built, and the client's PID taken from `info->si_pid`. After 8 bits it writes the byte to stdout and starts over. Both SIGUSR1 and SIGUSR2 are in `sa_mask`, so neither can interrupt the handler while it updates its state.
- Every bit is acknowledged. Standard signals do not queue: two SIGUSR1 sent close together can arrive as one. So the server answers each bit with SIGUSR1, and the client does not send the next bit until that answer sets its `volatile sig_atomic_t` flag. It waits in a `usleep(42)` loop, and the incoming signal cuts the sleep short.
- After the last character the client sends a `'\0'` byte. The server prints a newline and replies with SIGUSR2 instead of SIGUSR1, and the client's SIGUSR2 handler prints the success line and exits.
- The server writes each byte as it arrives and never decodes text, so UTF-8 such as Japanese or emoji comes through unchanged.

A 4000-byte message plus its terminating null byte takes 32,008 signals from the client and 32,008 acknowledgements from the server. Measured on an Apple M5 MacBook Air, the whole client run for that message took 0.21 to 0.29 s over 25 runs, with a median of 0.23 s: about 7 µs per bit, acknowledgement included.

## Build and run

```sh
make
./server
./client <server_pid> "your message"
```

`make` also builds the bundled `ft_printf` in `printf/`. Stop the server with Ctrl-C.
