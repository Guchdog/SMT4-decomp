#include "camp/camp_cec.h"

namespace {

using FnAsdMemAlloc = void* (*)(u32 align, u32 heap, u32 flags, u32 size, u32 count);
using FnAsdMemZero = void (*)(void* dst, u32 size);
using FnAsdTaskCreateCalc = void* (*)(const char* name, u32 prio, u32 arg2, u32 arg3, void* cb, u32 arg5, u32 arg6);
using FnAsdTaskCreateDraw = void* (*)(const char* name, u32 prio, u32 arg2, u32 arg3, void* cb, u32 arg5, u32 arg6, void* parent);
using FnCampCecIsModeOne = s32 (*)();
using FnCampCecIsModeZero = s32 (*)();
using FnScriptVmLoadTable = void (*)(const char* path, u32* out_handle, u32 flags);
using FnSoundPlaySE = void (*)(u32 se_id);
using FnCampCecSetupInput = void (*)(u32 arg);
using FnStatusInitEnvironment = void (*)(void* env);
using FnSoundSetSequenceState = void (*)(u32 state);
using FnSoundRequestBgm = void (*)(u32 bgm_id, u32 arg1, u32 fade);
using FnRunWinInit = void (*)();
using FnRunWinOpenDefault = void (*)();
using FnUiInputSetMode = void (*)(u32 mode);
using FnAsdWorkAlloc = void* (*)(u32 align, u32 heap, u32 flags, u32 size, u32 align2, u32 count);
using FnAsdMemoryAllocSmall = void* (*)(u32 size);
using FnAsdHeapInit = void (*)(void* heap, void* buffer, u32 size);
using FnAsdThreadCreate = s32 (*)(
    void* out_result,
    const void* desc,
    void* entry,
    void* arg,
    u32 stack_size,
    u32 prio,
    s32 affinity,
    u32 flags
);
using FnAsdKernelAbortOnFailure = void (*)(s32 result);

constexpr u32 kGlobalCecWorkAddr = 0x0043DAA8u;

constexpr u32 kAsdMemAllocAddr = 0x002C4B84u;
constexpr u32 kAsdMemZeroAddr = 0x002C4B30u;
constexpr u32 kAsdTaskCreateCalcAddr = 0x002C5978u;
constexpr u32 kAsdTaskCreateDrawAddr = 0x002C4C00u;
constexpr u32 kCampCecIsModeOneAddr = 0x0035A238u;
constexpr u32 kCampCecIsModeZeroAddr = 0x0035A1A0u;
constexpr u32 kScriptVmLoadTableAddr = 0x00297704u;
constexpr u32 kSoundPlaySEAddr = 0x002B8B78u;
constexpr u32 kCampCecSetupInputAddr = 0x00257BF0u;
constexpr u32 kStatusInitEnvironmentAddr = 0x002D72C4u;
constexpr u32 kSoundSetSequenceStateAddr = 0x001A7F30u;
constexpr u32 kSoundRequestBgmAddr = 0x002A0640u;
constexpr u32 kRunWinInitAddr = 0x002027DCu;
constexpr u32 kRunWinOpenDefaultAddr = 0x0032FEF4u;
constexpr u32 kUiInputSetModeAddr = 0x0026B7ECu;
constexpr u32 kUiInputSetModeBAddr = 0x002594CCu;
constexpr u32 kAsdWorkAllocAddr = 0x002C34A4u;
constexpr u32 kAsdMemoryAllocSmallAddr = 0x002C23F8u;
constexpr u32 kAsdHeapInitAddr = 0x002BCF34u;
constexpr u32 kAsdThreadCreateAddr = 0x002BCE50u;
constexpr u32 kAsdKernelAbortOnFailureAddr = 0x002C5468u;

constexpr u32 kCampCecCalcAddr = 0x0018B10Cu;
constexpr u32 kCampCecDrawUpAddr = 0x0018AF6Cu;
constexpr u32 kCampCecThreadEntryAddr = 0x001EC5F4u;

constexpr u32 kThreadDescWord1 = 0x003F70E0u;
constexpr u32 kThreadDescWord2 = 0x003F721Cu;
constexpr u32 kThreadDescWord3 = 0x003F71A0u;

} // namespace

