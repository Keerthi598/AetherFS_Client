#pragma once
#include <cstdint>

struct InitiateUploadMetaData {
    uint32_t file_name_size;
    uint64_t file_size;
    char file_name[32] {0};
};

