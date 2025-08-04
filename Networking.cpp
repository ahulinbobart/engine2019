#include "Networking.h"

bool Socket::InitWinSock()
{
#ifdef _WIN32
	WSADATA wsaData;
	return WSAStartup(MAKEWORD(2, 2), &wsaData);
#else
	return true;
#endif
}

void Socket::CloseWinSock()
{
	WSACleanup();
}

Socket::Socket()
{
	handle = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (handle <= 0)
		std::cout << "socket creation failed" << std::endl;
}

Socket::~Socket()
{
}

bool Socket::Open(unsigned short port)
{
	sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port = htons(port);
	if (bind(handle, (const sockaddr*)&address, sizeof(sockaddr_in)) < 0)
	{
		return false;
	}
	else
	{
#ifdef _WIN32
		DWORD nonBlock = 1;
		if (ioctlsocket(handle, FIONBIO, &nonBlock) != 0)
		{
			std::cout << "socket non-blocking could not be set" << std::endl;
			return false;
		}
#else
		int nonBlock = 1;
		if (fcntl(handle, F_SETFL, O_NONBLOCK, nonBlocking) == -1)
		{
			std::cout << "socket non-blocking could not be set" << std::endl;
			return false;
		}
#endif
		return true;
	}
}

void Socket::Close()
{
#ifdef _WIN32
	closesocket(handle);
#else
	close(handle);
#endif
}

bool Socket::Send(const Address & destination, void * data, int size)
{
	int sentbytes = sendto(handle, (const char*)data, size, 0, (sockaddr*)&destination.addr, sizeof(sockaddr_in));
	if (sentbytes != size)
	{
		std::cout << "failed to send packet" << std::endl;
		return false;
	}
	return true;
}

int Socket::Recieve(Address & sender, void * data, int size)
{
	int fromLength = sizeof(sender.addr);
	int bytes = recvfrom(handle, (char*)data, size, 0, (sockaddr*)&sender.addr, &fromLength);
	return bytes;
}

Address::Address()
{
	address = 0;
	socketPort = 0;
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(socketPort);
}

Address::Address(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned short port)
{
	address = (a << 24) | (b << 16) | (c << 8) | d;
	socketPort = port;
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(address);
	addr.sin_port = htons(port);
}

Address::Address(unsigned int ipaddress, unsigned short port)
{
	address = ipaddress;
	socketPort = port;
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(address);
	addr.sin_port = htons(port);
}

unsigned int Address::GetAddress() const
{
	return ntohl(addr.sin_addr.s_addr);
}

unsigned short Address::GetPort() const
{
	return ntohs(addr.sin_port);
}
