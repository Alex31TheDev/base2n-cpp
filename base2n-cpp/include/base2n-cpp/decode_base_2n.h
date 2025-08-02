#pragma once

#include <cstdint>
#include <string>

#include "base_2n_table.h"

size_t decode_base_2n(
    const std::wstring &encoded,
    const base_2n_table &table,
    uint8_t *decoded,
    size_t decoded_size
);
