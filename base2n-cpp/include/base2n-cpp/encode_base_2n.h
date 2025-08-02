#pragma once

#include <cstdint>
#include <string>

#include "base_2n_table.h"

std::wstring encode_base_2n(
    const uint8_t *data,
    size_t data_size,
    const base_2n_table &table,
    size_t *encoded_length = nullptr
);
