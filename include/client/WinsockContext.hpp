#pragma once
#include <winsock2.h>

class WinsockConext {
public:
    WinsockConext();
    int start();
    ~WinsockConext();

private:
    WSADATA wsaData;
    int iResult;
};