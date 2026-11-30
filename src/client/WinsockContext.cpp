#include "WinsockContext.hpp"

WinsockConext::WinsockConext() {
}

int WinsockConext::start()
{
    iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    return iResult;
}

WinsockConext::~WinsockConext() {
    WSACleanup();
}
