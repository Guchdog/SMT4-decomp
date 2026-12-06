#include "types.h"
#include <cstddef>
#include <cstdint>

// Semantic reconstruction candidate for aocFileLoad_func_0015c728 (0x0015C728..0x0015CFD4, 2220 B).
// Contract source: docs/agent-work/h18-aoc-contract.md

struct AocFileLoadNotify {
    u8  pad_00[0x08];
    u32 size;   // +0x08
    u8  pad_0c[0x01];
    u8  ready;  // +0x0D
};
static_assert(offsetof(AocFileLoadNotify, size) == 0x08);
static_assert(offsetof(AocFileLoadNotify, ready) == 0x0D);

struct AocFileLoadJob {
    u32 field_00;                       // +0x00
    u32 flags;                          // +0x04
    u8  state;                          // +0x08
    u8  pad_09[0x0b];                   // +0x09..+0x14
    void* buffer;                       // +0x14
    u32* out;                           // +0x18
    void (*callback)(void*, u32, u32);  // +0x1C
    u32 callback_arg0;                  // +0x20
    u32 size;                           // +0x24
    u32 mode;                           // +0x28
    u32 user;                           // +0x2C
    char path[0x40];                    // +0x30
    char name[0x40];                    // +0x70
    u32 field_b0;                       // +0xB0
    AocFileLoadNotify* notify;          // +0xB4
};
static_assert(sizeof(AocFileLoadJob) == 0xB8);

struct AocLoadContext {
    u8 pad_00[0x450C];
    u8 initialized;                     // +0x450C
};
static_assert(offsetof(AocLoadContext, initialized) == 0x450C);

struct AocFileObject {
    void** vtable;                      // +0x00
    u32 handle;                         // +0x04
    u32 field_08;                       // +0x08
    u32 field_0c;                       // +0x0C
    u32 field_10;                       // +0x10
    u32 field_14;                       // +0x14
};
static_assert(sizeof(AocFileObject) == 0x18);

struct AocFileVTableSlot {
    void** vtable;                      // +0x00
    u32 field_04;                       // +0x04
    u32 field_08;                       // +0x08
    void* self;                         // +0x0C
};
static_assert(offsetof(AocFileVTableSlot, self) == 0x0C);

struct AocAppletState {
    u8  pad_00[0x98];
    u8  field_98;                       // +0x98
    u8  pad_99[0x754 - 0x99];
    u32 flags_754;                      // +0x754
};
static_assert(offsetof(AocAppletState, field_98) == 0x098);
static_assert(offsetof(AocAppletState, flags_754) == 0x754);

struct SdkResult {
    u32 words[2];
};
static_assert(sizeof(SdkResult) == 0x08);

// 20-byte path object; bytes +0x04..+0x0B hold the embedded SdkResult (sp+0x24).
struct AocPathObject {
    u8 status;                          // +0x00
    u8 pad_01[0x03];                    // +0x01..+0x03
    SdkResult result;                   // +0x04..+0x0B
    u32 field_0c;                       // +0x0C
    u32 field_10;                       // +0x10
};
static_assert(sizeof(AocPathObject) == 0x14);

extern "C" {
    extern AocAppletState* g_AocAppletState;   // 0x00432FC8
    extern void* g_CampMessageBundle;          // 0x00433158

    void* AsdWork_Alloc2(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 flag); // 0x002BF798
    void  AsdMem_Free(void* ptr);                                             // 0x002C4360

    void* Result_Construct(void* out, u32 code);                              // 0x002BAD80
    u32   Result_Value(const void* result);                                   // 0x002A1578
    u32   Result_IsReady(const void* path_object);                            // 0x002A17C0
    u32   Result_IsClassA(const void* result);                                // 0x002A14A0
    u32   Result_IsClassB(const void* result);                                // 0x002A140C

    u32   AocApplet_IsFlag10000(void* applet);                                // 0x002A17D4
    u32   AocApplet_Check98(void* applet_field_98);                           // 0x002AD46C

    void* AocPath_Build(void* out, void* path_root, const char* name);        // 0x0015DB38
    void  AocPath_BuildLocal(void* out, void* path_root);                     // 0x002A150C
    u32   AocPath_Dispatch(void* applet, void* path_object,
                           u32 word2, u32 word3);                             // 0x0015DC64
    void  AocPath_Commit(void* applet, const void* path_object,
                         u32 code, u32 zero);                                 // 0x002BACA8

    void  AsdFile_Pair_Init(void* pair);                                      // 0x002BB09C
    s32   AsdFile_Open(void* out, const void* path, u32 mode);                // 0x002BB8E4
    s32   AsdFile_GetSize(void* file, u64* out_size);                         // 0x002BB88C
    s32   AsdFile_Read(void* file, u32* out_read, void* buffer, u32 size);    // 0x002BB804
    void  AsdFile_ReleaseHandle(void* handle);                                // 0x002B93F0
    void  AsdFile_NotifyClose();                                              // 0x002BCE48

    u32   AsdLoadFile_func_002ae6c8(const char* name, u32* out_status,
                                    u32 flags, void* callback,
                                    u32 callback_arg, u32 user);              // 0x002AE6C8
    u32   AsdLoadFile_Immediate(const char* name, u32* out_status,
                                u32 flags, u32 user);                         // 0x002A14E8
    void* AsdFile_LoadSync(const char* name, u32* out_size,
                           u32 flags, u32 user);                              // 0x002C5E3C
    void* AsdSound_GetTableEntry(u32 index);                                  // 0x002C583C

    // Thumb targets (blx)
    int   MbsInit(void* state);                                               // 0x002B9426
    u32   MbrLen(const char* s, u32 n, void* state);                          // 0x002B9408
    u32   MbrToWc(u16* out, const char* s, u32 n, void* state);               // 0x002C6388
}

