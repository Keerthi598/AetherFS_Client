#include "TcpClient.hpp"
#include <WS2tcpip.h>
#include <iostream>

TcpClient::TcpClient() {
}

int TcpClient::connectSock() {
    // 1. Resolve server name
    ZeroMemory( &hints, sizeof(hints) );
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    
    int iResult = getaddrinfo(
        // "localhost",
        // "9800",
        "192.168.1.172",
        "45000",
        &hints,
        &results
    );
    if (iResult != 0) {
        std::cout << "[TCP Client] getaddrinfo failed with error: " << iResult << "\n";
        cleanup();
        return -1;
    }

    // 2. Check if we got at least one address
    if (results == NULL) {
        std::cout << "[TCP Client] Server name could not be resolved!\n";
        cleanup();
        return -1;
    }

    // 3. Walk through list of addresses
    // 4. Take the first successful one
    addr_ptr = results;
    for (addr_ptr; addr_ptr != NULL; addr_ptr = addr_ptr->ai_next) {
        connected_socket_ = socket(
            addr_ptr->ai_family,
            addr_ptr->ai_socktype,
            addr_ptr->ai_protocol
        );
        if (connected_socket_ == INVALID_SOCKET) {
            std::cout << "[TCP Client] Socket Failed\n";
            cleanup();
            return -1;
        }

    //      getnameinfo
        // iResult = getnameinfo(
        //     addr_ptr->ai_addr,
        //     (socklen_t)addr_ptr->ai_addrlen,
        //     host
        // )

    //      connect
        iResult = connect(
            connected_socket_,
            addr_ptr->ai_addr,
            (int)addr_ptr->ai_addrlen
        );
        if (iResult == SOCKET_ERROR) {
            closesocket(connected_socket_);
            connected_socket_ = INVALID_SOCKET;
            continue;
        }
        freeaddrinfo(results);
        break;
    }
    

    // 5. Make sure it's valid
    // if (conn_socket_ == INVALID_SOCKET)
    if (connected_socket_ == INVALID_SOCKET) {
        std::cout << "[TCP Client] Unable to connect to the server\n";
        cleanup();
        return -1;
    }



    return 0;
}

void TcpClient::cleanup() {
    int retval = 0;
    if (connected_socket_ != INVALID_SOCKET) {
        retval = shutdown(connected_socket_, SD_SEND);
        if (retval == SOCKET_ERROR) {
            // Shutdown fail
            // WSAGetLastError()
            std::cout << "[TCP Client Cleanup] Shutdown Fail" << WSAGetLastError() << "\n";
        }

        retval = closesocket(connected_socket_);
        if (retval == SOCKET_ERROR) {
            // Close fail
            // WSAGetLastError()
            std::cout << "[TCP Client Cleanup] Close Socket Fail" << WSAGetLastError() << "\n";
        }

        connected_socket_ = INVALID_SOCKET;
    }

    if (results != NULL) {
        freeaddrinfo(results);
        results = NULL;
    }
}

int TcpClient::sendData(uint8_t* data, int length)
{
    const char* dataBuffer = reinterpret_cast<const char*>(data);
    int iResult = 1;
    int totalSent = 0;

    while (totalSent < length) {
        iResult = send(
            connected_socket_,
            dataBuffer + totalSent,
            length - totalSent,
            0
        );

        if (iResult == SOCKET_ERROR || iResult == 0) {
            return iResult;
        }

        totalSent += iResult;
    }
    // const char *sendbuf = "this is a test";
    // int iResult = send(
    //     connected_socket_,
    //     sendbuf,
    //     (int)strlen(sendbuf),
    //     0
    // );


    std::cout << "[Tcp Client] Sent " << totalSent << " bytes\n";

    if (iResult == SOCKET_ERROR) {
        std::cout << "[TCP Client] Send Failed with error: " << WSAGetLastError() << "\n";
        cleanup();
        return -1;
    }

    return 0;
}

TcpClient::~TcpClient() {
    cleanup();
}