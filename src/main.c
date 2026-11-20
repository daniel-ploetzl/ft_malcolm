#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stddef.h>
#include <netinet/in.h>
#include <net/if.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <sys/socket.h>
#include <string.h>
#include <errno.h>
#include "network.h"

void	raw_socket()
{
	int				sockfd;
	unsigned int	if_index = 0;
	ssize_t			data = 0;
	t_arp_frame		frame;

	if_index = if_nametoindex("enp1s0");
	if (if_index == 0)
	{
		fprintf(stderr, "if_index invalid: %s\n", strerror(errno));
		exit(1);
	}

	struct sockaddr_ll	addr = {
		.sll_family = AF_PACKET,
		.sll_protocol = htons(ETH_P_ARP),
		.sll_ifindex = if_index
	};

	sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
	if (sockfd == -1)
	{
		fprintf(stderr, "socket failed: %s\n", strerror(errno));
		exit(1);
	}
	if (bind(sockfd, (const struct sockaddr*)&addr, sizeof(addr)) < 0)
	{
		fprintf(stderr, "bind failed: %s\n", strerror(errno));
		exit(1);
	}

	while (1)
	{
		data = recvfrom(sockfd, &frame, sizeof(frame), 0, NULL, NULL);
		printf("data: %zd\n", data);

		if (data != 42)
		{
			fprintf(stderr, "recv failed or data is invalid: %zd\n", data);
			exit(1);
		}
	}
}

int main()
{
	raw_socket();
	return 0;
}

// int main(int ac, char **av)
// {
// 	if (ac != 5)
// 	{
// 		fprintf(stderr, "Arguments must be <source ip> <source mac address> <target ip> <target mac address>");
// 		return 1;
// 	}

// 	char *src_ip = av[1];
// 	char *src_mac = av[2];
// 	char *target_ip = av[3];
// 	char *target_mac = av[4];

// 	printf("offsets: arp=%zu, eth=%zu\n"
// 		, offsetof(t_arp_frame, arp)
// 		, offsetof(t_arp_frame, eth));
// 	printf("sizeof(t_arp_frame) = %zu\n"
// 		, sizeof(t_arp_frame));
// 	return 0;
//}
