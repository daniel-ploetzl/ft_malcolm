# ft_malcolm

A minimal **ARP spoofing** (ARP cache poisoning) tool written in C for Linux, built
on `AF_PACKET` raw sockets. It waits for a specific target to ask, over ARP, for the
IPv4 address of a host you want to impersonate, then answers with a single forged ARP
reply that maps that IP to a MAC address you control. This is the 42 school
`ft_malcolm` project.

> ⚠️ **For authorised learning and testing only.** Run it only on networks you own or
> have explicit permission to test. ARP spoofing is a man in the middle technique.
> Using it against systems without consent is illegal in most jurisdictions.

## How it works

1. **Privilege check.** Opening a raw packet socket needs `CAP_NET_RAW`, so the
   program refuses to start unless it runs as root, checked through the effective UID.
2. **Validate arguments.** The four address strings are parsed and converted to wire
   form before any socket opens. An invalid argument is named and the program exits.
3. **Listen.** A raw `AF_PACKET` socket receives ARP frames across the host
   interfaces. Padded frames and unrelated traffic are ignored.
4. **Match.** The program acts only on an ARP request that comes from the target (its
   IP and MAC) asking who owns the source IP you impersonate.
5. **Forge and send.** It builds an ARP reply claiming the source IP lives at the
   source MAC and unicasts it back to the target, on the same interface the request
   arrived on. It then exits with one reply and a clean shutdown.

## Build

```sh
make        # produces ./ft_malcolm
make re     # clean rebuild
make clean  # remove object files
make fclean # remove objects and the binary
```

Requires a C compiler and a Linux host, since it uses `AF_PACKET` and `sockaddr_ll`.

## Usage

```sh
sudo ./ft_malcolm <source ip> <source mac> <target ip> <target mac>
```

| Argument     | Meaning                                                              |
| ------------ | ------------------------------------------------------------------- |
| `source ip`  | IPv4 address to impersonate, the one the target will ask about      |
| `source mac` | MAC address to advertise for that IP, typically the attacker's      |
| `target ip`  | IPv4 address of the victim whose ARP cache is poisoned              |
| `target mac` | MAC address of that victim                                          |

MAC addresses use the `xx:xx:xx:xx:xx:xx` form. Example:

```sh
sudo ./ft_malcolm 192.168.1.10 02:00:00:00:00:01 192.168.1.20 02:00:00:00:00:02
```

To observe the forged reply on the wire:

```sh
sudo tcpdump -nei <interface> arp
```

## Project layout

| Path             | Responsibility                                                       |
| ---------------- | ------------------------------------------------------------------- |
| `src/main.c`     | Entry point, privilege check, argument handling and receive loop    |
| `src/parser.c`   | IPv4 and MAC string validation and conversion                       |
| `src/spoofer.c`  | Request matching, reply forging and sending through `sockaddr_ll`   |
| `inc/network.h`  | Packed Ethernet and ARP frame types plus shared declarations        |
| `Makefile`       | Build with `-Wall -Wextra -Werror -pedantic`                        |

## Status

The mandatory flow is implemented: privilege check, argument validation, listening,
matching the target's request and sending one forged reply.

Planned next:

* Clean shutdown on `SIGINT` and `SIGTERM` while waiting for the request.
* norminette compliance pass.
* Updated test harness.
