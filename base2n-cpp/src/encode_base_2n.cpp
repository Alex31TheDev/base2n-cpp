#include <base2n-cpp/encode_base_2n.h>

#include <cstdint>
#include <string>
#include <stdexcept>

#include <base2n-cpp/base_2n_table.h>
#include <base2n-cpp/char_util.h>

std::wstring encode_base_2n(
    const uint8_t *data,
    size_t buf_size,
    const base_2n_table &table,
    size_t *encoded_length
) {
    if (table.get_codepoint == nullptr) {
        throw std::runtime_error("No encode function provided");
    }

    std::wstring encoded;
    size_t encoded_len = 0;

    uint32_t buffer = 0, buffer_bits = 0;
    const uint32_t mask = table.base - 1;

    for (size_t i = 0; i < buf_size; i++) {
        buffer = (buffer << 8) | data[i];
        buffer_bits += 8;

        while (buffer_bits >= table.bits_per_char) {
            buffer_bits -= table.bits_per_char;

            const uint32_t value = (buffer >> buffer_bits) & mask,
                codepoint = table.get_codepoint(value);

            char_util::append_codepoint(encoded, codepoint);
            encoded_len++;
        }
    }

    if (buffer_bits > 0) {
        const uint32_t extra_bits = table.bits_per_char - buffer_bits;

        const uint32_t value = (buffer << extra_bits) & mask,
            codepoint = table.get_codepoint(value);

        char_util::append_codepoint(encoded, codepoint);
        encoded_len++;
    }

    if (table.needs_extra_char) {
        const uint32_t codepoint = table.get_codepoint(buffer_bits);

        char_util::append_codepoint(encoded, codepoint);
        encoded_len++;
    }

    if (encoded_length) *encoded_length = encoded_len;
    return encoded;
}