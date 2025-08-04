#pragma once
#include <iostream>
#ifdef _WIN32
#include <WinSock2.h>
#else
#include <sys/socket.h>
#include <netint/in.h>
#include <fcntl.h>
#endif



class Address
{
public:
	Address();
	Address(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned short port);
	Address(unsigned int address, unsigned short port);
	unsigned int GetAddress() const;
	unsigned short GetPort() const;
	sockaddr_in addr;
private:
	unsigned int address;
	unsigned short socketPort;
};


class Socket
{
public:
	Socket();
	~Socket();
	bool Open(unsigned short port);
	void Close();
	//bool IsOpen() const;
	bool Send(const Address &destination, void * data, int size);
	int Recieve(Address &sender, void * data, int size);
	static bool InitWinSock();
	static void CloseWinSock();
private:
	int handle;
};