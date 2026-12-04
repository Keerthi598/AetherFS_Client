#pragma once
#include "TcpClient.hpp"
// #include "ReqMetadata.hpp"
#include <string>

class ClientSession {
public:
    ClientSession();
    void uploadFile(std::string);

private:
    TcpClient client_socket;

    void connect();
};