#include <base2n-cpp/base_2n_table.h>

#include <cstdint>
#include <array>
#include <algorithm>

template <typename T, std::size_t N>
constexpr std::array<T, N> make_array(const T(&arr)[N]) {
    std::array<T, N> result{};
    std::copy_n(arr, N, result.begin());
    return result;
}

const auto extra_char_not_needed = make_array({ 1, 2, 4, 8 });

base_2n_table::base_2n_table(uint32_t bits_per_char, codepoint_func dec_func, codepoint_func enc_func)
    : bits_per_char(bits_per_char), get_value(dec_func), get_codepoint(enc_func) {
    base = 1 << bits_per_char;

    needs_extra_char = std::find(extra_char_not_needed.begin(),
        extra_char_not_needed.end(), bits_per_char)
        == extra_char_not_needed.end();
}

base_2n_table::base_2n_table(uint32_t bits_per_char, codepoint_func dec_func)
    : base_2n_table(bits_per_char, dec_func, nullptr) {}