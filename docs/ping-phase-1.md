# `ping.c`: Phase 1

## Purpose

This program sends one ICMP Echo Request to an IPv4 address, waits for one packet on a raw ICMP socket, and prints how many bytes it received. It demonstrates the basic send-and-receive path behind `ping`.

## Program flow

1. **Check the command line.** The program expects exactly one argument: an IPv4 address. Otherwise, it prints a usage message and exits.
2. **Parse the address.** `inet_pton` converts the dotted IPv4 string into the network-address representation stored in `dst`. Invalid input produces `bad address`.
3. **Open a raw socket.** `socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)` creates an IPv4 socket for ICMP packets. Creating a raw socket may require elevated privileges or a suitable capability.
4. **Build the Echo Request.** The ICMP header is cleared, its type is set to `ICMP_ECHO`, and its identifier and sequence number are set. `htons` converts those 16-bit fields to network byte order.
5. **Calculate the checksum.** `checksum` adds the header's 16-bit words, folds carry bits back into the sum, and returns the one's complement. The result is placed in the header before sending.
6. **Send the packet.** `sendto` transmits the ICMP header to the parsed destination. On failure, `perror` reports the system error.
7. **Wait for a packet.** `recvfrom` blocks until data arrives on the socket and copies up to 1024 bytes into `buf`. The program prints the received byte count, then closes the socket.

## Current limits

This phase sends only one request and reports only the length of the first received packet. It does not verify that the packet is an Echo Reply from the requested address or that its identifier and sequence number match. It also has no timeout, retry loop, or round-trip timing. The checksum implementation has portability considerations for odd-length data and memory alignment; see [checksum-study-notes.md](checksum-study-notes.md).

## Running it

Build from the repository root:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -o ping ping.c
```

Then run it with an IPv4 address:

```sh
./ping 127.0.0.1
```
