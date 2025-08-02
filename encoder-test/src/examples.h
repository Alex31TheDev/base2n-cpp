#pragma once

#include <cstdint>

// 4 bpc
static uint32_t get_value1(uint32_t codepoint) {
    if (codepoint >= '0' && codepoint <= '9') {
        return codepoint - '0';
    }

    if (codepoint >= 'a' && codepoint <= 'f') {
        return codepoint - 'a' + '9' - '0' + 1;
    }

    return -1;
}

// 20 bpc
static uint32_t get_value2(uint32_t codepoint) {
    return codepoint - 0x10000;
}

static uint32_t get_value3(uint32_t codepoint) {
    if (codepoint >= 0x21 && codepoint <= 0xd7ff) return codepoint - 0x21;
    if (codepoint >= 0xe000 && codepoint <= 0x100820) return codepoint - 0xe000 + 0xd7ff - 0x21 + 1;
    return -1;
}

static uint32_t get_value4(uint32_t codepoint) {
    if (codepoint >= 0x3400 && codepoint <= 0x4cff) return codepoint - 0x3400;
    if (codepoint >= 0x4e00 && codepoint <= 0x9eff) return codepoint - 0x4e00 + 0x4cff - 0x3400 + 1;
    if (codepoint >= 0xa100 && codepoint <= 0xa3ff) return codepoint - 0xa100 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1;
    if (codepoint >= 0xa500 && codepoint <= 0xa5ff) return codepoint - 0xa500 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1 + 0xa3ff - 0xa100 + 1;
    if (codepoint >= 0x10600 && codepoint <= 0x106ff) return codepoint - 0x10600 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1 + 0xa3ff - 0xa100 + 1 + 0xa5ff - 0xa500 + 1;
    if (codepoint >= 0x12000 && codepoint <= 0x122ff) return codepoint - 0x12000 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1 + 0xa3ff - 0xa100 + 1 + 0xa5ff - 0xa500 + 1 + 0x106ff - 0x10600 + 1;
    if (codepoint >= 0x13000 && codepoint <= 0x133ff) return codepoint - 0x13000 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1 + 0xa3ff - 0xa100 + 1 + 0xa5ff - 0xa500 + 1 + 0x106ff - 0x10600 + 1 + 0x122ff - 0x12000 + 1;
    if (codepoint >= 0x14400 && codepoint <= 0x145ff) return codepoint - 0x14400 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1 + 0xa3ff - 0xa100 + 1 + 0xa5ff - 0xa500 + 1 + 0x106ff - 0x10600 + 1 + 0x122ff - 0x12000 + 1 + 0x133ff - 0x13000 + 1;
    if (codepoint >= 0x16800 && codepoint <= 0x169ff) return codepoint - 0x16800 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1 + 0xa3ff - 0xa100 + 1 + 0xa5ff - 0xa500 + 1 + 0x106ff - 0x10600 + 1 + 0x122ff - 0x12000 + 1 + 0x133ff - 0x13000 + 1 + 0x145ff - 0x14400 + 1;
    if (codepoint >= 0x20000 && codepoint <= 0x285ff) return codepoint - 0x20000 + 0x4cff - 0x3400 + 1 + 0x9eff - 0x4e00 + 1 + 0xa3ff - 0xa100 + 1 + 0xa5ff - 0xa500 + 1 + 0x106ff - 0x10600 + 1 + 0x122ff - 0x12000 + 1 + 0x133ff - 0x13000 + 1 + 0x145ff - 0x14400 + 1 + 0x169ff - 0x16800 + 1;
    return -1;
}

// 20 bpc
static uint32_t get_codepoint2(uint32_t val) {
    return val + 0x10000;
}