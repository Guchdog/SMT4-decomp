#include "camp/camp_cec.h"

namespace {

using FnAsdMemAlloc = void* (*)(u32 align, u32 heap, u32 flags, u32 size, u32 count);
using FnAsdMemZero = void (*)(void* dst, u32 size);
using FnAsdTaskCreateCalc = void* (*)(const char* name, u32 prio, u32 arg2, u32 arg3, void* cb, u32 arg5, u32 arg6);
using FnAsdTaskCreateDraw = void* (*)(const char* name, u32 prio, u32 arg2, u32 arg3, void* cb, u32 arg5, u32 arg6, void* parent);
using FnScriptVmLoadTable = void (*)(const char* path, u32* out_handle, u32 flags);
using FnSoundPlaySE = void (*)(u32 se_id);

constexpr u32 kGlobalCecSettingWorkAddr = 0x0043DAF8u;
constexpr u32 kAsdMemAllocAddr = 0x002C4B84u;
constexpr u32 kAsdMemZeroAddr = 0x002C4B30u;
constexpr u32 kAsdTaskCreateCalcAddr = 0x002C5978u;
constexpr u32 kAsdTaskCreateDrawAddr = 0x002C4C00u;
constexpr u32 kScriptVmLoadTableAddr = 0x00297704u;
constexpr u32 kSoundPlaySEAddr = 0x002B8B78u;

constexpr u32 kCampCecSettingCalcAddr = 0x001FFF64u;
constexpr u32 kCampCecSettingDrawUpAddr = 0x001FFF48u;

} // namespace

extern "C" void h18_002f5bc0_candidate(void) {
    using smt4::camp::CecSettingWork;

    auto** const g_work = reinterpret_cast<CecSettingWork**>(kGlobalCecSettingWorkAddr);
    const auto asd_mem_alloc = reinterpret_cast<FnAsdMemAlloc>(kAsdMemAllocAddr);
    const auto asd_mem_zero = reinterpret_cast<FnAsdMemZero>(kAsdMemZeroAddr);
    const auto create_calc = reinterpret_cast<FnAsdTaskCreateCalc>(kAsdTaskCreateCalcAddr);
    const auto create_draw = reinterpret_cast<FnAsdTaskCreateDraw>(kAsdTaskCreateDrawAddr);
    const auto load_table = reinterpret_cast<FnScriptVmLoadTable>(kScriptVmLoadTableAddr);
    const auto play_se = reinterpret_cast<FnSoundPlaySE>(kSoundPlaySEAddr);

    CecSettingWork* work = *g_work;
    if (work == nullptr) {
#ifdef MUTANT_WRONG_ALLOC_SIZE
        work = static_cast<CecSettingWork*>(asd_mem_alloc(0x100u, 0x100u, 0u, 0x40u, 1u));
#else
        work = static_cast<CecSettingWork*>(asd_mem_alloc(0x100u, 0x100u, 0u, sizeof(CecSettingWork), 1u));
#endif
        *g_work = work;
    }

#ifdef MUTANT_WRONG_ALLOC_SIZE
    asd_mem_zero(work, 0x40u);
#else
    asd_mem_zero(work, sizeof(CecSettingWork));
#endif

    work->calc_task = create_calc(
        "CampCecSetting Calc",
        1u,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecSettingCalcAddr),
        0u,
        0u
    );

    create_draw(
        "CampCecSetting DrawUpLeft",
        0x81u,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecSettingDrawUpAddr),
        0u,
        0u,
        work->calc_task
    );

#ifndef MUTANT_SKIP_SECOND_DRAW
    create_draw(
        "CampCecSetting DrawUpRight",
        0xDFu,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecSettingDrawUpAddr),
        0u,
        0u,
        work->calc_task
    );
#endif

    load_table("camp/CecSetting_scr.bf", &work->script_bf, 0u);
    load_table("camp/CecSetting_msg.mbm", &work->msg_mbm, 0u);

    work->field_10 = 0u;
    work->field_14 = 1u;

    work->table_a[0] = 2u;
    work->table_a[1] = 3u;
#ifdef MUTANT_WRONG_TABLE_VALUE
    work->table_a[2] = 99u;
#else
    work->table_a[2] = 4u;
#endif
    work->table_a[3] = 5u;
    work->table_a[4] = 6u;

    work->field_2c = 10u;
    work->field_30 = 7u;
    work->field_34 = 11u;
    work->field_38 = 0u;
    work->field_3c = 2u;

#ifdef MUTANT_WRONG_SE_ID
    play_se(0xE1u);
#else
    play_se(0xE2u);
#endif
}
