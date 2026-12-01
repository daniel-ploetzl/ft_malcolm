#include <arpa/inet.h>
#include <errno.h>
#include <linux/if_ether.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "network.h"

typedef struct s_result {
	uint8_t		sha[6];
	uint8_t		tha[6];
	uint32_t	spa;
	uint32_t	tpa;
	int			status;
} t_result;

static t_result parser(char *av1, char *av2, char *av3, char *av4)
{
	t_result result = { .status = -1 };

	if (parse_ip(av1, &result.spa) != 0)
	{
		fprintf(stderr, "source ip (av[1]) invalid: %s\n", av1);
		return result;
	}
	if (parse_mac(av2, result.sha) != 0)
	{
		fprintf(stderr, "source mac (av[2]) invalid: %s\n", av2);
		return result;
	}
	if (parse_ip(av3, &result.tpa) != 0)
	{
		fprintf(stderr, "target ip (av[3]) invalid: %s\n", av3);
		return result;
	}
	if (parse_mac(av4, result.tha) != 0)
	{
		fprintf(stderr, "target mac (av[4]) invalid: %s\n", av4);
		return result;
	}
	result.status = 0;
	return result;
}

static int decoder(t_arp_frame *frame)
{
	unsigned int	operation = ntohs(frame->arp.oper);
	const char		*operation_name;
	const char		*spa = NULL;
	const char		*tpa = NULL;
	char			spa_buf[INET_ADDRSTRLEN];
	char			tpa_buf[INET_ADDRSTRLEN];

	if (ntohs(frame->arp.ptype) != 0x0800 || ntohs(frame->arp.htype) != 1
		|| frame->arp.hlen != 6 || frame->arp.plen != 4)
	{
		fprintf(stderr, "Unsupported ARP layout: htype=%u ptype=0x%04x hlen=%u plen=%u\n",
				(unsigned)ntohs(frame->arp.htype), (unsigned)ntohs(frame->arp.ptype),
				(unsigned)frame->arp.hlen, (unsigned)frame->arp.plen);
		return -1;
	}

	switch (operation)
	{
		case 1:
			operation_name = "request";
			break;
		case 2:
			operation_name = "reply";
			break;
		default:
			fprintf(stderr, "Unknown operation: %u\n", operation);
			return 0;
	}

	spa = inet_ntop(AF_INET, &frame->arp.spa, spa_buf, sizeof(spa_buf));
	if (!spa)
	{
		fprintf(stderr, "inet_ntop failed for sender IPv4: %s\n", strerror(errno));
		return -1;
	}
	tpa = inet_ntop(AF_INET, &frame->arp.tpa, tpa_buf, sizeof(tpa_buf));
	if (!tpa)
	{
		fprintf(stderr, "inet_ntop failed for target IPv4: %s\n", strerror(errno));
		return -1;
	}
	printf("ARP %s from %s to %s (oper == %u)\n", operation_name, spa, tpa, operation);
	return operation;
}

static int	arp_reader(void)
{
	int				sockfd = 0;
	ssize_t			data = 0;
	t_arp_frame		frame;

	sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
	if (sockfd == -1)
	{
		fprintf(stderr, "socket failed: %s\n", strerror(errno));
		return -1;
	}

	while (1)
	{
		data = recvfrom(sockfd, &frame, sizeof(frame), 0, NULL, NULL);
		if (data == -1)
		{
			fprintf(stderr, "recvfrom failed: %s\n", strerror(errno));
			if (close(sockfd) == -1)
				fprintf(stderr, "close failed: %s\n", strerror(errno));
			return -1;
		}
		if ((size_t)data != sizeof(frame))
		{
			fprintf(stderr, "Incomplete frame: received %zd bytes, expected %zu\n", \
						data, sizeof(frame));
			continue;
		}
		else
		{
			if (decoder(&frame) == 0)
			{
				// hexdump just for testing & debug
				uint8_t *ptr;
				ptr = (uint8_t*)&frame;
				for (size_t i = 0; i < sizeof(frame); i++)
					printf("hexdump: %02x\n", ptr[i]);
			}
			else
				continue;
		}
	}
}

int main(int ac, char **av)
{
 	if (ac != 5)
 	{
 		fprintf(stderr, "Usage: %s <source ip> <source mac> <target ip> <target mac>\n", av[0]);
 		return EXIT_FAILURE;
 	}
 	char		*src_ip = av[1];
 	char		*src_mac = av[2];
 	char		*target_ip = av[3];
 	char		*target_mac = av[4];
	t_result	local_result;

	local_result = parser(src_ip, src_mac, target_ip, target_mac);
	if (local_result.status == -1)
		return EXIT_FAILURE;

	if (arp_reader() == -1)
		return EXIT_FAILURE;

	return EXIT_SUCCESS;
}
