#pragma once
#include "SharedTypes.hpp"
#include <array>

namespace Protocol {

    namespace Upload {
        constexpr uint16_t INITIATE_UPLOAD_MAGIC_NUMBER = 19010;
        constexpr uint16_t INITIATE_UPLOAD_REQUEST = 1;
        constexpr size_t INITIATE_UPLOAD_PACKET_SIZE = 48;

        using SerializedSend = std::array<uint8_t, INITIATE_UPLOAD_PACKET_SIZE>;

        void serialize(SerializedSend &serialize_buffer, const InitiateUploadMetaData &data);
    };


};