namespace {

constexpr u32 kAocFileVTableTable = 0x00420870;

u32 AocNormaliseResultCode(u32 code) {
    if ((code & 0x80000000u) != 0) {
        return 0xFFFFFFE0u + (code >> 27);
    }
    return code >> 27;
}

void AocFile_Close(u32* handle_ptr) {
    u32 handle = *handle_ptr;
    if ((handle & ~1u) != 0) {
        if ((handle & 1u) != 0) {
            AsdFile_NotifyClose();
        }
        AsdFile_ReleaseHandle(reinterpret_cast<void*>(handle & ~1u));
        *handle_ptr = 0;
    }
}

} // namespace

extern "C" void h18_0015c728_candidate(void* ctx, void* job_ptr) {
    auto* context = static_cast<AocLoadContext*>(ctx);
    auto* job = static_cast<AocFileLoadJob*>(job_ptr);

    AocPathObject path_object{};
    path_object.status = 1;
    AsdFile_Pair_Init(&path_object.result);
    path_object.field_0c = 0;
    path_object.field_10 = 0;
    SdkResult file_init_res{};
    Result_Construct(&file_init_res, 0);
    Result_Construct(&path_object.result, 0);
    path_object.status = 0x64;

    AocFileObject file{};
    file.vtable = nullptr;
    file.handle = 0;

    AocPathObject built{};
    bool did_reinit = false;

    if (job->state == 1) {
        if ((job->flags & 2) == 0) {
            job->state = 3;
            g_AocAppletState->flags_754 |= 0x40;
            return;
        }
        if ((job->flags & 1) == 0) {
            job->buffer = AsdFile_LoadSync(job->name, &job->size, job->mode, job->user);
            job->state = 3;
            return;
        }
        if (job->callback != nullptr) {
            AsdLoadFile_func_002ae6c8(job->name, job->out, job->mode,
                                      reinterpret_cast<void*>(job->callback),
                                      job->callback_arg0, job->user);
            job->state = 2;
            return;
        }
        AsdLoadFile_Immediate(job->name, job->out, job->mode, job->user);
        job->state = 2;
        return;
    }

    if (job->state == 2) {
        job->state = 3;
        return;
    }

    if (job->state != 0) {
        return;
    }

    if (AocApplet_IsFlag10000(g_AocAppletState) == 0) {
        if ((job->flags & 2) == 0) {
            job->state = 3;
            g_AocAppletState->flags_754 |= 0x40;
            return;
        }
        job->state = 1;
        g_AocAppletState->flags_754 |= 0x20;
        return;
    }

    if (AocApplet_Check98(&g_AocAppletState->field_98) != 0) {
        g_AocAppletState->flags_754 &= ~0x10000u;
        path_object.status = 0xC8;
        goto cleanup_result;
    }

    AocPath_Build(&built, g_CampMessageBundle, job->path);
    path_object = built;

    if (Result_IsReady(&path_object) != 0) {
        goto cleanup_result;
    }

    {
        const auto* slot = reinterpret_cast<const AocFileVTableSlot*>(kAocFileVTableTable);
        void** vtable = slot->vtable;
        file.vtable = vtable;
        const u32 base_offset = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(vtable) - 0x30);
        *reinterpret_cast<void**>(reinterpret_cast<u8*>(&file) + base_offset) = slot->self;

        u8 mbs_state[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        u16 wide_path[0x108];
        MbsInit(mbs_state);
        const char* scan = job->path;
        u16* write = wide_path;
        for (;;) {
            const u32 length = MbrLen(scan, 0x105, mbs_state);
            if (length == 0) {
                break;
            }
            if (MbrToWc(write, scan, length, mbs_state) == 0) {
                break;
            }
            write += 1;
            scan += length;
        }
        *write = 0;

        file.vtable = vtable;
        file.handle = 0;
        const s32 open_result = AsdFile_Open(&file.handle, wide_path, 1);
        Result_Construct(&path_object.result, static_cast<u32>(open_result));
        if (static_cast<s32>(Result_Value(&path_object.result)) < 0) {
            AocFile_Close(&file.handle);
            goto cleanup_result;
        }

        u64 stream_size = 0;
        const s32 size_result = AsdFile_GetSize(&file.handle, &stream_size);
        Result_Construct(&path_object.result, static_cast<u32>(size_result));
        if (static_cast<s32>(Result_Value(&path_object.result)) < 0) {
            AocFile_Close(&file.handle);
            goto cleanup_result;
        }

        job->size = static_cast<u32>(stream_size);

        if (job->buffer == nullptr) {
            if (job->mode == 0x10) {
                job->buffer = AsdWork_Alloc2(0x100, 0x100, 0, job->size, job->user, 0);
            } else if (job->mode == 1) {
                job->buffer = AsdWork_Alloc2(0x10000, 0x100, 0, job->size, job->user, 1);
            } else if (job->mode == 0x11) {
                job->buffer = AsdWork_Alloc2(0x10000, 0x100, 0, job->size, job->user, 0);
            } else {
                job->buffer = AsdWork_Alloc2(0x100, 0x100, 0, job->size, job->user, 1);
            }
        }

        u32 read_count = 0;
        const s32 read_result = AsdFile_Read(&file.handle, &read_count, job->buffer, job->size);
        Result_Construct(&path_object.result, static_cast<u32>(read_result));
        if (read_count == 0) {
            Result_Construct(&path_object.result, 0xD9004586u);
        }
        if (static_cast<s32>(Result_Value(&path_object.result)) < 0) {
            AocFile_Close(&file.handle);
            goto cleanup_result;
        }

        AocFile_Close(&file.handle);

        if (context->initialized == 1) {
            goto success;
        }

        AocPath_BuildLocal(&built, g_CampMessageBundle);
        path_object = built;
        if (Result_IsReady(&path_object) == 0) {
            goto success;
        }
        goto cleanup_result;
    }

cleanup_result:
    AsdSound_GetTableEntry(0);
    AocPath_BuildLocal(&built, g_CampMessageBundle);
    g_AocAppletState->flags_754 = (g_AocAppletState->flags_754 & ~0x10000u) | 0x10u;

    if (job->buffer != nullptr) {
        AsdMem_Free(job->buffer);
        job->buffer = nullptr;
    }
    if (job->out != nullptr) {
        *job->out = 0;
    }

    if (Result_Value(&path_object.result) == 0xC9413891u) {
        AsdSound_GetTableEntry(0);
        return;
    }

    if (AocApplet_Check98(&g_AocAppletState->field_98) != 0) {
        g_AocAppletState->flags_754 &= ~0x10000u;
    } else if (path_object.status != 0xC8) {
        goto retry_commit;
    }

    AsdSound_GetTableEntry(0);
    path_object.status = 0xC8;
    job->state = 1;
    {
        const u32 code = (g_AocAppletState->flags_754 & 0x100u) != 0 ? 0x66u : 0x65u;
        AocPath_Commit(g_AocAppletState, &path_object, code, 0);
    }
    did_reinit = true;

retry_commit:
    built = path_object;
    {
        const u32 ret = AocPath_Dispatch(g_AocAppletState, &built,
                                         path_object.result.words[0],
                                         path_object.result.words[1]);
        if (ret != 0) {
            path_object.status = 0x64;
            job->state = 1;
        } else if (!did_reinit) {
            AsdSound_GetTableEntry(0);
        }
    }

    // Pass &path_object.result (sp+0x24), not &file.handle (sp+0x0C).
    if (Result_IsClassA(&path_object.result) != 0 ||
        Result_IsClassB(&path_object.result) != 0) {
        path_object.status = 0x64;
        job->state = 1;
        if (AocNormaliseResultCode(Result_Value(&path_object.result)) == static_cast<u32>(-4)) {
            if (static_cast<s32>(Result_Value(&path_object.result)) < 0) {
                AsdFile_NotifyClose();
            }
        }
        if (AocNormaliseResultCode(Result_Value(&path_object.result)) == static_cast<u32>(-5)) {
            if (static_cast<s32>(Result_Value(&path_object.result)) < 0) {
                AsdFile_NotifyClose();
            }
        }
        return;
    }

    AsdSound_GetTableEntry(0);
    path_object.status = 0x64;
    job->state = 1;
    Result_Value(&path_object.result);
    return;

success:
    if ((job->flags & 1) != 0 && job->out != nullptr) {
        *job->out = static_cast<u32>(reinterpret_cast<std::uintptr_t>(job->buffer));
    }
    if (job->callback != nullptr) {
        job->callback(job->buffer, job->callback_arg0, job->size);
    }
    job->state = 3;

    if (job->notify != nullptr) {
        job->notify->ready = 1;
        job->notify->size = job->size;
    }

    AocFile_Close(&file.handle);
}
