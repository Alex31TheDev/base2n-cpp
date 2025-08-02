#include <base2n-cpp/string_util.h>

#include <cstdint>
#include <cstring>

#include <memory>
#include <string>
#include <iostream>
#include <utility>

namespace string_util {
    buffer_result string_to_buf(const std::string &str) {
        const size_t length = str.size();
        auto data = std::make_unique<uint8_t[]>(length);

        memcpy(data.get(), reinterpret_cast<const uint8_t *>
            (str.data()), length);
        return { std::move(data), length };
    }

    void print_result(
        std::ostream &os,
        const uint8_t *data, size_t length
    ) {
        os.write(reinterpret_cast<const char *>(data), length);
    }
}