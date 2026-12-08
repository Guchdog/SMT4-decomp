#include "types.h"
#include "engine/asd_text.h"

using namespace smt4::engine;

extern "C" {
AsdFontEntry* AsdFont_GetEntry(u32 index);
void AsdMem_Free(void* ptr);
u32 AsdText_Utf8ToCodes(const char* src, u16* dst, u32 mode);
u32 AsdText_SerializeCodes(const u16* src, u16* dst, u32 mode);
void* AsdMem_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);
int AsdText_IsControlCode(u32 code);
void* AsdFont_GetGlyph(AsdFontEntry* entry, u32 code);
int AsdText_UpdateLayout(AsdText* text);
void AsdText_ClearGlobalState();
}

extern u16 g_AsdTextDecodeBuffer[];
extern u16 g_AsdTextCodeBuffer[];
extern void* g_AsdTextCodeTable[8];
extern u16 g_AsdTextCodeChars[8];
extern s32 g_AsdTextCodeCounts[8];

extern "C" void h18_00286c5c_candidate(
    void* text, s32 a, s32 b, s32 c, s32 d, const char* s)
{
    AsdText* t = static_cast<AsdText*>(text);

    t->mode = b;
    t->scale_x = static_cast<f32>(c);
    t->scale_y = static_cast<f32>(d);

    t->font = AsdFont_GetEntry(static_cast<u32>(a));

    if (t->font2_id == -1)
        t->font2 = nullptr;
    else
        t->font2 = AsdFont_GetEntry(static_cast<u32>(t->font2_id));

    if (t->font3_id == -1)
        t->font3 = nullptr;
    else
        t->font3 = AsdFont_GetEntry(static_cast<u32>(t->font3_id));

    t->flags &= ~0x10u;
    t->field_24 = 0;
    t->field_08 = 0;
    t->field_10 = 0;
    t->field_0c = 0;
    t->field_40 = 0;
    t->field_44 = 1;
    t->field_46 = 0;
    t->field_48 = 0;
    t->field_4c = 0.0f;
    t->field_b0 = 0;

    u32 state = 0;

    if (t->glyphs != nullptr) {
        AsdMem_Free(t->glyphs);
        t->glyphs = nullptr;
    }

    if (s[0] != 0) {
        AsdText_Utf8ToCodes(s, g_AsdTextDecodeBuffer, 0);
        u32 count = AsdText_SerializeCodes(
            g_AsdTextDecodeBuffer, g_AsdTextCodeBuffer, 0);
        t->glyph_count = count;
        t->glyphs = static_cast<AsdTextGlyph*>(
            AsdMem_Alloc(0x100u, 0x100u, 0u, count * 0x20u, 0u));

        AsdFontInfo* primary = t->font->info;
        AsdFontInfo* secondary =
            (t->font2 != nullptr) ? t->font2->info : nullptr;
        AsdFontInfo* tertiary =
            (t->font3 != nullptr) ? t->font3->info : nullptr;

        t->line_count = 1;
        t->field_46 = 0;
        for (u32 i = 0; i < 16u; ++i)
            t->field_5c[i] = 0;
        t->field_48 = 0;
        t->field_4c = 0.0f;

        u32 in_escape = 0;
        for (u32 i = 0; i < count; ++i) {
            AsdTextGlyph* glyph = &t->glyphs[i];
            u16 raw = g_AsdTextCodeBuffer[i];
            u16 code = static_cast<u16>((raw >> 8) | (raw << 8));

            glyph->code = code;
            if (code == 0xFFFFu)
                break;

            if (in_escape != 0u) {
                if (code == 0u) {
                    in_escape = 0u;
                    continue;
                }
            } else if (code == 0u) {
                code = 0x8260u;
            }

            if (AsdText_IsControlCode(code) == 0) {
                if (state == 2u) {
                    if (tertiary != nullptr) {
                        if (tertiary->vtable->has_glyph(tertiary, code) == 0)
                            code = g_AsdTextCodes.default_code;
                        tertiary->vtable->store(tertiary, glyph->shape, code);
                        glyph->bitmap = AsdFont_GetGlyph(t->font3, code);
                    }
                    continue;
                }
                if (in_escape != 0u) {
                    if (secondary != nullptr) {
                        if (secondary->vtable->has_glyph(secondary, code) == 0)
                            code = g_AsdTextCodes.default_code;
                        secondary->vtable->store(secondary, glyph->shape, code);
                        glyph->bitmap = AsdFont_GetGlyph(t->font2, code);
                    }
                    continue;
                }

                if (primary->vtable->has_glyph(primary, code) == 0)
                    code = g_AsdTextCodes.default_code;
                if (g_AsdTextCodes.special_code != 0u &&
                    g_AsdTextCodes.special_code == code) {
                    code = 0x8140u;
                }
                primary->vtable->store(primary, glyph->shape, code);
                glyph->bitmap = AsdFont_GetGlyph(t->font, code);
                continue;
            }

            if (code == 0xF816u) {
                state = 1u;
                continue;
            }
            if (code > 0xF816u) {
                u32 delta = code - 0xF816u;
                if (delta == 1u) {
                    state = 2u;
                    continue;
                }
                if (delta == 2u) {
                    state = 0u;
                    continue;
                }
                if (delta == 3u || delta == 4u) {
                    ++i;
                    t->glyphs[i].code = g_AsdTextCodeBuffer[i];
                    continue;
                }
            } else if (code == 0xF812u) {
                in_escape = 1u;
                continue;
            } else if (code > 0xF812u) {
                u32 delta = code - 0xF812u;
                if (delta == 1u) {
                    for (u32 n = 0; n < 4u; ++n) {
                        ++i;
                        t->glyphs[i].code = g_AsdTextCodeBuffer[i];
                    }
                    continue;
                }
                if (delta == 2u) {
                    for (u32 n = 0; n < 2u; ++n) {
                        ++i;
                        t->glyphs[i].code = g_AsdTextCodeBuffer[i];
                    }
                    continue;
                }
            } else if (code == 0xF802u) {
                ++t->line_count;
                continue;
            } else if (code == 0xF804u) {
                ++i;
                t->glyphs[i].code = g_AsdTextCodeBuffer[i];
                continue;
            }

            u32 idx = 0u;
            while (idx < 8u) {
                if (g_AsdTextCodeTable[idx] != nullptr &&
                    g_AsdTextCodeChars[idx] == code) {
                    break;
                }
                ++idx;
            }
            if (idx < 8u) {
                for (u32 j = 0u; j < 8u; ++j) {
                    if (g_AsdTextCodeTable[j] != nullptr &&
                        g_AsdTextCodeChars[j] == code) {
                        s32 expand = g_AsdTextCodeCounts[j];
                        if (expand > 0) {
                            for (s32 n = 0; n < expand; ++n) {
                                ++i;
                                t->glyphs[i].code = g_AsdTextCodeBuffer[i];
                            }
                        }
                        break;
                    }
                }
            }
        }
    }

    if (b == -1) {
        while (AsdText_UpdateLayout(t) == 0) {
        }
    }
    AsdText_ClearGlobalState();
}
