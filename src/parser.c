#include <arpa/inet.h>
#include <stddef.h>
#include <stdint.h>
#include "network.h"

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

int parse_mac(const char *str, uint8_t *mac)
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

int parse_ip(const char *str, uint32_t *ip)
{
	if (!str || ip == NULL)
		return -1;

	int result;

	result = inet_pton(AF_INET, str, ip);
	if (result != 1)
		return -1;
	return 0;
}
