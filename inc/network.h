#ifndef NETWORK_H
#define NETWORK_H

#include <stdint.h>

/*	no alignment optimisation: 0 gaps between
*	struct members so sizeof(struct) == sum of its width fields
*	-> memory layout exactly mirrors wire layout
*/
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

/*	Parsed command-line configuration plus the parse status.
*	spa/sha describe the source (impersonated) IPv4/MAC, tpa/tha the target.
*/
typedef struct s_result {
	uint8_t		sha[6];
	uint8_t		tha[6];
	uint32_t	spa;
	uint32_t	tpa;
	int			status;
} t_result;

/* ---- parser.c ---- */
int parse_ip(const char *str, uint32_t *ip);
int parse_mac(const char *str, uint8_t *mac);

/* ---- spoofer.c ---- */
int  arp_request_matches(const t_arp_frame *frame, const t_result *cfg);
void build_arp_reply(t_arp_frame *reply, const t_result *cfg);
int  send_arp_reply(int sockfd, int ifindex, const t_arp_frame *reply,
		const t_result *cfg);

#endif
