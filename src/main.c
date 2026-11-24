#include "network.h"

static int parse_ip(const char *av1, const char *av3, uint32_t *src_ip, uint32_t *target_ip)
{
	if (!av1 || !av3)
		return -1;

	if (inet_pton(AF_INET, av1, src_ip) != 1)
	{
		fprintf(stderr, "inet_pton for spa failed: %d\n", errno);
		return -1;
	}

	if (inet_pton(AF_INET, av3, target_ip) != 1)
	{
		fprintf(stderr, "inet_pton for tpa failed: %d\n", errno);
		return -1;
	}
	return 0;
}

static int hex_value(char c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	return -1;
}

static int valid_mac(const char *str)
{
	size_t i = 0;

	if (!str)
		return 0;

	while (i < 17 && str[i])
	{
		if (i % 3 == 2)
		{
			if (str[i] != ':')
				return 0;
		}
		else if (hex_value(str[i]) < 0)
			return 0;
		i++;
	}
	return (i == 17 && str[i] == '\0');
}

static int parse_mac(const char *str, uint8_t *mac)
{
	size_t	i;
	int		high;
	int		low;

	if (!valid_mac(str) || mac == NULL)
		return -1;

	i = 0;
	while (i < 6)
	{
		high = hex_value(str[i * 3]);
		low = hex_value(str[i * 3 + 1]);
		mac[i] = (uint8_t)((high << 4) | low);
		i++;
	}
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
