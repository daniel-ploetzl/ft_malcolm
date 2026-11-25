#ifndef NETWORK_H
#define NETWORK_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stddef.h>
#include <netinet/in.h>
#include <net/if.h>
#include <arpa/inet.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <sys/socket.h>
#include <string.h>
#include <errno.h>

// no alignment optimisation: 0 gaps between
// struct members so sizeof(struct) == sum of its width fields
// -> memory layout exactly mirrors wire layout
typedef struct __attribute__((packed)) s_ethernet_headers {
uint8_t		mac_dst[6];
uint8_t		mac_src[6];
uint16_t	ethertype;
} t_eth;

typedef struct __attribute__((packed)) s_arp_body {
uint16_t	htype;
uint16_t	ptype;
uint8_t		hlen;
uint8_t		plen;
uint16_t	oper;
uint8_t		sha[6];
uint32_t	spa;
uint8_t		tha[6];
uint32_t	tpa;
} t_arp;

// 0 gaps between both structs so they read as a contiguous 42-byte block
typedef struct __attribute__((packed)) {
	t_eth	eth;
	t_arp	arp;
} t_arp_frame;

/* ---- parser.c ---- */
int parse_ip(const char *av1, const char *av3, uint32_t *src_ip, uint32_t *target_ip);
int parse_mac(const char *str, uint8_t *mac);


#endif
