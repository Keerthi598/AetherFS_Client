#include "WinsockContext.hpp"
#include "TcpClient.hpp"
#include "ClientSession.hpp"
#include <iostream>
#include <bit>


int main() {
    WinsockConext context;
    int context_start_result = context.start();

    if (context_start_result != 0) {
        printf("WSAStartup failed with error: %d\n", context_start_result);
        return 0;
    }

    // TcpClient client{};
    // int retval = client.connectSock();
    // if (retval == -1) {
    //     std::cout << "Fail\n" ;
    //     return 0;
    // }
    // std::cout << "Attempting to send data...\n";
    // client.sendData();
    ClientSession sesh{};
    sesh.uploadFile("");

    if (std::endian::native == std::endian::big)
        std::cout << "Big Endian\n";
    else if (std::endian::native == std::endian::little)
        std::cout << "Little Endian\n";
    

    return 0;
}