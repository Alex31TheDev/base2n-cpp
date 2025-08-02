#include <base2n-cpp/char_util.h>

#include <cstdint>
#include <string>
#include <stdexcept>

namespace char_util {
    uint32_t get_codepoint(const std::wstring &str, const size_t &idx) {
        if (idx >= str.size()) {
            throw std::out_of_range("Codepoint index out of range");
        }

        const wchar_t curr = str[idx];

        if (!is_high_surrogate(curr) || idx + 1 >= str.size()) {
            return static_cast<uint32_t>(curr);
        }

        const wchar_t next = str[idx + 1];
        if (!is_low_surrogate(next)) return static_cast<uint32_t>(curr);

        const uint16_t high = static_cast<uint16_t>(curr - 0xD800),
            low = static_cast<uint16_t>(next - 0xDC00);

        return 0x10000 + (high << 10) + low;
    }

    uint32_t get_codepoint(const std::wstring &str, size_t &idx) {
        if (idx >= str.size()) {
            throw std::out_of_range("Codepoint index out of range");
        }

        const wchar_t curr = str[idx];

        if (is_high_surrogate(curr) && idx + 1 < str.size()) {
            const wchar_t next = str[idx + 1];

            if (is_low_surrogate(next)) {
                const uint16_t high = static_cast<uint16_t>(curr - 0xD800),
                    low = static_cast<uint16_t>(next - 0xDC00);

                const uint32_t codepoint = 0x10000 + (high << 10) + low;

                idx += 2;
                return codepoint;
            }
        }

        idx++;
        return static_cast<uint32_t>(curr);
    }

    size_t get_last_char(const std::wstring &str) {
        if (str.empty()) {
            throw std::out_of_range("Empty string has no last character");
        }

        size_t last_idx = str.size() - 1;
        const wchar_t last_chr = str[last_idx];

        if (is_low_surrogate(last_chr)) last_idx--;
        return last_idx;
    }

    void append_codepoint(std::wstring &str, uint32_t codepoint) {
        if (codepoint <= 0xFFFF) {
            str.push_back(static_cast<wchar_t>(codepoint));
        } else if (codepoint <= 0x10FFFF) {
            codepoint -= 0x10000;

            const wchar_t high = static_cast<wchar_t>((codepoint >> 10) + 0xD800),
                low = static_cast<wchar_t>((codepoint & 0x3FF) + 0xDC00);

            str.push_back(high);
            str.push_back(low);
        } else {
            throw std::runtime_error("Codepoint is out of valid Unicode range");
        }
    }
}