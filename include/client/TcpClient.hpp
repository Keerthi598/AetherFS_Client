#pragma once
#include <WinSock2.h>

class TcpClient {
public:
    TcpClient();
    ~TcpClient();

    int connectSock();
    void cleanup();

    int sendData();

private:
    SOCKET connected_socket_{INVALID_SOCKET};
    struct addrinfo *results = NULL,
                    *addr_ptr = NULL,
                    hints;
};