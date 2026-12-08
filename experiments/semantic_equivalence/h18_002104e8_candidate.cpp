#include "types.h"

namespace {

using FnAsdMemAllocAlign = void* (*)(u32 align, u32 heap, u32 flags, u32 size, u32 count);
using FnAsdMemCopyFrom = void (*)(const void* src, void* dst, u32 size);
using FnAsdSaveWrite = u32 (*)(u32 device, u32 file, const void* buffer, u32 size);
using FnAsdMemFree = void (*)(void* ptr);
using FnHelperCallback = void (*)(u32 entry);

constexpr u32 kAsdMemAllocAlignAddr = 0x002C54F0u;
constexpr u32 kAsdMemCopyFromAddr = 0x002BD610u;
constexpr u32 kAsdSaveWriteAddr = 0x002F5584u;
constexpr u32 kAsdMemFreeAddr = 0x002C4360u;

constexpr u32 kHelperGlobalBaseAddr = 0x004E2F68u;
constexpr u32 kHelperCallbackAddr = 0x002BDC08u;

} // namespace

extern "C" u32 h18_002104e8_candidate(
    u32 device,
    u32 file,
    const void* header,
    const void* payload,
    u32 payload_size
) {
    const auto alloc_align = reinterpret_cast<FnAsdMemAllocAlign>(kAsdMemAllocAlignAddr);
    const auto copy_from = reinterpret_cast<FnAsdMemCopyFrom>(kAsdMemCopyFromAddr);
    const auto save_write = reinterpret_cast<FnAsdSaveWrite>(kAsdSaveWriteAddr);
    const auto mem_free = reinterpret_cast<FnAsdMemFree>(kAsdMemFreeAddr);

#ifdef MUTANT_WRONG_TOTAL_SIZE
    const u32 total = payload_size + 0x40u;
#else
    const u32 total = payload_size + 0x80u;
#endif
    u8* const buffer = static_cast<u8*>(alloc_align(0x100u, 0x100u, 0u, total, 1u));
#ifdef MUTANT_WRONG_HEADER_SIZE
    copy_from(header, buffer, 0x40u);
#else
    copy_from(header, buffer, 0x80u);
#endif
    copy_from(payload, buffer + 0x80u, payload_size);
    const u32 result = save_write(device, file, buffer, total);
#ifndef MUTANT_SKIP_FREE
    mem_free(buffer);
#endif
#ifdef MUTANT_WRONG_RETURN
    (void)result;
    return 0u;
#else
    return result;
#endif
}

extern "C" u32 h18_002105b0_helper(u32 index) {
    const auto callback = reinterpret_cast<FnHelperCallback>(kHelperCallbackAddr);
    const u32 base = *reinterpret_cast<const u32*>(kHelperGlobalBaseAddr + 0x204u);
#ifdef MUTANT_HELPER_WRONG_BOUND
    if (index > 8u || base == 0u) {
#else
    if (index >= 8u || base == 0u) {
#endif
        return 0u;
    }
    const u32 entry = *reinterpret_cast<const u32*>(base + 0x20u + index * 4u);
#ifndef MUTANT_HELPER_SKIP_CALLBACK
    if (entry != 0u) {
        callback(entry);
    }
#else
    (void)entry;
    (void)callback;
#endif
    return 1u;
}
