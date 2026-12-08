#include "types.h"
#include "engine/asd_text.h"

using namespace smt4::engine;

extern "C" {
void AsdRef_Dec(void* obj);
void AsdMem_Free(void* ptr);
void* AsdMemory_func_002c23f8(u32 size);
void* AsdFont_CreateInfo(void* self);
int AsdFont_Parse(void* info, void* resource);
void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);
void* AsdTexture_Create(u32 kind);
void AsdTexture_Finalize(void* texture);
}

extern "C" int h18_002c4710_candidate(u32 index, const void* data) {
    if (g_AsdFontManager.entries == nullptr || g_AsdFontManager.count <= index)
        return 0;

    AsdFontEntry* entry = &g_AsdFontManager.entries[index];
    if (entry == nullptr)
        return 0;

    if (entry->resource != nullptr) {
        if (entry->textures != nullptr) {
            for (u32 i = 0; i < entry->texture_count; ++i) {
                AsdFontTexture* texture = entry->textures[i];
                texture->data = nullptr;
                AsdRef_Dec(texture);
            }
            AsdMem_Free(entry->textures);
            entry->textures = nullptr;
        }
        if (entry->info != nullptr) {
            void** vtable = *(void***)entry->info;
            ((void (*)(AsdFontInfo*))vtable[1])(entry->info);
            entry->info = nullptr;
        }
        if (entry->resource != nullptr) {
            AsdMem_Free(entry->resource);
            entry->resource = nullptr;
        }
        entry->chunk = nullptr;
    }

    entry->resource = const_cast<void*>(data);

    void* info = AsdMemory_func_002c23f8(0x18);
    if (info != nullptr)
        info = AsdFont_CreateInfo(info);
    entry->info = (AsdFontInfo*)info;

    if (AsdFont_Parse(entry->info, entry->resource) == 0)
        return 1;

    u8* cursor = (u8*)entry->resource + *(u16*)((u8*)entry->resource + 6);
    u32 chunk_count = *(u16*)((u8*)entry->resource + 0x10);
    u8* found = nullptr;
    for (u32 i = 0; i < chunk_count; ++i) {
        u32 tag = *(u32*)cursor;
        u32 next = *(u32*)(cursor + 4);
        if (tag == 0x464E4946)
            found = cursor + 8;
        cursor += next;
    }
    entry->chunk = found;

    AsdFontHeader* header = *(AsdFontHeader**)(found + 8);

    entry->textures = (AsdFontTexture**)AsdMem_AllocAlign(
        0x100u, 0x100u, 0u, (u32)header->glyph_count * 4u, 1u);
    entry->texture_count = header->glyph_count;
    entry->field_28 = 0.0f;
    entry->format = header->format;

    switch (header->format) {
    case 0:
        entry->field_18 = 0x6752;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x20;
        break;
    case 1:
        entry->field_18 = 0x6754;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x18;
        break;
    case 2:
        entry->field_18 = 0x6752;
        entry->field_1c = 0x8034;
        entry->field_20 = 0x10;
        break;
    case 3:
        entry->field_18 = 0x6754;
        entry->field_1c = 0x8363;
        entry->field_20 = 0x10;
        break;
    case 4:
        entry->field_18 = 0x6752;
        entry->field_1c = 0x8033;
        entry->field_20 = 0x10;
        break;
    case 5:
        entry->field_18 = 0x6758;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x10;
        break;
    case 8:
        entry->field_18 = 0x6756;
        entry->field_1c = 0x1401;
        entry->field_20 = 0x08;
        break;
    case 9:
        entry->field_18 = 0x6758;
        entry->field_1c = 0x6760;
        entry->field_20 = 0x08;
        break;
    case 11:
        entry->field_18 = 0x6756;
        entry->field_1c = 0x6761;
        entry->field_20 = 0x04;
        break;
    case 6:
    case 7:
    case 10:
    default:
        entry->field_18 = 0x6756;
        entry->field_1c = 0x1401;
        entry->field_20 = 0;
        return 1;
    }

    entry->encoding = (entry->field_18 == 0x6756) ? 2 : 1;

    u32 offset = 0;
    for (u32 i = 0; i < entry->texture_count; ++i) {
        AsdFontTexture* texture = (AsdFontTexture*)AsdTexture_Create(0);
        entry->textures[i] = texture;

        texture->field_04 = 0xDE1;
        texture->field_08 = 0x10000;
        texture->field_0c = 0x2000000;
        texture->field_10 = 0;
        texture->width = header->width;
        texture->height = header->height;
        texture->field_1c = entry->field_18;
        texture->field_20 = entry->field_1c;
        texture->data = (u8*)header->glyph_data + offset;
        texture->field_28 = header->glyph_stride;

        AsdTexture_Finalize(texture);

        offset += header->glyph_stride;
    }

    return 1;
}
