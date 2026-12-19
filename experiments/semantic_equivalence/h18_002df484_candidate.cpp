#include <cstddef>
#include <cstdint>

namespace {

using u8 = std::uint8_t;
using u32 = std::uint32_t;
using f32 = float;

constexpr u32 kMgrAddr = 0x004474F0u;

constexpr u32 kAddrQueryTransform = 0x002AE18Cu;
constexpr u32 kAddrResetObj = 0x0029C56Cu;
constexpr u32 kAddrDestroyObj = 0x002637B4u;
constexpr u32 kAddrPostCleanup = 0x00276CACu;

using FnQueryTransform = void (*)(void* out_buf, u32 handle);
using FnResetObj = void (*)(u32 handle, u32 mode);
using FnDestroyObj = void (*)(u32 handle);
using FnPostCleanup = void (*)(void* work);

struct TransformBlock {
    f32 v0[3]; // +0x00..+0x0B
    f32 v1[3]; // +0x0C..+0x17
};
static_assert(sizeof(TransformBlock) == 0x18u, "TransformBlock size");

struct UiWork {
    u8 pad_000[0x034];       // +0x000..+0x033
    TransformBlock block_a;  // +0x034..+0x04B
    TransformBlock block_b;  // +0x04C..+0x063
    u8 pad_064[0x24C];       // +0x064..+0x2AF
    u8 flag_2b0;             // +0x2B0
    u8 pad_2b1[0x003];       // +0x2B1..+0x2B3
    u32 handle_2b4;          // +0x2B4
};
static_assert(offsetof(UiWork, block_a) == 0x034u, "block_a offset");
static_assert(offsetof(UiWork, block_b) == 0x04Cu, "block_b offset");
static_assert(offsetof(UiWork, flag_2b0) == 0x2B0u, "flag_2b0 offset");
static_assert(offsetof(UiWork, handle_2b4) == 0x2B4u, "handle_2b4 offset");

struct UiMgr {
    u32 pad_00;   // +0x00
    UiWork* work; // +0x04
};
static_assert(offsetof(UiMgr, work) == 0x04u, "work offset");

} // namespace

extern "C" void h18_002df484_candidate() {
    auto* const mgr = reinterpret_cast<const UiMgr*>(kMgrAddr);
    alignas(4) u8 tmp[0x48];

    reinterpret_cast<FnQueryTransform>(kAddrQueryTransform)(tmp, mgr->work->handle_2b4);
    const auto* const src = reinterpret_cast<const TransformBlock*>(tmp);

    UiWork* work = mgr->work;
    work->block_a = *src;
    work->block_b = *src;

    reinterpret_cast<FnResetObj>(kAddrResetObj)(work->handle_2b4, 0u);
    reinterpret_cast<FnDestroyObj>(kAddrDestroyObj)(mgr->work->handle_2b4);

    work = mgr->work;
    work->handle_2b4 = 0u;
    work->flag_2b0 = 0u;
    reinterpret_cast<FnPostCleanup>(kAddrPostCleanup)(work);
}
