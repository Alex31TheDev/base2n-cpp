#include <cstdint>
#include <iostream>
#include <string>

#include <base2n-cpp/base_2n_table.h>
#include <base2n-cpp/encode_base_2n.h>
#include <base2n-cpp/decode_base_2n.h>
#include <base2n-cpp/string_util.h>

#include "examples.h"

int main() {
    base_2n_table table(4, get_value2, get_codepoint2);

    const std::string test_str = "abcdefghijklmnopqrstuvwxyz";
    const auto test = string_util::string_to_buf(test_str);
    std::wstring enc = encode_base_2n(test.data.get(), test.length, table);

    uint8_t buf[256];
    auto dec_len = decode_base_2n(enc, table, buf, 256);
    string_util::print_result(std::cout, buf, dec_len);

    return 0;
}