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

static int	arp_reader(void)
{
	int				sockfd;
	unsigned int	if_index = 0;
	ssize_t			data = 0;
	t_arp_frame		frame;

	if_index = if_nametoindex("enp1s0");
	if (if_index == 0)
	{
		fprintf(stderr, "if_index invalid: %s\n", strerror(errno));
		return -1;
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
		return -1;
	}
	if (bind(sockfd, (const struct sockaddr*)&addr, sizeof(addr)) < 0)
	{
		fprintf(stderr, "bind failed: %s\n", strerror(errno));
		close(sockfd);
		return -1;
	}

	while (1)
	{
		data = recvfrom(sockfd, &frame, sizeof(frame), 0, NULL, NULL);

		if (data == -1)
		{
			fprintf(stderr, "recvfrom failed: %s\n", strerror(errno));
			close(sockfd);
			return -1;
		}
		if ((size_t)data < sizeof(frame))
			continue;

		uint8_t *ptr;
		ptr = (uint8_t*)&frame;
		for (size_t i = 0; i < sizeof(frame); i++)
			printf("hexdump: %02x\n", ptr[i]);
	}
}

int main(int ac, char **av)
{
 	if (ac != 5)
 	{
 		fprintf(stderr, "Arguments must be <source ip> <source mac address> \
							<target ip> <target mac address>");
 		return 1;
 	}

 	char		*src_ip = av[1];
 	char		*src_mac = av[2];
 	char		*target_ip = av[3];
 	char		*target_mac = av[4];
	t_result	local_result;

	local_result = parser(src_ip, src_mac, target_ip, target_mac);
	if (local_result.status == -1)
		return 1;

	if (arp_reader() == -1)
		return 1;

	printf("offsets: arp=%zu, eth=%zu\n"
 		, offsetof(t_arp_frame, arp)
 		, offsetof(t_arp_frame, eth));
 	printf("sizeof(t_arp_frame) = %zu\n"
 		, sizeof(t_arp_frame));
 	return 0;
}
