#include "Protocol.hpp"
#include <bit>

template <typename T>
T byteswap(T value)
{
    static_assert(std::is_integral_v<T>);
    auto bytes = std::bit_cast<std::array<std::byte, sizeof(T)>>(value);
    std::reverse(bytes.begin(), bytes.end());
    return std::bit_cast<T>(bytes);
}

template <typename T>
void write_big_endian(uint8_t*& dst, T value)
{
    static_assert(std::is_integral_v<T>);

    if constexpr (std::endian::native == std::endian::little)
        value = byteswap(value);

    std::memcpy(dst, &value, sizeof(T));
    dst += sizeof(T);
}


void Protocol::Upload::serialize(SerializedSend &serialize_buffer, const InitiateUploadMetaData &data) {
    // uint16_t magic_number;
    // uint16_t send;
    // uint32_t file_name_size;
    // uint64_t file_size;
    // char file_name[32] {0};
    auto dst = serialize_buffer.data();

    write_big_endian(dst, INITIATE_UPLOAD_MAGIC_NUMBER);
    write_big_endian(dst, INITIATE_UPLOAD_REQUEST);
    write_big_endian(dst, data.file_name_size);
    write_big_endian(dst, data.file_size);

    std::memcpy(dst, data.file_name, sizeof(data.file_name));

    // if constexpr (std::endian::native == std::endian::big) {
        // std::memcpy(dst, &INITIATE_UPLOAD_MAGIC_NUMBER, sizeof(INITIATE_UPLOAD_MAGIC_NUMBER));
        // ++dst;
        // ++dst;

        // std::memcpy(dst, &INITIATE_UPLOAD_REQUEST, sizeof(INITIATE_UPLOAD_REQUEST));
        // ++dst;
        // ++dst;

        // std::memcpy(dst, &data.file_name_size, sizeof(data.file_name_size));
        // dst += (4 * sizeof(uint8_t));

        // std::memcpy(dst, &data.file_size, sizeof(data.file_size));
        // dst += (8 * sizeof(uint8_t));

        // std::memcpy(dst, data.file_name, sizeof(data.file_name));
        // write_big_endian(dst, INITIATE_UPLOAD_MAGIC_NUMBER);
        // write_big_endian(dst, INITIATE_UPLOAD_REQUEST);
        // write_big_endian(dst, data.file_name_size);
        // write_big_endian(dst, data.file_size);

        // std::memcpy(dst, data.file_name, sizeof(data.file_name));
        // dst += sizeof(data.file_name);
    // }
    // else {
        // dst[0] = static_cast<uint8_t>(value >> 8);
        // dst[1] = static_cast<uint8_t>(value);
    // }
}