extern "C" void h18_001ffaf4_candidate(void) {
    using smt4::camp::CecWork;

    auto** const g_work = reinterpret_cast<CecWork**>(kGlobalCecWorkAddr);
    const auto asd_mem_alloc = reinterpret_cast<FnAsdMemAlloc>(kAsdMemAllocAddr);
    const auto asd_mem_zero = reinterpret_cast<FnAsdMemZero>(kAsdMemZeroAddr);
    const auto create_calc = reinterpret_cast<FnAsdTaskCreateCalc>(kAsdTaskCreateCalcAddr);
    const auto create_draw = reinterpret_cast<FnAsdTaskCreateDraw>(kAsdTaskCreateDrawAddr);
    const auto is_mode_one = reinterpret_cast<FnCampCecIsModeOne>(kCampCecIsModeOneAddr);
    const auto is_mode_zero = reinterpret_cast<FnCampCecIsModeZero>(kCampCecIsModeZeroAddr);
    const auto load_table = reinterpret_cast<FnScriptVmLoadTable>(kScriptVmLoadTableAddr);
    const auto play_se = reinterpret_cast<FnSoundPlaySE>(kSoundPlaySEAddr);
    const auto setup_input = reinterpret_cast<FnCampCecSetupInput>(kCampCecSetupInputAddr);
    const auto init_env = reinterpret_cast<FnStatusInitEnvironment>(kStatusInitEnvironmentAddr);
    const auto set_seq_state = reinterpret_cast<FnSoundSetSequenceState>(kSoundSetSequenceStateAddr);
    const auto request_bgm = reinterpret_cast<FnSoundRequestBgm>(kSoundRequestBgmAddr);
    const auto run_win_init = reinterpret_cast<FnRunWinInit>(kRunWinInitAddr);
    const auto run_win_open_default = reinterpret_cast<FnRunWinOpenDefault>(kRunWinOpenDefaultAddr);
    const auto ui_input_set_mode = reinterpret_cast<FnUiInputSetMode>(kUiInputSetModeAddr);
    const auto ui_input_set_mode_b = reinterpret_cast<FnUiInputSetMode>(kUiInputSetModeBAddr);
    const auto asd_work_alloc = reinterpret_cast<FnAsdWorkAlloc>(kAsdWorkAllocAddr);
    const auto asd_mem_alloc_small = reinterpret_cast<FnAsdMemoryAllocSmall>(kAsdMemoryAllocSmallAddr);
    const auto asd_heap_init = reinterpret_cast<FnAsdHeapInit>(kAsdHeapInitAddr);
    const auto asd_thread_create = reinterpret_cast<FnAsdThreadCreate>(kAsdThreadCreateAddr);
    const auto abort_on_failure = reinterpret_cast<FnAsdKernelAbortOnFailure>(kAsdKernelAbortOnFailureAddr);

    CecWork* work = *g_work;
    if (work == nullptr) {
#ifdef MUTANT_WRONG_ALLOC_SIZE
        work = static_cast<CecWork*>(asd_mem_alloc(0x100u, 0x100u, 0u, 0xD78u, 1u));
#else
        work = static_cast<CecWork*>(asd_mem_alloc(0x100u, 0x100u, 0u, sizeof(CecWork), 1u));
#endif
        *g_work = work;
    }
#ifdef MUTANT_WRONG_ALLOC_SIZE
    asd_mem_zero(work, 0xD78u);
#else
    asd_mem_zero(work, sizeof(CecWork));
#endif

    work->calc_task = create_calc(
        "CampCec Calc",
        1u,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecCalcAddr),
        0u,
        0u
    );
    create_draw(
        "CampCec DrawUpLeft",
        0x7Du,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecDrawUpAddr),
        0u,
        0u,
        work->calc_task
    );
    create_draw(
        "CampCec DrawUpRight",
        0xDBu,
        0u,
        0u,
        reinterpret_cast<void*>(kCampCecDrawUpAddr),
        0u,
        0u,
        work->calc_task
    );

    work->field_d24 = -1;
    work->state_d28 = 0u;
    work->field_d2c = -1;
    work->field_d30 = -1;
    work->field_d34 = 0u;

    work->handlers[0] = 0x002112C4u;
    work->handlers[1] = 0x002EC530u;
    work->handlers[2] = 0x002CCACCu;
    work->handlers[3] = 0x001EBDF0u;
    work->handlers[4] = 0x001DBE2Cu;
    work->handlers[5] = 0x00210FB0u;
    work->handlers[6] = 0x002E1824u;
    work->handlers[7] = 0x001DBDB0u;
    work->handlers[8] = 0x001DC500u;
    work->handlers[9] = 0x00211400u;
    work->handlers[10] = 0x001EBD24u;
    work->handlers[11] = 0x001EBD24u;
    work->handlers[12] = 0x00310658u;
    work->handlers[13] = 0x002ECE08u;
    work->field_44 = 0x00220EACu;

    work->mode = 0u;
    if (is_mode_one() != 0) {
        work->mode = 1u;
    } else if (is_mode_zero() == 0) {
        work->mode = 2u;
    }

    work->flag_d64 = 0u;
    if (work->mode != 0u) {
        load_table("camp/CecMain_scr.bf", &work->script_bf, 0u);
        load_table("camp/CecMain_msg.mbm", &work->msg_mbm, 0u);
#ifdef MUTANT_WRONG_MODE1_STATE
        work->state_d28 = 0x0Cu;
#else
        work->state_d28 = 0x0Du;
#endif
        return;
    }

    play_se(0x03u);
    work->flag_d61 = 0u;
    work->flag_d62 = 1u;
    work->flag_d63 = 0u;
    play_se(0xB9u);
    setup_input(0u);
    init_env(reinterpret_cast<u8*>(*g_work) + 0xA0);
    set_seq_state(0u);
    request_bgm(0x01000062u, 0u, 0x3Cu);
    run_win_init();
    run_win_open_default();
    ui_input_set_mode(2u);
    ui_input_set_mode_b(2u);
    work->flag_d65 = 0u;
    work->field_d68 = 0u;

    work->thread_buffer = asd_work_alloc(0x100u, 0x100u, 0u, 0x1000u, 0x1000u, 1u);
    work->heap = asd_mem_alloc_small(0x18u);
    if (work->heap != nullptr) {
        auto* words = static_cast<u32*>(work->heap);
        words[0] = 0u;
        words[1] = 0u;
        words[2] = 0u;
        words[3] = 0u;
        static_cast<u8*>(work->heap)[0x10] = 0u;
    }
    asd_heap_init(work->heap, work->thread_buffer, 0x1000u);

    struct ThreadDesc {
        u32 a;
        u32 b;
        u32 c;
        u32 d;
    } desc = {
        4u,
        kThreadDescWord1,
        kThreadDescWord2,
        kThreadDescWord3,
    };

    const u32* const heap_words = static_cast<const u32*>(work->heap);
    const u32 stack_size = heap_words[2] + heap_words[3];
    void* thread_arg = work;

#ifdef MUTANT_WRONG_THREAD_AFFINITY
    const s32 result = asd_thread_create(
        &work->thread_result,
        &desc,
        reinterpret_cast<void*>(kCampCecThreadEntryAddr),
        &thread_arg,
        stack_size,
        0x11u,
        -1,
        0u
    );
#else
    const s32 result = asd_thread_create(
        &work->thread_result,
        &desc,
        reinterpret_cast<void*>(kCampCecThreadEntryAddr),
        &thread_arg,
        stack_size,
        0x11u,
        -2,
        0u
    );
#endif

#ifdef MUTANT_WRONG_ABORT_MASK
    if (result < 0) {
        abort_on_failure(result);
    }
#else
    if ((result & 0x7E00000) != 0x600000 && result < 0) {
        abort_on_failure(result);
    }
#endif
}
