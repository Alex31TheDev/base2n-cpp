#pragma once

#include <cstdint>

class base_2n_table {
public:
    typedef uint32_t(*codepoint_func)(uint32_t);

    uint32_t base;
    uint32_t bits_per_char;
    bool needs_extra_char;

    codepoint_func get_value;
    codepoint_func get_codepoint;

    base_2n_table(uint32_t bits_per_char, codepoint_func dec_func, codepoint_func enc_func);
    base_2n_table(uint32_t bits_per_char, codepoint_func dec_func);
};
