#include "types.h"
#include <cstdint>

namespace h18_00117ca4 {

constexpr u32 kFrameTexPtrAddr = 0x0043E278u;
constexpr u32 kAsdGpuStatePtrAddr = 0x0044EA00u;
constexpr u32 kTitleDbgBgWorkPtrAddr = 0x0044E2E8u;
constexpr u32 kTitleDbgBgStr1Addr = 0x00407EDEu;
constexpr u32 kTitleDbgBgStr2Addr = 0x00407EEAu;
constexpr u32 kTitleDbgBgCalcFnAddr = 0x001250FCu;
constexpr u32 kTitleDbgBgDrawFnAddr = 0x00126344u;
constexpr u32 kTitleDbgBgSubFnAddr = 0x00125D88u;

struct AsdTexture {
    u8 pad_00[0x14];
    s32 width;   // +0x14
    s32 height;  // +0x18
    u8 pad_1c[0x20];
    u32 field_3c;  // +0x3C
    u32 field_40;  // +0x40
};

struct TitleDbgBgView {
    u8 pad_0000[0xEE4];
    u8 field_ee4;                // +0x0EE4
    u8 pad_ee5[3];
    f32 field_ee8;               // +0x0EE8
    f32 field_eec;               // +0x0EEC
    f32 field_ef0;               // +0x0EF0
    f32 field_ef4;               // +0x0EF4
    f32 field_ef8;               // +0x0EF8
    f32 field_efc;               // +0x0EFC
    f32 field_f00;               // +0x0F00
    f32 field_f04;               // +0x0F04
    u8 pad_f08[8];
    void* field_f10;             // +0x0F10
    f32 field_f14;               // +0x0F14
    s32 field_f18;               // +0x0F18
    u8 field_f1c;                // +0x0F1C
    u8 pad_f1d[3];
    AsdTexture* overlay_textures[2];  // +0x0F20 / +0x0F24
    u8 pad_f28[0xB4];
    AsdTexture* field_fdc;       // +0x0FDC
};

struct TitleDbgBgWork {
    void* task;         // +0x00
    u8 field_04;        // +0x04
    u8 pad_05[3];
    u32 field_08;       // +0x08
    u32 field_0c;       // +0x0C
    char name_buf[0x80];  // +0x10..+0x90
};

static inline void AsdGpuList_Push(u8* gpu, u32 table_offset, void* value) {
    u32* header = reinterpret_cast<u32*>(gpu + table_offset);
    const u32 index = header[0];
    const u32 previous = *reinterpret_cast<const u32*>(gpu + table_offset + 8u + index * 4u);
    const u32 val_u32 = static_cast<u32>(reinterpret_cast<std::uintptr_t>(value));
    header[0] = index + 1u;
    *reinterpret_cast<u32*>(gpu + table_offset + 8u + (index + 1u) * 4u) = val_u32;
    u8* dirty = gpu + table_offset + 0x18u;
    if (*dirty == 0 && previous == val_u32) {
        return;
    }
    void (*callback)(void*) = *reinterpret_cast<void (**)(void*)>(gpu + table_offset + 0x1Cu);
    callback(value);
    *dirty = 0;
}

static inline void AsdGpuList_Overwrite(u8* gpu, u32 table_offset, void* value) {
    u32* header = reinterpret_cast<u32*>(gpu + table_offset);
    const u32 index = header[0];
    const u32 previous = *reinterpret_cast<const u32*>(gpu + table_offset + 8u + index * 4u);
    const u32 val_u32 = static_cast<u32>(reinterpret_cast<std::uintptr_t>(value));
    *reinterpret_cast<u32*>(gpu + table_offset + 8u + index * 4u) = val_u32;
    u8* dirty = gpu + table_offset + 0x18u;
    if (*dirty == 0 && previous == val_u32) {
        return;
    }
    void (*callback)(void*) = *reinterpret_cast<void (**)(void*)>(gpu + table_offset + 0x1Cu);
    callback(value);
    *dirty = 0;
}

static inline void AsdGpuList_Pop(u8* gpu, u32 table_offset) {
    u32* header = reinterpret_cast<u32*>(gpu + table_offset);
    const u32 index = header[0];
    const u32 previous = *reinterpret_cast<const u32*>(gpu + table_offset + 8u + index * 4u);
    header[0] = index - 1u;
    const u32 current = *reinterpret_cast<const u32*>(gpu + table_offset + 8u + (index - 1u) * 4u);
    u8* dirty = gpu + table_offset + 0x18u;
    if (*dirty == 0 && previous == current) {
        return;
    }
    void (*callback)(void*) = *reinterpret_cast<void (**)(void*)>(gpu + table_offset + 0x1Cu);
    callback(reinterpret_cast<void*>(static_cast<std::uintptr_t>(current)));
    *dirty = 0;
}

}  // namespace h18_00117ca4

