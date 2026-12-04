#include "ClientSession.hpp"
#include "Protocol.hpp"

ClientSession::ClientSession() {

}

void ClientSession::connect() {
    client_socket.connectSock();
}

void ClientSession::uploadFile(std::string) {
    // 1. Connect to the server
    connect();

    // 2. Send the server an upload request along with metadata
    // send data
    // Prep Data

    InitiateUploadMetaData metaData{};
    metaData.file_size = 193678;
    metaData.file_name_size = 10;
    char file_name[32] = "Hi Aether!";
    std::strcpy(metaData.file_name, file_name);
    Protocol::Upload::SerializedSend data_to_send{};
    Protocol::Upload::serialize(data_to_send, metaData);

    // Send Data
    client_socket.sendData(data_to_send.data(), data_to_send.size());

    // std::array<uint8_t, ReqMetaData::PACKET_SIZE> send_buff{};
    // ReqMetaData::serialize(send_buff, metaData);

    // 3. Receive ack from the server which also contains the chunk information
    // receive data

    // 4. Break the file into chunks and send them according to the number
    // send stuff

    // 5. Ask the server if all files have been received
    // 

    // 6. a - If all files have not been received, resend the missed chunk and go back to 4.

    // 7. If the server responds that all file chunks have been received, close the connection
}
