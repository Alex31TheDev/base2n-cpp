#include <cstdint>

#include <emscripten.h>

static_assert(sizeof(wchar_t) == 2, "Invalid wchar_t size");

static size_t decode_base_2n(
    const wchar_t *data,
    size_t length,
    uint8_t *decoded,
    size_t buf_size
) {
    const size_t last_ind = length - 1, loop_ind = last_ind - 1;
    size_t dec_len = 0, i = 0;

    uint32_t buffer = 0, bufferBits = 0;

    for (; i <= loop_ind; i++) {
        uint32_t codepoint = data[i];

        if (data[i] >= 0xd800 && data[i] <= 0xdbff) {
            codepoint = 0x10000 +
                ((codepoint & 0x3ff) << 10) +
                (data[i + 1] & 0x3ff);

            i++;
        }

        const uint32_t value = codepoint <= 0xd7ff ?
            codepoint - 0x21 : codepoint - 0x821;

        buffer = (buffer << 20) | value;
        bufferBits += 20;

        while (bufferBits >= 8 && dec_len < buf_size) {
            bufferBits -= 8;
            decoded[dec_len++] = (buffer >> bufferBits) & 0xff;
        }
    }

    {
        const uint32_t value = data[last_ind] - 0x21,
            extraBits = value > 0 ? 20 - value : 0;
        dec_len -= extraBits / 8;
    }

    return dec_len;
}

extern "C" {
    EMSCRIPTEN_KEEPALIVE size_t decode(
        const wchar_t *in_ptr,
        size_t length,
        uint8_t *out_ptr,
        size_t buf_size
    ) {
        return decode_base_2n(in_ptr, length, out_ptr, buf_size);
    }
}