extern "C" {
void Title_UpdateTextureSize(void* texture, void* size_slot);
f32 Camp_GetAspectScale(f32 a, f32 b);
void* UiGpu_SetViewportParams(s32 a0, s32 a1);
void* UiGpu_SetRenderMode(s32 a0, s32 a1, s32 a2);
void Ui_DrawModel(void* gpu_state, void* model);
void Title_DrawQuad(void* object, void* a, void* b, void* c,
                    f32 s0, f32 s1, f32 s2, f32 s3,
                    f32 s4, f32 s5, f32 s6, f32 s7,
                    f32 s8, f32 s9, f32 s10, f32 s11,
                    f32 s12, f32 s13, f32 s14, f32 s15,
                    f32 t0, f32 t1, f32 t2, f32 t3);

void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);
void AsdString_Format(char* dst, const char* fmt, const char* s1, const char* s2);
void* AsdTask_Create(const char* name, u32 prio, u32 a2, u32 a3,
                     void* calc_fn, void* draw_fn, u32 a6);
void AsdTask_Register(const char* name, u32 type, u32 a2, u32 a3,
                      void* fn, u32 a5, u32 a6, void* task);
void battle_func_002c45b8(void* task, u32 a1);
}

extern "C" void titleDbgBg_func_00117ca4(s32 mode) {
    using namespace h18_00117ca4;

    TitleDbgBgView* const work = *reinterpret_cast<TitleDbgBgView* const*>(kFrameTexPtrAddr);
    AsdTexture* const texture = (mode != 0) ? work->overlay_textures[0]
                                            : work->overlay_textures[1];
    texture->width = 0x200;
    texture->height = 0x200;
    work->field_fdc->width = texture->width;
    work->field_fdc->height = texture->height;
    Title_UpdateTextureSize(texture, work->field_fdc);
    work->field_fdc->width >>= 1;
    work->field_fdc->height >>= 1;

    AsdTexture* const target = work->field_fdc;
    f32 width_scale = 240.0f;
    const f32 height_scale = 400.0f;
    if (work->field_ee4 == 0 && mode != 0) {
        width_scale = 480.0f;
    }

    const f32 ratio = Camp_GetAspectScale(2.0f, 1.0f);
    const f32 inv_w = (width_scale / ratio) / static_cast<f32>(target->width);
    const f32 inv_h = (height_scale / ratio) / static_cast<f32>(target->height);

    const u32 enabled = (work->field_f1c != 0) ? 1u : 0u;
    target->field_3c = enabled;
    target->field_40 = enabled;

    u8* const gpu_state = *reinterpret_cast<u8* const*>(kAsdGpuStatePtrAddr);
    void* const viewport = UiGpu_SetViewportParams(1, 0);
    AsdGpuList_Push(gpu_state, 0x124Cu, viewport);

    switch (work->field_f18) {
    case 0: {
        void* const primitive = UiGpu_SetRenderMode(6, 7, 0);
        AsdGpuList_Overwrite(gpu_state, 0x12ACu, primitive);
        break;
    }
    case 1: {
        void* const primitive = UiGpu_SetRenderMode(6, 1, 0);
        AsdGpuList_Overwrite(gpu_state, 0x12ACu, primitive);
        break;
    }
    case 2: {
        void* const primitive = UiGpu_SetRenderMode(6, 1, 2);
        AsdGpuList_Overwrite(gpu_state, 0x12ACu, primitive);
        break;
    }
    default:
        break;
    }

    Ui_DrawModel(gpu_state, target);

    Title_DrawQuad(
        work->field_f10, work->field_f10, work->field_f10, work->field_f10,
        work->field_ee8, work->field_ef8, work->field_f14,
        work->field_eec, work->field_efc, work->field_f14,
        work->field_ef0, work->field_f00, work->field_f14,
        work->field_ef4, work->field_f04, work->field_f14,
        inv_w, 0.0f, inv_w, inv_h,
        0.0f, 0.0f, 0.0f, inv_h);

    if (work->field_f18 != 0) {
        void* const pop_primitive = UiGpu_SetRenderMode(6, 7, 0);
        AsdGpuList_Overwrite(gpu_state, 0x12ACu, pop_primitive);
    }
    AsdGpuList_Pop(gpu_state, 0x124Cu);
}

extern "C" void titleDbgBg_init_00118070(void) {
    using namespace h18_00117ca4;

    TitleDbgBgWork* const work = static_cast<TitleDbgBgWork*>(
        AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x90u, 1u));
    *reinterpret_cast<TitleDbgBgWork**>(kTitleDbgBgWorkPtrAddr) = work;
    work->field_08 = 0u;
    work->field_0c = 0u;
    AsdString_Format(
        work->name_buf,
        "%s %s",
        reinterpret_cast<const char*>(kTitleDbgBgStr1Addr),
        reinterpret_cast<const char*>(kTitleDbgBgStr2Addr));
    work->field_04 = 0u;
    void* const task = AsdTask_Create(
        "TBG C",
        2u,
        0u,
        0u,
        reinterpret_cast<void*>(kTitleDbgBgCalcFnAddr),
        reinterpret_cast<void*>(kTitleDbgBgDrawFnAddr),
        0u);
    work->task = task;
    AsdTask_Register(
        "TBG U",
        0x73u,
        0u,
        0u,
        reinterpret_cast<void*>(kTitleDbgBgSubFnAddr),
        0u,
        0u,
        task);
}

extern "C" void titleDbgBg_cleanup_00118198(void) {
    using namespace h18_00117ca4;

    TitleDbgBgWork* const work = *reinterpret_cast<TitleDbgBgWork* const*>(kTitleDbgBgWorkPtrAddr);
    battle_func_002c45b8(work->task, 0u);
}
