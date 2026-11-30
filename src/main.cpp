#include "WinsockContext.hpp"
#include "TcpClient.hpp"
#include "ClientSession.hpp"
#include <iostream>


int main() {
    WinsockConext context;
    int context_start_result = context.start();

    if (context_start_result != 0) {
        printf("WSAStartup failed with error: %d\n", context_start_result);
        return 0;
    }

    TcpClient client{};
    int retval = client.connectSock();
    if (retval == -1) {
        std::cout << "Fail\n" ;
        return 0;
    }

    std::cout << "Attempting to send data...\n";
    client.sendData();

    return 0;
}