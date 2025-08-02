#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <iostream>

namespace string_util {
    struct buffer_result {
        std::unique_ptr<uint8_t[]> data;
        size_t length;
    };

    buffer_result string_to_buf(const std::string &str);
    void print_result(std::ostream &os,
        const uint8_t *buf, size_t len);
}
