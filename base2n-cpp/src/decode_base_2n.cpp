#include <base2n-cpp/decode_base_2n.h>

#include <cstdint>
#include <string>
#include <stdexcept>

#include <base2n-cpp/base_2n_table.h>
#include <base2n-cpp/char_util.h>

size_t decode_base_2n(
    const std::wstring &encoded,
    const base_2n_table &table,
    uint8_t *decoded,
    size_t decoded_size
) {
    if (table.get_value == nullptr) {
        throw std::runtime_error("No decode function provided");
    }

    size_t decoded_length = 0;
    uint32_t buffer = 0, buffer_bits = 0, zeros = 0;

    const size_t last_idx = char_util::get_last_char(encoded),
        loop_idx = table.needs_extra_char ? last_idx - 1 : last_idx;

    for (size_t i = 0; i <= loop_idx; ) {
        const uint32_t codepoint = char_util::get_codepoint(encoded, i),
            value = table.get_value(codepoint);

        if (value == -1) {
            throw std::runtime_error("Invalid character at: " +
                std::to_string(i));
        }

        buffer = (buffer << table.bits_per_char) | value;
        buffer_bits += table.bits_per_char;

        while (buffer_bits >= 8 && decoded_length < decoded_size) {
            buffer_bits -= 8;

            const uint8_t decoded_byte = (buffer >> buffer_bits) & 0xff;
            decoded[decoded_length++] = decoded_byte;
        }
    }

    if (table.needs_extra_char) {
        const uint32_t leftover_bits = table.get_value(
            char_util::get_codepoint(encoded, last_idx)
        );

        const uint32_t extra_bits = leftover_bits > 0 ? table.bits_per_char - leftover_bits : 0;
        zeros = extra_bits / 8;
    }

    decoded_length -= zeros;
    return decoded_length;
}