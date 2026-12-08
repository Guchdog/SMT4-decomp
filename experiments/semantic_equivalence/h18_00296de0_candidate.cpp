#include "types.h"
#include <stdarg.h>

namespace {

constexpr u32 ADDR_ASD_MEM_ALLOC = 0x002C4B84u;
constexpr u32 ADDR_ASD_STRING_LENGTH = 0x002C3290u;
constexpr u32 ADDR_VSNPRINTF_THUMB = 0x002B2574u | 1u;
constexpr u32 ADDR_ASD_TEXT_SET = 0x00286C5Cu;
constexpr u32 ADDR_ASD_MEM_FREE = 0x002C4360u;

inline void* asd_mem_alloc(u32 a, u32 b, u32 c, u32 size, u32 d) {
    return reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(ADDR_ASD_MEM_ALLOC)(
        a, b, c, size, d);
}

inline u32 asd_string_length(const char* s) {
    return reinterpret_cast<u32 (*)(const char*)>(ADDR_ASD_STRING_LENGTH)(s);
}

inline s32 game_vsnprintf(char* dst, u32 size, const char* fmt, va_list ap) {
    return reinterpret_cast<s32 (*)(char*, u32, const char*, va_list)>(
        ADDR_VSNPRINTF_THUMB)(dst, size, fmt, ap);
}

inline void asd_text_set(void* text, s32 a, s32 b, s32 c, s32 d, const char* buffer) {
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32, const char*)>(ADDR_ASD_TEXT_SET)(
        text, a, b, c, d, buffer);
}

inline void asd_mem_free(void* ptr) {
    reinterpret_cast<void (*)(void*)>(ADDR_ASD_MEM_FREE)(ptr);
}

}  // namespace

extern "C" void h18_00296de0_candidate(
    void* text, s32 a, s32 b, s32 c, s32 d, const char* fmt, ...)
{
    u8* buffer = static_cast<u8*>(asd_mem_alloc(0x100u, 0x100u, 0u, 0x1000u, 0u));

    (void)asd_string_length(fmt);

    va_list ap;
    va_start(ap, fmt);
    (void)game_vsnprintf(reinterpret_cast<char*>(buffer), 0x1000u, fmt, ap);
    va_end(ap);

    buffer[0xFFFu] = 0u;
    const u32 length = asd_string_length(reinterpret_cast<const char*>(buffer));
    if (length >= 0xFFDu) {
        buffer[0xFFCu] = 0xFFu;
        buffer[0xFFDu] = 0xFFu;
        buffer[0xFFEu] = 0xFFu;
        buffer[0xFFFu] = 0u;
    } else {
        buffer[length + 0u] = 0xFFu;
        buffer[length + 1u] = 0xFFu;
        buffer[length + 2u] = 0xFFu;
        buffer[length + 3u] = 0u;
    }

    asd_text_set(text, a, b, c, d, reinterpret_cast<const char*>(buffer));
    asd_mem_free(buffer);
}
