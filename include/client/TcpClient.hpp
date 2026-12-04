#pragma once
#include <WinSock2.h>
#include <cstdint>

class TcpClient {
public:
    TcpClient();
    ~TcpClient();

    int connectSock();
    void cleanup();

    int sendData(uint8_t* data, int length);

private:
    SOCKET connected_socket_{INVALID_SOCKET};
    struct addrinfo *results = NULL,
                    *addr_ptr = NULL,
                    hints;
};