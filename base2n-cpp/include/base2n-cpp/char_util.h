#pragma once

#include <cstdint>
#include <string>

namespace char_util {
    static_assert(sizeof(wchar_t) == 2, "Invalid wchar_t size");

    inline bool is_low_surrogate(wchar_t chr) {
        return chr >= 0xDC00 && chr <= 0xDFFF;
    }

    inline bool is_high_surrogate(wchar_t chr) {
        return chr >= 0xD800 && chr <= 0xDBFF;
    }

    uint32_t get_codepoint(const std::wstring &str, const size_t &idx);
    uint32_t get_codepoint(const std::wstring &str, size_t &idx);

    size_t get_last_char(const std::wstring &str);

    void append_codepoint(std::wstring &str, uint32_t codepoint);
}
