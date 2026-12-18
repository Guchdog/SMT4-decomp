#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

struct EffPolygonFlashNames {
    s32 field_00; // +0x00
    u8 pad_04[0x08];
    char name[1]; // +0x0C
};
static_assert(offsetof(EffPolygonFlashNames, field_00) == 0x00);
static_assert(offsetof(EffPolygonFlashNames, name) == 0x0C);

struct EffPolygonFlash {
    u8 pad_00[0x30];
    EffPolygonFlashNames* names; // +0x30
};
static_assert(offsetof(EffPolygonFlash, names) == 0x30);

// 0x002BE7FC is Thumb; set bit 0 for ARM->Thumb interworking.
inline s32 Ui_Sprintf(char* dst, const char* fmt, const char* arg) {
    return reinterpret_cast<s32 (*)(char*, const char*, const char*)>(0x002BE7FDu)(
        dst, fmt, arg);
}

inline u32 Engine_Strlen(const char* str) {
    return reinterpret_cast<u32 (*)(const char*)>(0x002C3290u)(str);
}

} // namespace

extern "C" s32 h18_003243bc_candidate(EffPolygonFlash* object, char* buffer) {
    Ui_Sprintf(buffer, "%s", object->names->name);

    const u32 length = Engine_Strlen(buffer);
    for (u32 i = 0u; i < length; ++i) {
        if (buffer[i] == '.') {
            buffer[i] = '\0';
            break;
        }
    }

    return object->names->field_00;
}
