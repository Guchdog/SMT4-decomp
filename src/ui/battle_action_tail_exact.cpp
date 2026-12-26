#include <cstdint>

// DECOMP_FUNC(0x003ee314, 44)
extern "C" void func_003ee314() {
    auto* sentinel = reinterpret_cast<volatile std::uint32_t*>(0x0044D170u);
    auto* zero = reinterpret_cast<volatile std::uint32_t*>(0x0044D178u);
    sentinel[0] = 0xFFFFFFFFu;
    sentinel[1] = 0xFFFFFFFFu;
    zero[0] = 0u;
    zero[1] = 0u;
}

// DECOMP_FUNC(0x003ee340, 44)
extern "C" void func_003ee340() {
    auto* sentinel = reinterpret_cast<volatile std::uint32_t*>(0x0044CF50u);
    auto* zero = reinterpret_cast<volatile std::uint32_t*>(0x0044CF58u);
    sentinel[0] = 0xFFFFFFFFu;
    sentinel[1] = 0xFFFFFFFFu;
    zero[0] = 0u;
    zero[1] = 0u;
}

// DECOMP_FUNC(0x003ee36c, 44)
extern "C" void func_003ee36c() {
    auto* sentinel = reinterpret_cast<volatile std::uint32_t*>(0x00471B00u);
    auto* zero = reinterpret_cast<volatile std::uint32_t*>(0x00471B08u);
    sentinel[0] = 0xFFFFFFFFu;
    sentinel[1] = 0xFFFFFFFFu;
    zero[0] = 0u;
    zero[1] = 0u;
}
