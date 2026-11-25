#include "network.h"

int match_frames(t_arp_frame *frame, uint32_t *spa, uint32_t *tpa,
				uint8_t *sha, uint8_t *tha)
{
	if (!frame || !spa || !tpa || !sha || !tha)
		return -1;

	return 0;
}

static int parser(char *str)
{
	uint8_t mac[6];

	if (parse_mac(str, mac) != 0)
		return 1;
	return 0;
}

static void	raw_socket(void)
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

	struct sockaddr_ll addr = {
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

		uint8_t *ptr;
		ptr = (uint8_t*)&frame;
		for (size_t i = 0; i < sizeof(frame); i++)
			printf("hexdump: %02x\n", ptr[i]);
	}
}

/*

The actual match function, now using the exact field names confirmed by the subject's text (SPA, TPA, SHA, opcode), comparing an incoming t_arp_frame against these four parsed values, the three gating conditions we worked out: opcode is request, TPA equals your parsed source IP, SPA equals your parsed target IP, plus the fourth condition we identified from the worked example, SHA equals your parsed target MAC.

Write that match function yourself, your own signature, taking a t_arp_frame * and the four parsed values (or a struct bundling them, your choice) and returning something indicating match or no match. Remember every multi-byte field read out of the frame needs the same ntoh* treatment you've applied consistently everywhere else before comparing it against your host-order parsed values

*/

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
