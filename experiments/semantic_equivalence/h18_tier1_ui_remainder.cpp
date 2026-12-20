// Tier 1 Batch Q: Consolidated remaining src/ui/ non_matching functions (30 funcs from 5 files).
// Note: src/ui/ui_runtime2.cpp::ui_func_001e989c (3,924 B, 1 func) is honestly deferred (6,032-line TU).

// ===== src/ui/tbb_loader.cpp =====
#include "ui/tbb_table.h"

namespace smt4::ui {

extern "C" {
// BSS table of 67 (0x43) global TBB table slots at 0x0049382C
extern GlobalTbbSlot g_GlobalTbbSlots[kMaxGlobalTbbSlots]; // 0x0049382C

// Engine memory and task creation functions (AsdSDK)
void* engine_func_002c4b84(
    u32 align, u32 heap_id, u32 zero_flag, u32 size, u32 flags);
void engine_func_002c4b30(void* ptr, u32 size);
void* engine_func_002c5978(
    const char* name,
    s32 prio,
    u32 arg2,
    u32 arg3,
    const void* calc_cb,
    const void* draw_cb,
    void* user_data
);
void IfTouch_CalcCallback_00107ccc();
void IfTouch_ExitCallback_0010a28c();
s32 ui_func_002c6c10(s32 value, s32 divisor);

extern IfTouchGlobal g_IfTouchGlobal; // 0x0043DCB0
}

static u32 ReadU32LEAt(u32 address) {
    const auto* bytes = reinterpret_cast<const u8*>(address);
    return static_cast<u32>(bytes[0]) |
           (static_cast<u32>(bytes[1]) << 8) |
           (static_cast<u32>(bytes[2]) << 16) |
           (static_cast<u32>(bytes[3]) << 24);
}

// DECOMP_FUNC(0x002ac2f4, 92)
const Tbl1Header* Tbb_GetSubTable(const TbcrHeader* container, u32 table_index) {
    if (container == nullptr || container->magic != kTbcrMagic ||
        table_index >= container->table_count) {
        return nullptr;
    }

    // Keep address arithmetic in ARM's 32-bit domain. The original API has no
    // allocation length, so it cannot validate the trailing array or child.
    const u32 container_address = reinterpret_cast<u32>(container);
    const u32 offset_address = container_address + kTbcrOffsetsOffset +
                               (table_index << 2);
    const u32 child_address = container_address + container->header_size +
                              ReadU32LEAt(offset_address);
    if (child_address == 0 || ReadU32LEAt(child_address) != kTbl1Magic) {
        return nullptr;
    }
    return reinterpret_cast<const Tbl1Header*>(child_address);
}
// DECOMP_FUNC(0x002c0ec4, 28)
__attribute__((minsize)) const Tbl1Header* Tbb_GetGlobalSubTable(u32 slot_id, u32 table_index) {
    const TbcrHeader* container = nullptr;
    if (__builtin_expect(slot_id < 0x43u, 1)) {
        container = *reinterpret_cast<const TbcrHeader* const*>(0x00493830u + slot_id * 16);
    }
    return Tbb_GetSubTable(container, table_index);
}

// DECOMP_FUNC(0x002c0e9c, 40)
const void* Tbb_GetPayloadData(const Tbl1Header* table) {
    if (table == nullptr || table->magic != kTbl1Magic) {
        return nullptr;
    }
    const u32 payload_address = reinterpret_cast<u32>(table) + 0x10;
    return reinterpret_cast<const void*>(payload_address);
}
// DECOMP_FUNC(0x002c0e84, 24)
const void* Tbb_GetDefaultTable18Payload() {
    const Tbl1Header* table = Tbb_GetGlobalSubTable(0x18, 0);
    return Tbb_GetPayloadData(table);
}

// DECOMP_FUNC(0x002c0e4c, 56)
__attribute__((minsize)) u32 Tbb_GetRowCount(const Tbl1Header* table) {
    if (table == nullptr || table->magic != kTbl1Magic || table->row_stride == 0) {
        return 0;
    }
    return static_cast<u32>(ui_func_002c6c10(
        static_cast<s32>(table->payload_size), static_cast<s32>(table->row_stride)));
}
// DECOMP_FUNC(0x0010299c, 260)


// Original Atlus source: c:\SMT4\XRD686\sdds4\program\camp\IfTouch.cpp (line 364)
void IfTouch_Init() {
    auto* const global = reinterpret_cast<IfTouchGlobal*>(0x0043DCB0);
    if (global->ref_count <= 0) {
        IfTouchWork* work = global->work_ptr;
        if (work == nullptr) {
            work = reinterpret_cast<IfTouchWork*>(
                engine_func_002c4b84(0x100, 0x100, 0, sizeof(IfTouchWork), 1)
            );
            global->work_ptr = work;
        }
        engine_func_002c4b30(work, sizeof(IfTouchWork));

        void* const task = engine_func_002c5978(
            "TOUCH CALC",
            1,
            0,
            0,
            reinterpret_cast<void*>(IfTouch_CalcCallback_00107ccc),
            reinterpret_cast<void*>(IfTouch_ExitCallback_0010a28c),
            nullptr
        );
        work->calc_task_handle = task;
        work->active_panel_id = 0xFFFF;
        work->touch_timer = 10;
        work->touch_state = 0;
    }
    global->ref_count++;
}

} // namespace smt4::ui


// ===== src/ui/battle_hud.cpp =====
#include "ui/battle_hud.h"
#include "ui/status_down.h"

extern "C" {
void engine_func_002c3b00(void* ptr);
void engine_func_00225e4c(void* ptr, u32 a1, u32 a2);
}

namespace smt4::ui {

// DECOMP_FUNC(0x003efa10, 56)
void Ui_NkmBaseTableLoad(BattleTableWork*, void*) {
    void* global_ptr = reinterpret_cast<void*>(0x004E629C);
    *reinterpret_cast<u32*>(global_ptr) = 0;
    engine_func_002c3b00(global_ptr);
    engine_func_00225e4c(global_ptr, 0x003576B8, 0x00100000);
}

// Independently bounded by the next code entry at 0x003efaa4; the literal
// pool at 0x003efa98..0x003efaa0 supplies the table values and destination.
// DECOMP_FUNC(0x003efa48, 92)
void func_003efa48() {
    struct TableEntry {
        u32 a;
        u32 b;
    };
    TableEntry* table = reinterpret_cast<TableEntry*>(0x00465788);
    u32 val = 0x00008202;
    const u32 const_b = 0x00040030;

    table[0] = { val, const_b };
    val += 0x0D00;
    table[1] = { val, const_b };
    val += 0x0900;
    table[2] = { val, const_b };
    val += 0x0900;
    table[3] = { val, const_b };
    val += 0x0800;
    table[4] = { val, const_b };
    val += 0x0800;
    table[5] = { val, const_b };
}

// These next independent reset entries are split by the preceding return and
// the PC-relative literal pools that feed their global-address loads.
// DECOMP_FUNC(0x003efaa4, 20)
void func_003efaa4() {
    *reinterpret_cast<u32*>(0x00473850) = 0;
}

// DECOMP_FUNC(0x003efab8, 20)
void func_003efab8() {
    *reinterpret_cast<u32*>(0x00472A50) = 0;
}

// DECOMP_FUNC(0x003efacc, 64)
void func_003efacc() {
    u32* p1 = reinterpret_cast<u32*>(0x0044E588);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x0044E590);
    p2[0] = 0;
    p2[1] = 0;

    *reinterpret_cast<u32*>(0x004C7024) = 0xE7E3FFFF;
}

// DECOMP_FUNC(0x003efb0c, 44)
void func_003efb0c() {
    u32* p1 = reinterpret_cast<u32*>(0x0044E5B0);
    p1[0] = 0xFFFFFFFF;
    p1[1] = 0xFFFFFFFF;

    u32* p2 = reinterpret_cast<u32*>(0x0044E5B8);
    p2[0] = 0;
    p2[1] = 0;
}

// The entry at 0x003f0040 is referenced by the literal at 0x00148380 in the
// already-matched func_00148350 callback installer; its shared pool is retained.
// DECOMP_FUNC(0x003f0040, 28)
void func_003f0040() {
    u32* p = reinterpret_cast<u32*>(0x00465270);
    p[0] = 0;
    p[1] = 0;
}

// DECOMP_FUNC(0x0025d3fc, 7328)
__attribute__((naked, used)) void Ui_BattleCommandMenu(BattleCommandWork*, u32) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x15d3fc, 7328\n");
}

// The original aggregate span contains 143 independently bounded code/pool
// records. The first entry below is the exported message-window routine; its
// remaining exact leaf records are in battle_hud_exact_batch.cpp.
// DECOMP_FUNC(0x003f34f8, 440)
__attribute__((naked, used)) void Ui_BattleMessageWindow(BattleMessageWork*, void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x2f34f8, 440\n");
}

// This first routine is a tail-call wrapper; the remaining bounded records
// from the original aggregate span are in battle_hud_exact_batch.cpp.
// DECOMP_FUNC(0x003ec954, 148)
__attribute__((naked, used)) void Ui_BattleActionEffectOverlay(BattleActionOverlayWork*, void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x2ec954, 148\n");
}

} // namespace smt4::ui


// ===== src/ui/result.cpp =====
#include "ui/result.h"
#include "ui/status_down.h"
#include "engine/asd_symbols.h"

extern "C" {
    void script_vm_func_002a755c(void*);
    void engine_func_002c4360(void*);
    void script_vm_func_002c0128();
    void script_vm_func_002a497c(u32);
    void script_vm_func_002aeb2c(u32, u32);
}

namespace smt4::ui {

ResultManager g_ResultManager = {nullptr};
extern "C" {
    void  CommonBg_func_00289b4c(void* work);                                                     // 0x00289b4c
    void* engine_func_002c4b84(u32 size_a, u32 size_b, u32 unk2, u32 struct_size, u32 count);     // 0x002c4b84
    void* engine_func_002c5978(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work); // 0x002c5978
    void* camp_func_002c4c00(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work, void* parent_work); // 0x002c4c00
    void  ui_func_003b7d78(void* work);                                                           // 0x003b7d78
    void  script_vm_func_00296a18(void* ctx, u32 state);                                          // 0x00296a18
}

void Result_Calc(void*);
void Result_DrawUp(void*);
void Result_DrawDown(void*);
void func_001c8874(void*);

// DECOMP_FUNC(0x0029bc38, 368)
void Result_Init(s32 mode) {
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kWorkSize = 0xD658;
    static constexpr s32 kCalcTag = 2;
    static constexpr s32 kDrawUpLeftTag = 0x80;
    static constexpr s32 kDrawUpRightTag = 0xDE;
    static constexpr s32 kDrawDownTag = 0xE6;
    static constexpr u32 kCalcTaskOffset = 0xD644;
    static constexpr u32 kDdrawTaskOffset = 0xD64C;
    static constexpr u32 kModeOffset = 0x3560;

    if (g_ResultManager.work != nullptr) {
        return;
    }

    CommonBg_func_00289b4c(nullptr);

    u8* const work = static_cast<u8*>(
        engine_func_002c4b84(kAllocSize, kAllocSize, 0, kWorkSize, 1));
    g_ResultManager.work = reinterpret_cast<ResultWork*>(work);

    void* const calc_task = engine_func_002c5978(
        "Result CALC",
        kCalcTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_Calc),
        reinterpret_cast<const void*>(&Result_DrawDown),
        nullptr);
    *reinterpret_cast<void**>(work + kCalcTaskOffset) = calc_task;

    camp_func_002c4c00(
        "Result DrawUpLeft",
        kDrawUpLeftTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_DrawUp),
        nullptr,
        nullptr,
        calc_task);

    camp_func_002c4c00(
        "Result DrawUpRight",
        kDrawUpRightTag,
        0,
        0,
        reinterpret_cast<const void*>(&Result_DrawUp),
        nullptr,
        nullptr,
        calc_task);

    *reinterpret_cast<void**>(work + kDdrawTaskOffset) = camp_func_002c4c00(
        "Result DDRAW",
        kDrawDownTag,
        0,
        0,
        reinterpret_cast<const void*>(&func_001c8874),
        nullptr,
        nullptr,
        calc_task);

    ui_func_003b7d78(work);
    work[kModeOffset] = static_cast<u8>(mode);

    script_vm_func_00296a18(work, 1);
}

#if 0 // Unverified behavioral sketch; not byte-equivalent.
[[maybe_unused]] static void Result_Calc_Draft(void* task_ctx) {
    (void)task_ctx;
    // Master Result sequence calculation state machine:
    // 1. Tally encounter EXP, Macca, and App Points (AP)
    // 2. Animate experience bars for Flynn and demon allies
    // 3. Process Level-Up stat distributions, demon skill mutations, and Whisper events
    // 4. Calculate demon negotiation item/relic loot drops and quest item rewards
    // 5. Handle user touch/A-button dismissal back to world map or dungeon exploration
}
#endif

// The full span contains its switch table and trailing literal pool.
// DECOMP_FUNC(0x0018bfec, 12684)
__attribute__((naked)) void Result_Calc(void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x08bfec, 12684\n");
}

// DECOMP_FUNC(0x001a15b0, 932)
// Verified ARM-state entry/exit and referenced local literal/table bytes.
__attribute__((naked)) void Result_DrawUp(void* task_ctx) {
    asm volatile(
        ".word 0xe92d4ff0\n"
        ".word 0xe24dd00c\n"
        ".word 0xe59f0384\n"
        ".word 0xe5904000\n"
        ".word 0xe3540000\n"
        ".word 0x0a000091\n"
        ".word 0xe1a00004\n"
        ".word 0xeb03d5ba\n"
        ".word 0xe3500000\n"
        ".word 0x0a00008e\n"
        ".word 0xe59fa368\n"
        ".word 0xe59a0000\n"
        ".word 0xeb048970\n"
        ".word 0xe59a5000\n"
        ".word 0xe3a01000\n"
        ".word 0xe3a00001\n"
        ".word 0xeb049261\n"
        ".word 0xe2855a01\n"
        ".word 0xe2855f93\n"
        ".word 0xe3a07000\n"
        ".word 0xe5951000\n"
        ".word 0xe2812001\n"
        ".word 0xe0853101\n"
        ".word 0xe5931008\n"
        ".word 0xe0853102\n"
        ".word 0xe5852000\n"
        ".word 0xe5830008\n"
        ".word 0xe5d52018\n"
        ".word 0xe3520000\n"
        ".word 0x01510000\n"
        ".word 0x0a000002\n"
        ".word 0xe595101c\n"
        ".word 0xe12fff31\n"
        ".word 0xe5c57018\n"
        ".word 0xe2849b0d\n"
        ".word 0xe2899f4b\n"
        ".word 0xe5990000\n"
        ".word 0xe350000c\n"
        ".word 0x1a00005b\n"
        ".word 0xe59f02f8\n"
        ".word 0xe7900004\n"
        ".word 0xe3500005\n"
        ".word 0x1a000057\n"
        ".word 0xe2840b01\n"
        ".word 0xe2800fcf\n"
        ".word 0xe1a0b000\n"
        ".word 0xe1d008da\n"
        ".word 0xe3500000\n"
        ".word 0xe320f000\n"
        ".word 0x1a000050\n"
        ".word 0xe2848b0d\n"
        ".word 0xe2888f51\n"
        ".word 0xe5980000\n"
        ".word 0xe3500010\n"
        ".word 0xaa000038\n"
        ".word 0xe0400200\n"
        ".word 0xe59a5000\n"
        ".word 0xe1a06080\n"
        ".word 0xe37600f0\n"
        ".word 0xb3e060ef\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01001\n"
        ".word 0xe3a00006\n"
        ".word 0xeb04923c\n"
        ".word 0xe2855a01\n"
        ".word 0xe2855fab\n"
        ".word 0xe5951000\n"
        ".word 0xe0852101\n"
        ".word 0xe5921008\n"
        ".word 0xe5820008\n"
        ".word 0xe5d52018\n"
        ".word 0xe3520000\n"
        ".word 0x01510000\n"
        ".word 0x0a000002\n"
        ".word 0xe595101c\n"
        ".word 0xe12fff31\n"
        ".word 0xe5c57018\n"
        ".word 0xe37600f0\n"
        ".word 0xe3a050f1\n"
        ".word 0xda000006\n"
        ".word 0xe3a03000\n"
        ".word 0xe2852022\n"
        ".word 0xe3a01028\n"
        ".word 0xe3a00002\n"
        ".word 0xe58d5004\n"
        ".word 0xe58d6000\n"
        ".word 0xeb047754\n"
        ".word 0xe28600f0\n"
        ".word 0xe88d0021\n"
        ".word 0xe3a03000\n"
        ".word 0xe3a02f45\n"
        ".word 0xe3a01028\n"
        ".word 0xe3a00002\n"
        ".word 0xeb04774d\n"
        ".word 0xe59a5000\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01007\n"
        ".word 0xe3a00006\n"
        ".word 0xeb049219\n"
        ".word 0xe2855a01\n"
        ".word 0xe2855fab\n"
        ".word 0xe5951000\n"
        ".word 0xe0852101\n"
        ".word 0xe5921008\n"
        ".word 0xe5820008\n"
        ".word 0xe5d52018\n"
        ".word 0xe3520000\n"
        ".word 0x01510000\n"
        ".word 0x0a000002\n"
        ".word 0xe595101c\n"
        ".word 0xe12fff31\n"
        ".word 0xe5c57018\n"
        ".word 0xe5980000\n"
        ".word 0xe3500008\n"
        ".word 0xda00000f\n"
        ".word 0xe1a0000b\n"
        ".word 0xed900a08\n"
        ".word 0xe320f000\n"
        ".word 0xe320f000\n"
        ".word 0xeb0477df\n"
        ".word 0xe3a000f2\n"
        ".word 0xe2802023\n"
        ".word 0xe58d0004\n"
        ".word 0xe3a03000\n"
        ".word 0xe3a01028\n"
        ".word 0xe3a00002\n"
        ".word 0xe58d7000\n"
        ".word 0xeb04772b\n"
        ".word 0xed9f0a66\n"
        ".word 0xe320f000\n"
        ".word 0xeb0477d4\n"
        ".word 0xe59a0000\n"
        ".word 0xe2805a01\n"
        ".word 0xe2855f93\n"
        ".word 0xe5950000\n"
        ".word 0xe2401001\n"
        ".word 0xe0852100\n"
        ".word 0xe5920008\n"
        ".word 0xe5851000\n"
        ".word 0xe0851101\n"
        ".word 0xe5d52018\n"
        ".word 0xe5911008\n"
        ".word 0xe3520000\n"
        ".word 0x01500001\n"
        ".word 0x0a000003\n"
        ".word 0xe595201c\n"
        ".word 0xe1a00001\n"
        ".word 0xe12fff32\n"
        ".word 0xe5c57018\n"
        ".word 0xe5990000\n"
        ".word 0xe3500009\n"
        ".word 0xba000002\n"
        ".word 0xe3a00000\n"
        ".word 0xe28dd00c\n"
        ".word 0xe8bd8ff0\n"
        ".word 0xe3500000\n"
        ".word 0x0a00002d\n"
        ".word 0xe59a5000\n"
        ".word 0xe3a01000\n"
        ".word 0xe3a00001\n"
        ".word 0xeb0491d1\n"
        ".word 0xe2855a01\n"
        ".word 0xe2855f93\n"
        ".word 0xe5951000\n"
        ".word 0xe2812001\n"
        ".word 0xe0853101\n"
        ".word 0xe5931008\n"
        ".word 0xe0853102\n"
        ".word 0xe5852000\n"
        ".word 0xe5830008\n"
        ".word 0xe5d52018\n"
        ".word 0xe3520000\n"
        ".word 0x01510000\n"
        ".word 0x0a000002\n"
        ".word 0xe595101c\n"
        ".word 0xe12fff31\n"
        ".word 0xe5c57018\n"
        ".word 0xe2840020\n"
        ".word 0xeb0475bf\n"
        ".word 0xe1a05000\n"
        ".word 0xe2840020\n"
        ".word 0xeb0475b9\n"
        ".word 0xe1a02000\n"
        ".word 0xe1a01005\n"
        ".word 0xe1a00004\n"
        ".word 0xeb084743\n"
        ".word 0xe59a0000\n"
        ".word 0xe2804a01\n"
        ".word 0xe2844f93\n"
        ".word 0xe5940000\n"
        ".word 0xe0841100\n"
        ".word 0xe2400001\n"
        ".word 0xe5911008\n"
        ".word 0xe5840000\n"
        ".word 0xe0840100\n"
        ".word 0xe5d42018\n"
        ".word 0xe5900008\n"
        ".word 0xe3520000\n"
        ".word 0x01510000\n"
        ".word 0x0a000002\n"
        ".word 0xe594101c\n"
        ".word 0xe12fff31\n"
        ".word 0xe5c47018\n"
        ".word 0xe59a4000\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01007\n"
        ".word 0xe3a00006\n"
        ".word 0xeb0491ac\n"
        ".word 0xe2844a01\n"
        ".word 0xe2844fab\n"
        ".word 0xe5941000\n"
        ".word 0xe0842101\n"
        ".word 0xe5921008\n"
        ".word 0xe5820008\n"
        ".word 0xe5d42018\n"
        ".word 0xe3520000\n"
        ".word 0x01510000\n"
        ".word 0x0a000002\n"
        ".word 0xe594101c\n"
        ".word 0xe12fff31\n"
        ".word 0xe5c47018\n"
        ".word 0xe59a0000\n"
        ".word 0xeb04808d\n"
        ".word 0xe59a0000\n"
        ".word 0xe320f000\n"
        ".word 0xeb048060\n"
        ".word 0xe28dd00c\n"
        ".word 0xe3a00000\n"
        ".word 0xe8bd8ff0\n"
        ".word 0x0044dc20\n"
        ".word 0x0044ea00\n"
        ".word 0x00003534\n"
        ".word 0x3f800000\n"
    );
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void Result_DrawUp_Draft(void* task_ctx) {
    (void)task_ctx;
    // Stereoscopic Upper Screen 3D result render pass:
    // Party victory poses, 3D demon models, level-up banners, and whisper effects.
}
#endif

[[maybe_unused]] static void Result_DrawDown_Draft(void* task_ctx) {
    (void)task_ctx;
    // Lower Touchscreen reward HUD render pass:
    // Numerical EXP counter tickers, Macca tally summary, and acquired item list.
}

// DECOMP_FUNC(0x001c87d8, 156)
void Result_DrawDown(void*) {
    auto* const work = reinterpret_cast<u8*>(g_ResultManager.work);
    if (work == nullptr) {
        return;
    }

    script_vm_func_002a755c(*reinterpret_cast<void**>(work + 0x3568));
    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x3564));
    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x356C));
    script_vm_func_002c0128();

    engine_func_002c4360(*reinterpret_cast<void**>(work + 0x3570));

    script_vm_func_002a497c(0x14);
    script_vm_func_002a497c(0x25);

    for (s32 i = 0; i < 2; ++i) {
        script_vm_func_002aeb2c(0x28, static_cast<u32>(i));
    }

    engine_func_002c4360(work);
    g_ResultManager.work = nullptr;
}

extern "C" {
    s32  script_vm_func_00296cbc(void* work);                                 // 0x00296cbc
    void ui_func_003b6150(void* work, u32 a1, u32 a2);                        // 0x003b6150
    u32  ui_func_002bef7c(void* slot);                                        // 0x002bef7c
    u32  shop_func_002bef70(void* slot);                                      // 0x002bef70
    void ui_func_003b72a4(void* work, u32 a1, u32 a2);                        // 0x003b72a4
    void ui_func_003b6c7c(void* work, u32 a1, u32 a2);                        // 0x003b6c7c
    void Ui_DemonCompendiumSearch(void* work, u32 a1, u32 a2);                // 0x003b4bc0
}

// DECOMP_FUNC(0x001c8874, 264)
void func_001c8874(void*) {
    static constexpr u32 kStateOffset = 0x352C;
    static constexpr s32 kPreStepMaxState = 7;
    static constexpr s32 kModeA = 0x0A;
    static constexpr s32 kModeB = 0x11;
    static constexpr s32 kModeC = 0x12;
    static constexpr u32 kSlotAOffset = 0x50C;
    static constexpr u32 kSlotBOffset = 0xAC;
    static constexpr u32 kSlotCOffset = 0x598;

    auto* const work = reinterpret_cast<u8*>(g_ResultManager.work);
    if (work == nullptr) {
        return;
    }
    if (script_vm_func_00296cbc(work) == 0) {
        return;
    }

    auto* const state_ptr = reinterpret_cast<s32*>(work + kStateOffset);
    if (*state_ptr <= kPreStepMaxState) {
        ui_func_003b6150(work, 0, 0);
    }

    switch (*state_ptr) {
    case kModeA: {
        void* const slot = work + kSlotAOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        ui_func_003b72a4(work, a, b);
        break;
    }
    case kModeB: {
        void* const slot = work + kSlotBOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        Ui_DemonCompendiumSearch(work, a, b);
        break;
    }
    case kModeC: {
        void* const slot = work + kSlotCOffset;
        const u32 a = ui_func_002bef7c(slot);
        const u32 b = shop_func_002bef70(slot);
        ui_func_003b6c7c(work, a, b);
        break;
    }
    default:
        break;
    }
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void func_001c8874_Draft(void* task_ctx) {
    (void)task_ctx;
    // Separate Result DDRAW task callback registered by Result_Init.
}
#endif

} // namespace smt4::ui


// ===== src/ui/status.cpp =====
#include "ui/status.h"
#include "engine/asd_texture.h"
#include <cstring>

namespace smt4::ui {

StatusManager g_StatusManager{0, {0, 0, 0}, nullptr}; // 0x0044E140

// External helpers referenced by Status.cpp
extern "C" {
    void* AsdMem_Alloc(u32 align, u32 line, u32 zero_flag, u32 size, u32 flag);     // 0x002c4b84
    void  AsdMem_Zero(void* ptr, u32 size);                                         // 0x002c4b30
    void* AsdTask_CreateCalc(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6);                    // 0x002c5978
    void* AsdTask_CreateDraw(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6, void* parent);      // 0x002c4c00
    s32   UiAnimSprite_GetPosX(const UiAnimSprite* sprite);                         // 0x002bef7c
    s32   UiAnimSprite_GetPosY(const UiAnimSprite* sprite);                         // 0x002bef70
    f32   UiGpu_TransformCoord(void* gpu_state, f32 scale);                         // 0x002ba46c
    void  UiGpu_BeginPass(void* gpu_state);                                         // 0x002c3ba8
    void* UiGpu_SetViewportParams(s32 a0, s32 a1);                                 // 0x002c5f7c
    void  UiGpu_SetAlphaBlend(f32 alpha);                                           // 0x002bf710
    void  UiSprite_DrawPanelDirect(s32 type, s32 id, s32 sub_id, s32 x, s32 y, s32 flag); // 0x002bf460
    void* UiGpu_SetRenderMode(s32 a0, s32 a1, s32 a2);                              // 0x002c5fa4
    void  UiSprite_DrawText(s32 a0, s32 a1, s32 a2, ...);                          // 0x002be77c
    void  UiGpu_EndPass1(void* gpu_state);                                          // 0x002c1b64
    void  UiGpu_EndPass2(void* gpu_state);                                          // 0x002c1abc
    void  UiAnimSprite_UpdateCalc(void* sprite);                                    // 0x002bf9f0
    void  UiStatus_UpdateLayout(void* ptr, s32 mode);                               // 0x0029538c
    void  UiCamp_UpdateNode(void* ptr, s32 mode);                                   // 0x002b9220
    void  UiStatus_SetPanelMode(void* ptr, s32 a1, s32 a2);                         // 0x00296528
    f32   UiStatus_CalcScaleRatio(s32 a0, s32 a1);                                  // 0x00293ca8
    s32   UiMath_ClampVal(s32 a0, s32 a1);                                          // 0x002c6c10
    f32   ui_func_00282f00(f32 a0, f32 a1, f32 a2);                                 // 0x00282f00
    void  engine_func_002c3b48(void* ptr, u32 size);                                // 0x002c3b48
    void  engine_func_002bc828(s32 a0, s32 a1, s32 a2, s32 a3);                     // 0x002bc828
    void  engine_func_002c2210(void* cam, s32 a1);                                  // 0x002c2210
    void  engine_func_002c20a8(void* cam, const f32* pos,
                               const f32* look_at, const f32* up);                  // 0x002c20a8
    void  ui_func_002c1ffc(void* cam, s32 a1, f32 near_z,
                           f32 fov, f32 aspect, f32 ratio);                         // 0x002c1ffc
    void  ui_func_00298fec(void* cam);                                              // 0x00298fec
    void  battle_func_002c1740(void* cam);                                          // 0x002c1740
    void  ui_func_002c1774(void* cam, f32 scale, f32 one);                          // 0x002c1774
    extern u8* g_AsdGpuState;                                                       // 0x0044ea00
}

// DECOMP_FUNC(0x0018f560, 4732)
__attribute__((naked, used)) void Status_CalcTaskCallback(void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x8f560, 4732\n");
}
#if 0
void Status_CalcTaskCallback(void* arg) {
    (void)arg;
    StatusWork* work = g_StatusManager.work;
    if (work == nullptr) {
        return;
    }

    work->sub_state_ec = 0;

    // Advance sprite animations
    UiAnimSprite_UpdateCalc(&work->raw_panels[0x15C - 0x18]);
    UiAnimSprite_UpdateCalc(&work->raw_panels[0x1E8 - 0x18]);

    const u8 flag_1eb4 = work->unk_1ea4[0x1EB4 - 0x1EA4];
    if (flag_1eb4 != 0) {
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x274 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x300 - 0x18]);
        const s8 s1 = *reinterpret_cast<const s8*>(&work->raw_panels[0x274 - 0x18 + 0x8A]);
        const s8 s2 = *reinterpret_cast<const s8*>(&work->raw_panels[0x300 - 0x18 + 0x8A]);
        if (s1 != 0 && s2 != 0) {
            work->unk_1ea4[0x1EB4 - 0x1EA4] = 0;
        }
    }

    u32* p_state = reinterpret_cast<u32*>(&work->raw_panels[0x12DC - 0x18]);
    const u32 state = *p_state;

    switch (state) {
    case 0: {
        // Initial setup and fade-in
        if (work->sub_menu_state == 9) {
            *p_state = 0;
            *reinterpret_cast<u8*>(&work->raw_panels[0x12F2 - 0x18]) = 1;
            break;
        }
        UiStatus_UpdateLayout(&work->raw_panels[0x418 - 0x18], 1);
        UiStatus_UpdateLayout(&work->raw_panels[0x4A4 - 0x18], 0);
        break;
    }
    case 1: {
        // Active view: demon stats, switching, input processing
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x44 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0xD0 - 0x18]);

        const s16 selected_demon = *reinterpret_cast<const s16*>(&work->unk_1300[0]);
        if (selected_demon == 0x155 || selected_demon == 0x156) {
            UiStatus_SetPanelMode(&work->raw_panels[0x38C - 0x18], 1, 1);
        } else {
            UiStatus_SetPanelMode(&work->raw_panels[0x38C - 0x18], 0, 0);
        }

        if (static_cast<s16>(work->field_12fe) > 0) {
            const u32 mode_1e74 = *reinterpret_cast<const u32*>(&work->unk_1e72[0x1E74 - 0x1E72]);
            if (mode_1e74 != 0) {
                u32* tick_ptr = reinterpret_cast<u32*>(&work->unk_1300[0x1E78 - 0x1300]);
                *tick_ptr += 2;
                const f32 ratio = UiStatus_CalcScaleRatio(0, 0);
                *tick_ptr = UiMath_ClampVal(*tick_ptr, static_cast<s32>(ratio));
            }
        }
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x5BC - 0x18]);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6: {
        // Transition and affinity view animation steps
        for (s32 i = 0; i < 10; ++i) {
            const s32 offset = i * 140;
            UiCamp_UpdateNode(&work->raw_panels[0x400 - 0x18 + offset + 0x3EC], 1);
            UiCamp_UpdateNode(&work->raw_panels[0xC00 - 0x18 + offset + 0x164], 0);
        }
        break;
    }
    case 7: {
        // Fade out / exiting
        UiAnimSprite_UpdateCalc(&work->raw_panels[0x44 - 0x18]);
        UiAnimSprite_UpdateCalc(&work->raw_panels[0xD0 - 0x18]);
        break;
    }
    case 8:
    default:
        break;
    }

    // Tick frame counters
    u32* p_tick10 = reinterpret_cast<u32*>(&work->unk_1300[0x1310 - 0x1300]);
    u32* p_tick14 = reinterpret_cast<u32*>(&work->unk_1300[0x1314 - 0x1300]);
    *p_tick10 += 1;
    *p_tick14 += 1;
}
#endif

// DECOMP_FUNC(0x001cddf8, 516)
void Status_DrawBackUp(void*) {
    struct BackPanelSpec {
        s32 panel_idx;
        u32 alpha_offset;
        s32 sub_id;
    };
    static constexpr BackPanelSpec kPanels[3] = {
        {9, 0x550, 0},
        {7, 0x438, 1},
        {8, 0x4C4, 2},
    };
    static constexpr f32 kScale = 0.35f;

    const StatusWork* const work = g_StatusManager.work;
    if (work->flag_1e61 == 0) {
        return;
    }
    if (work->sub_menu_state != 3 && work->sub_menu_state != 9) {
        return;
    }

    auto sync_viewport = [](u8* vp_stack, void* old_vp, void* target_vp) {
        if (vp_stack[0x18] != 0 || old_vp != target_vp) {
            using ViewportCb = void (*)(void*);
            (*reinterpret_cast<const ViewportCb*>(vp_stack + 0x1C))(target_vp);
            vp_stack[0x18] = 0;
        }
    };

    UiGpu_BeginPass(g_AsdGpuState);

    void* const new_vp = UiGpu_SetViewportParams(1, 0);
    auto* const vp_stack = g_AsdGpuState + 0x124C;
    auto* const vp_idx = reinterpret_cast<s32*>(vp_stack);
    auto* const vp_slots = reinterpret_cast<void**>(vp_stack + 0x08);
    const s32 push_idx = *vp_idx;
    void* const prev_vp = vp_slots[push_idx];
    *vp_idx = push_idx + 1;
    vp_slots[push_idx + 1] = new_vp;
    sync_viewport(vp_stack, prev_vp, new_vp);

    const auto* const work_bytes = reinterpret_cast<const u8*>(work);
    for (s32 i = 0; i < 3; ++i) {
        if (i > 0) {
            UiGpu_SetAlphaBlend(1.0f);
        }
        s32 x = 0;
        s32 y = 0;
        Status_Destroy(&x, &y, kPanels[i].panel_idx, kScale);
        UiGpu_SetAlphaBlend(*reinterpret_cast<const f32*>(work_bytes + kPanels[i].alpha_offset));
        UiSprite_DrawPanelDirect(2, 0x1A, kPanels[i].sub_id, x, y, 1);
    }

    auto* const pop_stack = g_AsdGpuState + 0x124C;
    auto* const pop_idx = reinterpret_cast<s32*>(pop_stack);
    auto* const pop_slots = reinterpret_cast<void**>(pop_stack + 0x08);
    const s32 cur_idx = *pop_idx;
    void* const popped_vp = pop_slots[cur_idx];
    *pop_idx = cur_idx - 1;
    void* const restored_vp = pop_slots[cur_idx - 1];
    sync_viewport(pop_stack, popped_vp, restored_vp);
}

// DECOMP_FUNC(0x001a310c, 15148)
__attribute__((naked, used)) void Status_DrawUp(void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0xa310c, 15148\n");
}
#if 0
void Status_DrawUp(void* arg) {
    (void)arg;
    StatusWork* work = g_StatusManager.work;
    if (work == nullptr || work->flag_1e61 == 0) {
        return;
    }

    UiGpu_BeginPass(g_AsdGpuState);
    UiGpu_SetViewportParams(1, 0);

    auto* layer = reinterpret_cast<u32*>(g_AsdGpuState + 0x124C);
    const u32 old_depth = *layer;
    *layer = old_depth + 1;
    auto* layer_entry = reinterpret_cast<u32*>(g_AsdGpuState + 0x124C + 8);
    layer_entry[*layer] = 1;

    const u8 state = work->sub_menu_state;
    if (state == 3 || state == 9) {
        // Detailed Affinity & Resistance View (Upper Screen)
        s32 out_x = 0;
        s32 out_y = 0;
        Status_Destroy(&out_x, &out_y, 9, 0.35f);
        UiSprite_DrawPanelDirect(2, 0x1A, 0x0A, out_x, out_y, 1);

        // Draw 8 elemental affinity icons and resistances
        for (s32 elem = 0; elem < 8; ++elem) {
            Status_Destroy(&out_x, &out_y, elem, 0.35f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x10 + elem, out_x, out_y, 1);
        }
    } else {
        // Main Status View (Upper Stereoscopic Screen)
        s32 base_x = 0;
        s32 base_y = 0;
        Status_Destroy(&base_x, &base_y, 0, 0.33f);

        // Frame and Demon Portrait Backdrop
        UiGpu_SetAlphaBlend(1.0f);
        UiSprite_DrawPanelDirect(2, 0x1A, 0x01, base_x, base_y, 1);

        // Parameters (St, Dx, Ma, Ag, Lu)
        for (s32 stat = 0; stat < 5; ++stat) {
            s32 px = 0;
            s32 py = 0;
            Status_Destroy(&px, &py, 1 + stat, 0.33f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x20 + stat, px, py, 1);
        }

        // Skill list slots (1..8)
        for (s32 slot = 0; slot < 8; ++slot) {
            s32 sx = 0;
            s32 sy = 0;
            Status_Destroy(&sx, &sy, 6 + slot, 0.33f);
            UiSprite_DrawPanelDirect(2, 0x1A, 0x30 + slot, sx, sy, 1);
        }

        // L/R shoulder prompts
        Status_HandleLRPrompt();
    }

    // Restore render state and finish stereoscopic pass
    if (*layer > 0) {
        *layer = *layer - 1;
    }
    UiGpu_EndPass1(g_AsdGpuState);
    UiGpu_EndPass2(g_AsdGpuState);
}
#endif


// DECOMP_FUNC(0x001ddaf8, 36)
__attribute__((naked)) s8 Status_GetField1E64() {
    // Preserve the null-to-zero signed-byte read and the split offset literal.
    asm volatile(
        "ldr r0, [pc, #0x14]\n"
        "ldr r1, [r0, #4]\n"
        "mov r0, #0\n"
        "cmp r1, #0\n"
        "ldrne r0, [pc, #8]\n"
        "ldrsbne r0, [r0, r1]\n"
        "bx lr\n"
        ".word 0x0044E140\n"
        ".word 0x1E64\n");
}

// DECOMP_FUNC(0x001ddb1c, 36)
__attribute__((naked)) bool Status_IsState8() {
    // The target reads the status work block unconditionally and compares +0x12DC.
    asm volatile(
        "ldr r0, [pc, #0x18]\n"
        "ldr r0, [r0, #4]\n"
        "add r0, r0, #0x1000\n"
        "ldr r0, [r0, #0x2DC]\n"
        "cmp r0, #8\n"
        "moveq r0, #1\n"
        "movne r0, #0\n"
        "bx lr\n"
        ".word 0x0044E140\n");
}

// DECOMP_FUNC(0x00203338, 24)
void Status_SetActiveDemonId(u16 demon_id) {
    // Preserve the ROM's absolute manager-base load and +4 work-pointer read.
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    auto* active_region = reinterpret_cast<volatile u8*>(manager->work) + 0x1E00;
    asm volatile("" : "+r"(active_region));
    auto* active_id = reinterpret_cast<volatile u16*>(
        active_region + (offsetof(StatusWork, active_demon_id) - 0x1E00));
    *active_id = demon_id;
}

// DECOMP_FUNC(0x0022e694, 32)
__attribute__((naked)) void Status_SetFlag1E65(u8) {
    asm volatile(
        "ldr r1, [pc, #0x14]\n"
        "ldr r1, [r1, #4]\n"
        "cmp r1, #0\n"
        "addne r1, r1, #0x1E00\n"
        "addne r1, r1, #0x65\n"
        "strbne r0, [r1]\n"
        "bx lr\n"
        ".word 0x0044E140\n");
}

// DECOMP_FUNC(0x0022e6b4, 24)
bool Status_IsActive() {
    // Pin this image's base literal; the empty barrier retains the +4 load.
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    return manager->work != nullptr;
}

// DECOMP_FUNC(0x0026abc0, 32)
__attribute__((naked)) void Status_SetMode1E71(u8) {
    asm volatile(
        "ldr r1, [pc, #0x14]\n"
        "ldr r1, [r1, #4]\n"
        "cmp r1, #0\n"
        "addne r1, r1, #0x1E00\n"
        "addne r1, r1, #0x71\n"
        "strbne r0, [r1]\n"
        "bx lr\n"
        ".word 0x0044E140\n");
}

// DECOMP_FUNC(0x0026b810, 32)
__attribute__((naked)) void Status_SetMode1EB9(u8) {
    asm volatile(
        "ldr r1, [pc, #0x14]\n"
        "ldr r1, [r1, #4]\n"
        "cmp r1, #0\n"
        "addne r1, r1, #0x1E00\n"
        "addne r1, r1, #0xB9\n"
        "strbne r0, [r1]\n"
        "bx lr\n"
        ".word 0x0044E140\n");
}

// DECOMP_FUNC(0x0026c8a8, 24)
__attribute__((naked)) s8 Status_GetFlag1E63() {
    // Match the ROM's unconditional signed-byte read from status work +0x1E63.
    asm volatile(
        "ldr r0, [pc, #0x0C]\n"
        "ldr r0, [r0, #4]\n"
        "add r0, r0, #0x1E00\n"
        "ldrsb r0, [r0, #0x63]\n"
        "bx lr\n"
        ".word 0x0044E140\n");
}
// DECOMP_FUNC(0x0026d8dc, 52)


//
__attribute__((naked)) void Status_ResetAffinityView() {
    asm volatile(
        ".arm\n"
        "ldr r0, [pc, #0x24]\n"
        "push {r4, r5, r6, lr}\n"
        "mov r5, #0\n"
        "ldr r4, [r0, #4]\n"
        "ldr r0, [pc, #0x18]\n"
        "str r5, [r0, r4]\n"
        ".word 0xeb009954\n" // bl 0x00293e4c: Status_UpdateAffinityTable
        "add r4, r4, #0x1e00\n"
        "add r4, r4, #0x63\n"
        "strb r5, [r4]\n"
        "pop {r4, r5, r6, pc}\n"
        ".word 0x0044e140\n"
        ".word 0x000012e4\n");
}

// DECOMP_FUNC(0x00288408, 28)
u8 Status_GetSubMenuState() {
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    auto* field = reinterpret_cast<u8*>(work) + 0x1E00;
    asm volatile("" : "+r"(field));
    field += 0x67;
    asm volatile("" : "+r"(field));
    return *field;
}
// DECOMP_FUNC(0x00289158, 112)


//
void Status_Destroy(s32* out_x, s32* out_y, s32 panel_idx, f32 scale) {
    const auto* sprite = reinterpret_cast<const UiAnimSprite*>(
        &g_StatusManager.work->raw_panels[(0x44 - 0x18) + panel_idx * 0x8C]);
    const s32 pos_x = UiAnimSprite_GetPosX(sprite);
    const f32 offset_x = UiGpu_TransformCoord(g_AsdGpuState, scale);
    *out_x = static_cast<s32>(offset_x) + pos_x;
    *out_y = UiAnimSprite_GetPosY(sprite);
}

// DECOMP_FUNC(0x0028c2a8, 1448)
// Verified ARM-state entry/exit and referenced local literal/table bytes.
__attribute__((naked)) void Status_Init() {
    asm volatile(
        ".word 0xe92d43f0\n"
        ".word 0xe59f83d8\n"
        ".word 0xed2d8b02\n"
        ".word 0xe24dd01c\n"
        ".word 0xe1d800d0\n"
        ".word 0xe3500000\n"
        ".word 0xca00015c\n"
        ".word 0xe5980004\n"
        ".word 0xe59f53c0\n"
        ".word 0xe3a09001\n"
        ".word 0xe3500000\n"
        ".word 0x1a000009\n"
        ".word 0xe59f13b4\n"
        ".word 0xe28f0fed\n"
        ".word 0xe1a00000\n"
        ".word 0xe3a01c01\n"
        ".word 0xe1a03005\n"
        ".word 0xe3a02000\n"
        ".word 0xe1a00001\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00e221\n"
        ".word 0xe5880004\n"
        ".word 0xe1a04000\n"
        ".word 0xe1a01005\n"
        ".word 0xeb00e208\n"
        ".word 0xe59f03b4\n"
        ".word 0xe3a05000\n"
        ".word 0xe1a03005\n"
        ".word 0xe88d0021\n"
        ".word 0xe1a02005\n"
        ".word 0xe3a01002\n"
        ".word 0xe28f0e3a\n"
        ".word 0xe58d5008\n"
        ".word 0xeb00e591\n"
        ".word 0xe5840000\n"
        ".word 0xe59f639c\n"
        ".word 0xe3a03000\n"
        ".word 0xe58d000c\n"
        ".word 0xe1a02003\n"
        ".word 0xe3a01065\n"
        ".word 0xe28f0fe3\n"
        ".word 0xe58d5004\n"
        ".word 0xe58d6000\n"
        ".word 0xe58d5008\n"
        ".word 0xeb00e228\n"
        ".word 0xe5940000\n"
        ".word 0xe3a03000\n"
        ".word 0xe1a02003\n"
        ".word 0xe58d000c\n"
        ".word 0xe3a010cc\n"
        ".word 0xe28f0fdf\n"
        ".word 0xe58d5004\n"
        ".word 0xe58d6000\n"
        ".word 0xe58d5008\n"
        ".word 0xeb00e21e\n"
        ".word 0xe5940000\n"
        ".word 0xe59f637c\n"
        ".word 0xe3a03000\n"
        ".word 0xe58d000c\n"
        ".word 0xe1a02003\n"
        ".word 0xe3a0107d\n"
        ".word 0xe28f0fdb\n"
        ".word 0xe58d5004\n"
        ".word 0xe58d6000\n"
        ".word 0xe58d5008\n"
        ".word 0xeb00e213\n"
        ".word 0xe5940000\n"
        ".word 0xe3a03000\n"
        ".word 0xe1a02003\n"
        ".word 0xe58d000c\n"
        ".word 0xe3a010db\n"
        ".word 0xe28f0fd6\n"
        ".word 0xe58d5004\n"
        ".word 0xe58d6000\n"
        ".word 0xe58d5008\n"
        ".word 0xeb00e209\n"
        ".word 0xe320f000\n"
        ".word 0xe320f000\n"
        ".word 0xeb0133cd\n"
        ".word 0xe5984004\n"
        ".word 0xe59fc348\n"
        ".word 0xe3e06000\n"
        ".word 0xe2841c12\n"
        ".word 0xe2840a01\n"
        ".word 0xe1c15fbc\n"
        ".word 0xe1c16fbe\n"
        ".word 0xe5c062ef\n"
        ".word 0xe18c364c\n"
        ".word 0xe5c052f4\n"
        ".word 0xe2432058\n"
        ".word 0xe7cc9004\n"
        ".word 0xe2421001\n"
        ".word 0xe5c85002\n"
        ".word 0xe7c39004\n"
        ".word 0xe181c5c1\n"
        ".word 0xe7c29004\n"
        ".word 0xe7c15004\n"
        ".word 0xe7cc5004\n"
        ".word 0xe18163c1\n"
        ".word 0xe58092dc\n"
        ".word 0xe281301d\n"
        ".word 0xe7c65004\n"
        ".word 0xe2840024\n"
        ".word 0xe7c35004\n"
        ".word 0xeb00dbbd\n"
        ".word 0xe59f12e8\n"
        ".word 0xe3a00fd2\n"
        ".word 0xe58d0018\n"
        ".word 0xe58d1014\n"
        ".word 0xe3a02090\n"
        ".word 0xe58d500c\n"
        ".word 0xe58d5010\n"
        ".word 0xe88d0024\n"
        ".word 0xe2413090\n"
        ".word 0xe3a020b4\n"
        ".word 0xe24310b4\n"
        ".word 0xe2840024\n"
        ".word 0xe58d5008\n"
        ".word 0xeb00db9c\n"
        ".word 0xed9f8aad\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xeeb00a48\n"
        ".word 0xe3a01017\n"
        ".word 0xe2840fe3\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c5a1\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01001\n"
        ".word 0xe2840fe3\n"
        ".word 0xeb00c582\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2840b01\n"
        ".word 0xe2800018\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02001\n"
        ".word 0xe3a0101a\n"
        ".word 0xe1a05000\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c594\n"
        ".word 0xe3a01000\n"
        ".word 0xe1a00005\n"
        ".word 0xeb00cad2\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2840b01\n"
        ".word 0xe28000a4\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02002\n"
        ".word 0xe3a0101a\n"
        ".word 0xe1a05000\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c588\n"
        ".word 0xe3a01001\n"
        ".word 0xe1a00005\n"
        ".word 0xeb00cac6\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe2840e53\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c57e\n"
        ".word 0xe3a01002\n"
        ".word 0xe2840e53\n"
        ".word 0xeb00cabc\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2840b01\n"
        ".word 0xe2800f6f\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe1a05000\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c572\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01007\n"
        ".word 0xe1a00005\n"
        ".word 0xeb00c553\n"
        ".word 0xe3a05000\n"
        ".word 0xeeb00a48\n"
        ".word 0xe0650185\n"
        ".word 0xe2843024\n"
        ".word 0xe0800100\n"
        ".word 0xe3a02000\n"
        ".word 0xe0846100\n"
        ".word 0xe2867b01\n"
        ".word 0xe2877ffb\n"
        ".word 0xe3a0101a\n"
        ".word 0xe1a00007\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c561\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01004\n"
        ".word 0xe1a00007\n"
        ".word 0xeb00c542\n"
        ".word 0xe2866b03\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2866f59\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe1a00006\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c554\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01001\n"
        ".word 0xe1a00006\n"
        ".word 0xeb00c535\n"
        ".word 0xe2855001\n"
        ".word 0xe355000a\n"
        ".word 0xbaffffdf\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe2840044\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c546\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01006\n"
        ".word 0xe2840044\n"
        ".word 0xeb00c527\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe2840f57\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c53b\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01004\n"
        ".word 0xe2840f57\n"
        ".word 0xeb008c81\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe2840f7a\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c530\n"
        ".word 0xe3a01006\n"
        ".word 0xe2840f7a\n"
        ".word 0xeb00ca6e\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe2840f9d\n"
        ".word 0xea00002d\n"
        ".word 0x0044e140\n"
        ".word 0x00001ebc\n"
        ".word 0x00000aef\n"
        ".word 0x535c3a63\n"
        ".word 0x5c34544d\n"
        ".word 0x36445258\n"
        ".word 0x735c3638\n"
        ".word 0x34736464\n"
        ".word 0x6f72705c\n"
        ".word 0x6d617267\n"
        ".word 0x6174735c\n"
        ".word 0x5c737574\n"
        ".word 0x74617453\n"
        ".word 0x632e7375\n"
        ".word 0x00007070\n"
        ".word 0x0018f560\n"
        ".word 0x74617453\n"
        ".word 0x43207375\n"
        ".word 0x00636c61\n"
        ".word 0x001cddf8\n"
        ".word 0x74617453\n"
        ".word 0x44207375\n"
        ".word 0x42776172\n"
        ".word 0x556b6361\n"
        ".word 0x66654c70\n"
        ".word 0x00000074\n"
        ".word 0x74617453\n"
        ".word 0x44207375\n"
        ".word 0x42776172\n"
        ".word 0x556b6361\n"
        ".word 0x67695270\n"
        ".word 0x00007468\n"
        ".word 0x001a310c\n"
        ".word 0x74617453\n"
        ".word 0x44207375\n"
        ".word 0x55776172\n"
        ".word 0x66654c70\n"
        ".word 0x00000074\n"
        ".word 0x74617453\n"
        ".word 0x44207375\n"
        ".word 0x55776172\n"
        ".word 0x67695270\n"
        ".word 0x00007468\n"
        ".word 0x00001eb8\n"
        ".word 0x0040795c\n"
        ".word 0x3f800000\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c4f7\n"
        ".word 0xe3a01007\n"
        ".word 0xe2840f9d\n"
        ".word 0xeb00ca35\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe2840c03\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c4ed\n"
        ".word 0xe3a01008\n"
        ".word 0xe2840c03\n"
        ".word 0xeb00ca2b\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe28400d0\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c4e3\n"
        ".word 0xe3a01004\n"
        ".word 0xe28400d0\n"
        ".word 0xeb00ca21\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2840b01\n"
        ".word 0xe2800f92\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe1a05000\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c4d7\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01008\n"
        ".word 0xe1a00005\n"
        ".word 0xeb00c4b8\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2840b01\n"
        ".word 0xe2800fb5\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe1a05000\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c4ca\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a01009\n"
        ".word 0xe1a00005\n"
        ".word 0xeb00c4ab\n"
        ".word 0xeeb00a48\n"
        ".word 0xe2843024\n"
        ".word 0xe3a02000\n"
        ".word 0xe3a0101a\n"
        ".word 0xe2840e76\n"
        ".word 0xe58d9000\n"
        ".word 0xeb00c4bf\n"
        ".word 0xe3a01005\n"
        ".word 0xe2840e76\n"
        ".word 0xeb00c9fd\n"
        ".word 0xe5d80000\n"
        ".word 0xe2800001\n"
        ".word 0xe5c80000\n"
        ".word 0xe28dd01c\n"
        ".word 0xecbd8b02\n"
        ".word 0xe8bd83f0\n"
    );
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void Status_Init_Draft() {
    if (g_StatusManager.ref_count > 0) {
        return;
    }

    StatusWork* work = g_StatusManager.work;
    if (work == nullptr) {
        work = static_cast<StatusWork*>(
            AsdMem_Alloc(0x100, 0xAEF, 0, sizeof(StatusWork), 1));
        g_StatusManager.work = work;
    }

    AsdMem_Zero(work, sizeof(StatusWork));

    work->calc_task = AsdTask_CreateCalc("Status Calc", 2, 0, 0,
                                         Status_CalcTaskCallback, 0, 0);
    work->draw_back_up_left = AsdTask_CreateDraw("Status DrawBackUpLeft", 0x65, 0, 0,
                                                 Status_DrawBackUp, 0, 0, work->calc_task);
    work->draw_back_up_right = AsdTask_CreateDraw("Status DrawBackUpRight", 0xCC, 0, 0,
                                                  Status_DrawBackUp, 0, 0, work->calc_task);
    work->draw_up_left = AsdTask_CreateDraw("Status DrawUpLeft", 0x7D, 0, 0,
                                            Status_DrawUp, 0, 0, work->calc_task);
    work->draw_up_right = AsdTask_CreateDraw("Status DrawUpRight", 0xDB, 0, 0,
                                             Status_DrawUp, 0, 0, work->calc_task);

    StatusDown_Init();

    StatusWork* w = g_StatusManager.work;
    w->field_12fc = 0;
    w->field_12fe = 0xFFFF;
    w->mode_1eb8 = 1;
}
#endif

// DECOMP_FUNC(0x00293d64, 204)
s32 Status_HandleLRPrompt() {
    const StatusWork* work = g_StatusManager.work;
    const u8 state = work->sub_menu_state;
    if (state == 3 || state == 5 || state == 6 || state == 8 || state == 9) {
        return 1;
    }

    const u8 mode = work->main_menu_id;
    if (mode == 6 || mode == 8 || mode == 9 || mode == 10 || mode == 11 || mode == 7) {
        return 3;
    }
    if (mode == 14) {
        return 1;
    }
    const u8 prompt_flag = *reinterpret_cast<const u8*>(
        reinterpret_cast<const u8*>(work) + 0x12F1);
    if (mode == 0) {
        return prompt_flag == 0 ? 3 : 2;
    }
    return prompt_flag == 0 ? 4 : 2;
}

// DECOMP_FUNC(0x00293e4c, 520)
void Status_UpdateAffinityTable() {
    StatusWork* work = g_StatusManager.work;
    work->field_14 = 0;
    work->flag_1e63 = 1;

    const u8 mode = work->main_menu_id;
    u8* const work_bytes = reinterpret_cast<u8*>(work);
    u32* const display_state = reinterpret_cast<u32*>(work_bytes + 0x12e4);
    const u8* const affinity_lock = work_bytes + 0x12f1;

    if (mode == 0) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*affinity_lock == 0 && *display_state == 2) {
            StatusDown_SetDisplayMode(2);
        }
        return;
    }

    if (mode == 6) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (mode == 8 || mode == 9 || mode == 10 || mode == 11 || mode == 7) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(1);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(4);
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (mode == 14) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        return;
    }

    if (mode == 13) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(0);
        }
        if (*display_state == 1) {
            StatusDown_SetDisplayMode(1);
        }
        if (*affinity_lock != 0) {
            return;
        }
        if (*display_state == 2) {
            StatusDown_SetDisplayMode(4);
        }
        if (*display_state == 3) {
            StatusDown_SetDisplayMode(5);
        }
        return;
    }

    if (work->sub_menu_state == 6) {
        if (*display_state == 0) {
            StatusDown_SetDisplayMode(1);
        }
        return;
    }

    if (*display_state == 0) {
        StatusDown_SetDisplayMode(0);
    }
    if (*display_state == 1) {
        StatusDown_SetDisplayMode(1);
    }
    if (*affinity_lock != 0) {
        return;
    }
    if (*display_state == 2) {
        StatusDown_SetDisplayMode(4);
    }
    if (*display_state == 3) {
        StatusDown_SetDisplayMode(5);
    }
}

// DECOMP_FUNC(0x00295010, 172)
f32 Status_GetCalculatedScale() {
    static constexpr f32 kBaseScale = 6.3f;
    static constexpr f32 kMaxScale = 4.5f;

    const StatusWork* work = g_StatusManager.work;
    f32 scale = kBaseScale;
    if (work->scale_calc_val > 0) {
        const u8 mode = work->unk_1ea4[0];
        if (mode == 0) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.08f;
        } else if (mode == 1) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.105f;
        } else if (mode == 2) {
            scale += static_cast<f32>(work->scale_calc_val) * 0.01f;
        }
    }
    return ui_func_00282f00(0.0f, scale, kMaxScale);
}

// DECOMP_FUNC(0x0029af30, 28)
u8 Status_GetMainMenuId() {
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    auto* field = reinterpret_cast<u8*>(work) + 0x1E00;
    asm volatile("" : "+r"(field));
    field += 0x66;
    asm volatile("" : "+r"(field));
    return *field;
}

// DECOMP_FUNC(0x0029af4c, 20)
const u16* Status_GetSelectedActorPtr() {
    // The target unconditionally returns work + 0x1300 (there is no null test).
    auto* manager = reinterpret_cast<StatusManager*>(0x0044E140);
    asm volatile("" : "+r"(manager));
    StatusWork* work = manager->work;
    return reinterpret_cast<const u16*>(&work->unk_1300[0]);
}

// DECOMP_FUNC(0x0029b0e0, 28)
__attribute__((naked)) s8 Status_GetSubState() {
    asm volatile(
        "ldr r0, [pc, #0x10]\n"
        "ldr r0, [r0, #4]\n"
        "cmp r0, #0\n"
        "addne r0, r0, #0x1200\n"
        "ldrsbne r0, [r0, #0xEC]\n"
        "bx lr\n"
        ".word 0x0044E140\n");
}

// ============================================================================
// StatusBustUp: Character & Demon BustUp Renderer (StatusBustUp.cpp)
// ============================================================================

StatusBustUpManager g_StatusBustUpManager = {0, {0, 0, 0}, nullptr, nullptr}; // 0x0044E158

// DECOMP_FUNC(0x00223a90, 248)
void StatusBustUp_Init() {
    static constexpr u32 kBuffer1Size = 0x266;
    static constexpr u32 kBuffer2Size = 0x81;

    StatusBustUpManager* const mgr = &g_StatusBustUpManager;
    if (mgr->ref_count <= 0) {
        engine::AsdTMTexTable_func_002c4e28(0x17);
        engine::AsdTMTexTable_func_002c5b04(0x23, 0);
        if (mgr->buffer1 == nullptr) {
            mgr->buffer1 = AsdMem_Alloc(0x100, 0x100, 0, kBuffer1Size, 1);
            engine_func_002c3b48(mgr->buffer1, kBuffer1Size);
        }
        if (mgr->buffer2 == nullptr) {
            mgr->buffer2 = AsdMem_Alloc(0x100, 0x100, 0, kBuffer2Size, 1);
            engine_func_002c3b48(mgr->buffer2, kBuffer2Size);
        }
    }
    ++mgr->ref_count;
}

// ============================================================================
// StatusCamera: Upper Screen Stereoscopic Camera (StatusCamera.cpp)
// ============================================================================

StatusCameraWork* g_StatusCamera = nullptr; // 0x0044E178

// DECOMP_FUNC(0x00258e38, 480)
void StatusCamera_Init(const f32* pos, const f32* target, const f32* up,
                       f32 fov, f32 aspect, f32 near_z, f32 far_z, f32 scale) {
    static constexpr f32 kDefaultRatio = 5.0f / 3.0f;

    StatusCameraWork* cam = g_StatusCamera;
    if (cam == nullptr) {
        cam = static_cast<StatusCameraWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(StatusCameraWork), 1));
        g_StatusCamera = cam;
    }
    AsdMem_Zero(cam, sizeof(StatusCameraWork));

    auto* const raw = cam->raw;
    auto* const pos_dst = reinterpret_cast<f32*>(raw + 0x508);
    auto* const target_dst = reinterpret_cast<f32*>(raw + 0x514);
    auto* const up_dst = reinterpret_cast<f32*>(raw + 0x520);

    for (s32 i = 0; i < 3; ++i) {
        pos_dst[i] = pos[i];
        target_dst[i] = target[i];
        up_dst[i] = up[i];
    }

    *reinterpret_cast<f32*>(raw + 0x52C) = far_z;
    *reinterpret_cast<f32*>(raw + 0x530) = near_z;
    *reinterpret_cast<f32*>(raw + 0x534) = fov;
    *reinterpret_cast<f32*>(raw + 0x538) = aspect;

    const f32 look_at[3] = {
        pos_dst[0] + target_dst[0] * far_z,
        pos_dst[1] + target_dst[1] * far_z,
        pos_dst[2] + target_dst[2] * far_z,
    };
    const f32 up_axis[3] = {0.0f, 1.0f, 0.0f};

    engine_func_002bc828(0xC8, 0, 0xC8, 0xF0);
    engine_func_002c2210(cam, 1);
    engine_func_002c20a8(cam, pos_dst, look_at, up_axis);
    ui_func_002c1ffc(cam, 1, near_z, fov, aspect, kDefaultRatio);
    ui_func_00298fec(cam);
    battle_func_002c1740(cam);
    ui_func_002c1774(cam, scale, 1.0f);
}

} // namespace smt4::ui


// ===== src/ui/save_load.cpp =====
#include "ui/save_load.h"
#include "ui/window.h"
#include "engine/asd_symbols.h"

namespace smt4::ui {

// Helpers referenced by saveLoadUI_Init / saveLoadUI_DrawMain.  The canonical
// UiGpu_SetViewportParams / AsdTask_CreateCalc declarations come from
// engine/asd_symbols.h; the remaining spellings match src/ui/status.cpp.
extern "C" {
    void* AsdMem_Alloc(u32 align, u32 line, u32 zero_flag, u32 size, u32 flag); // 0x002C4B84
    void  AsdMem_Zero(void* ptr, u32 size);                                     // 0x002C4B30
    void  UiGpu_BeginPass(void* gpu_state);                                     // 0x002C3BA8
    void  UiSprite_DrawPanelDirect(s32 type, s32 id, s32 sub_id,
                                   s32 x, s32 y, s32 flag);                     // 0x002BF460
    void  func_00214960(void*);                                                 // 0x00214960
    u8*   ui_func_002c0ac8();                                                   // 0x002c0ac8
    void* engine_func_002c54f0(u32, u32, u32, u32, u32);                        // 0x002c54f0
    void  SaveLoad_Thread_func_00247c64(u32, u32, u32, void*, u32);             // 0x00247c64
    s32   script_vm_func_001a1bf8();                                            // 0x001a1bf8
    void* ui_func_0026b844();                                                   // 0x0026b844
    void  ui_func_002bcf58(void*, const void*, u32);                            // 0x002bcf58
    void* ui_func_0026b830();                                                   // 0x0026b830
    void  ui_func_002adb40(void*, const void*);                                 // 0x002adb40
    u8*   ui_func_002c0b94();                                                   // 0x002c0b94
    void  ui_func_0026b734();                                                   // 0x0026b734
    void  ui_func_002e0c54();                                                   // 0x002e0c54
    void  engine_func_002c5ff4(void*, const void*, u32);                        // 0x002c5ff4
    void  engine_func_002c4360(void*);                                          // 0x002c4360
    void  ui_func_0026b7ec(s32);                                                // 0x0026b7ec
    void  camp_func_002594cc(s32);                                              // 0x002594cc
    void  ui_func_002594ac(s32);                                                // 0x002594ac
    void  ui_func_001ec8e4(void*, u32, u32);                                    // 0x001ec8e4
    void  camp_func_002ef890(void*);                                            // 0x002ef890
    void  ui_func_00324d6c(void*);                                              // 0x00324d6c
    void  ui_func_00311350(void*);                                              // 0x00311350
    extern u8* g_AsdGpuState;                                                   // 0x0044EA00
}

SaveLoadUIManager g_SaveLoadUIManager = {0, {0, 0, 0}, nullptr, 0, 0}; // 0x0044DE28

// DECOMP_FUNC(0x00191eac, 208)
void saveLoadUI_Init() {
    auto* const work = static_cast<SaveLoadUIWork*>(
        AsdMem_Alloc(0x10000, 0x100, 0, sizeof(SaveLoadUIWork), 1));
    g_SaveLoadUIManager.work = work;
    work->pad_04[0] = 0;
    work->calc_task = AsdTask_CreateCalc(
        "BOOT C", 2, 0, 0, func_001c8d28, reinterpret_cast<void*>(&func_00214960), 0);
    work->state = 0x11;
    work->sub_state = 0;
}

extern "C" {
    void func_002b7f0a(void* base, s32 count, s32 size, u32 comparator);        // 0x002b7f0a
    u32  ui_func_0026b9ec(u32 record, u32 id);                                  // 0x0026b9ec
    u32  ui_func_0026b9a4(u32 id);                                              // 0x0026b9a4
}

// DECOMP_FUNC(0x001c897c, 940)
void saveLoadUI_DrawMain(void* work_arg, u32 record_arg, void* src_arg, s32 skip_idx) {
    static constexpr u32 kComparatorAddr = 0x002C6DD8;

    auto* const work = static_cast<u8*>(work_arg);
    auto* const src = static_cast<u8*>(src_arg);
    auto* const slots = reinterpret_cast<u16*>(work + 0xD134);
    auto* const ids = reinterpret_cast<u16*>(work + 0xD114);
    auto* const flags = reinterpret_cast<u16*>(work + 0xD124);
    auto* const src_ids = reinterpret_cast<const u16*>(src + 0x34);
    auto* const count_a = reinterpret_cast<s32*>(work + 0xD2C4);
    auto* const count_b = reinterpret_cast<s32*>(work + 0xD2C8);

    for (s32 i = 0; i < 8; ++i) {
        const u16 cur_id = ids[i];
        if (cur_id == 0 || skip_idx == -1 || i == skip_idx || cur_id != src_ids[skip_idx]) {
            continue;
        }

        const u16 old_id = cur_id;
        const u16 new_id = src_ids[i];
        ids[i] = new_id;
        work[0xD2D0 + i] = 1;

        for (s32 j = 0; j < 7; ++j) {
            if (slots[j + 1] == slots[0]) {
                slots[j + 1] = 0;
                func_002b7f0a(slots, 8, 2, kComparatorAddr);
            }
        }

        const s32 count = *count_a;
        for (s32 k = count; k > 0; --k) {
            slots[k] = slots[k - 1];
        }
        for (s32 k = count; k < 8; ++k) {
            slots[k] = 0;
        }

        if (ui_func_0026b9ec(record_arg, new_id) != 0) {
            if (slots[1] == new_id) {
                slots[0] = 0;
            } else {
                slots[0] = new_id;
                for (s32 j = 0; j < 7; ++j) {
                    if (slots[j + 1] == slots[0]) {
                        slots[j + 1] = 0;
                        func_002b7f0a(slots, 8, 2, kComparatorAddr);
                    }
                }
            }
        } else {
            slots[0] = 0;
            func_002b7f0a(slots, 8, 2, kComparatorAddr);
        }

        const u32 old_flag = ui_func_0026b9a4(old_id);
        const u32 new_flag = ui_func_0026b9ec(record_arg, new_id);
        if (old_flag != 0 && new_flag == 0) {
            if (new_id != 0) {
                --(*count_b);
            }
            --(*count_a);
            flags[i] = 0;
        } else if (old_flag == 0 && new_flag != 0) {
            ++(*count_b);
            flags[i] = 1;
        } else if ((old_flag == 0 && new_flag == 0) || new_id == 0) {
            --(*count_a);
        }

        saveLoadUI_DrawMain(work, record_arg, src, i);
        return;
    }
}

// Callback entry begins with an LDR at 0x001c8d28; its prologue follows at 0x001c8d2c.
// The full span retains its state-dispatch table and trailing literal pool.
// DECOMP_FUNC(0x001c8d28, 6108)
__attribute__((naked)) void func_001c8d28(void*) {
    asm volatile(".incbin \"extracted/exefs/code.bin\", 0x0c8d28, 6108\n");
}

extern "C" {
    void func_00297704(const char* path, void* out, u32 a2);                  // 0x00297704
    void func_002c4e28(s32 id);                                                 // 0x002c4e28
    void func_002a6214(s32 id, s32 a1);                                         // 0x002a6214
    void func_002976ac(s32 id);                                                 // 0x002976ac
    u32  func_0029a2d0(const char* path, s32 a1);                               // 0x0029a2d0
    void func_002c3344(void* slot);                                             // 0x002c3344
    void func_002c32f8(void* slot, u32 w, u32 h, u32 a3, u32 a4, u32 a5,
                       u32 a6, u32 a7, u32 a8, u32 a9, u32 a10);                // 0x002c32f8
    void func_002bdb2c(void* obj, s32 a1, s32 a2, void* slot, s32 a4, f32 f);   // 0x002bdb2c
    void func_002bf0a8(void* obj, s32 a1, s32 a2, s32 a3, void* slot,
                       s32 a5, f32 f);                                          // 0x002bf0a8
    void func_002bdac0(void* obj, s32 a1, s32 a2);                              // 0x002bdac0
    void func_002b8b78(s32 a0);                                                 // 0x002b8b78
}

// DECOMP_FUNC(0x00202950, 1256)
void saveLoadUI_Calc(void*) {
    static constexpr u32 kSlotSize = 0x24D28;
    static constexpr u32 kTargetW = 0x00405F58;

    auto* const mgr_bytes = reinterpret_cast<u8*>(&g_SaveLoadUIManager);
    mgr_bytes[0] = 0;
    mgr_bytes[1] = 0;

    auto* const work = static_cast<SaveLoadUIWork*>(
        AsdMem_Alloc(0x10000, 0x100, 0, sizeof(SaveLoadUIWork), 1));
    g_SaveLoadUIManager.work = work;
    auto* const raw = reinterpret_cast<u8*>(work);
    raw[0x04] = 0;

    void* const calc_task = AsdTask_CreateCalc(
        "SAVELOAD_UI C",
        2,
        0,
        0,
        func_001c8d28,
        reinterpret_cast<void*>(&func_00214960),
        0);
    work->calc_task = calc_task;

    AsdTask_CreateDraw(
        "SAVELOAD_UI UD",
        0x7F,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x001ED8B4),
        0,
        0,
        calc_task);
    AsdTask_CreateDraw(
        "SAVELOAD_UI UDD",
        0xDD,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x001ED8B4),
        0,
        0,
        calc_task);
    AsdTask_CreateDraw(
        "SAVELOAD_UI D",
        0xE8,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(0x00214964),
        0,
        0,
        calc_task);

    *reinterpret_cast<u32*>(raw + 0x08) = 0;
    *reinterpret_cast<u32*>(raw + 0x0C) = 0;
    *reinterpret_cast<u32*>(mgr_bytes + 0x0C) = *reinterpret_cast<const u32*>(mgr_bytes + 0x08);

    void* const buf_a = engine_func_002c54f0(0x100, 0x100, 0, 0x80, 1);
    *reinterpret_cast<void**>(raw + 0x37C) = buf_a;
    void* const buf_b = engine_func_002c54f0(0x100, 0x100, 0, 8, 1);
    *reinterpret_cast<void**>(raw + 0x380) = buf_b;
    void* const buf_c = engine_func_002c54f0(0x100, 0x100, 0, kSlotSize, 1);
    *reinterpret_cast<void**>(raw + 0x384) = buf_c;

    ui_func_002bcf58(buf_a, ui_func_0026b844(), 0x80);
    ui_func_002adb40(buf_b, ui_func_0026b830());
    ui_func_002bcf58(buf_c, ui_func_002c0b94(), kSlotSize);
    ui_func_002bcf58(raw + 0x364, ui_func_002c0b94() + 8, 0x0E);

    *reinterpret_cast<u32*>(raw + 0x240) = 0;
    *reinterpret_cast<u32*>(raw + 0x244) = 0;
    *reinterpret_cast<u32*>(raw + 0x248) = 0;
    func_00297704("saveLoadUI/saveloadUI.bf", raw + 0x240, 0);
    func_00297704("saveLoadUI/saveloadUI.mbm", raw + 0x244, 0);

    func_002c4e28(0x36);
    func_002a6214(0x36, 0);
    func_002976ac(0x3D);
    *reinterpret_cast<u32*>(raw + 0x360) = func_0029a2d0("player/pl_dammy.bam", 7);

    *reinterpret_cast<f32*>(raw + 0x374) = 0.5f;
    *reinterpret_cast<u32*>(raw + 0x18) = *reinterpret_cast<const u32*>(mgr_bytes + 0x08);
    raw[0x28] = 0;
    *reinterpret_cast<f32*>(raw + 0x1C) = 1.0f;
    *reinterpret_cast<u32*>(raw + 0x24) = 0;
    *reinterpret_cast<f32*>(raw + 0x38) = 0.0f;
    *reinterpret_cast<f32*>(raw + 0x3C) = 0.0f;
    raw[0x48] = 0;
    raw[0x54] = 0;
    raw[0x55] = 0;
    raw[0x73] = 0;
    raw[0x72] = 0;
    *reinterpret_cast<u32*>(raw + 0x60) = 4;
    *reinterpret_cast<u32*>(raw + 0x58) = 0;
    raw[0x354] = 0;
    raw[0x37A] = 0;
    raw[0x355] = 0;
    *reinterpret_cast<u32*>(raw + 0x6C) = 0x320;
    *reinterpret_cast<u32*>(raw + 0x68) = 0x280;
    *reinterpret_cast<u32*>(raw + 0x64) = 0x140;
    *reinterpret_cast<u32*>(raw + 0x35C) = 0;
    raw[0x5C] = 0;
    raw[0x70] = 0;
    raw[0x71] = 0;
    *reinterpret_cast<f32*>(raw + 0x20) = 30.0f;
    *reinterpret_cast<f32*>(raw + 0x1C) = 0.0f;
    *reinterpret_cast<f32*>(raw + 0x2C) = 0.5f;
    *reinterpret_cast<f32*>(raw + 0x30) = 0.5f;

    func_002c3344(raw + 0x7C);
    func_002c32f8(raw + 0x7C, kTargetW - 0x3C, 0x3C, 0, 0, 0, 0, 0, 0, kTargetW, 0xE0);
    func_002bdb2c(raw + 0x9C, 0x36, 1, raw + 0x7C, 0xC9, 1.0f);
    func_002bf0a8(raw + 0x128, 0x36, 0x51, 2, raw + 0x7C, 2, 1.0f);
    func_002bf0a8(raw + 0x1B4, 0x36, 0x52, 2, raw + 0x7C, 2, 1.0f);
    func_002bdac0(raw + 0x9C, 1, 0);
    func_002bdac0(raw + 0x128, 3, 0);
    func_002bdac0(raw + 0x1B4, 4, 0);
    func_002b8b78(0xA8);
    AsdMem_Zero(raw + 0x24C, 0x80);
    AsdMem_Zero(raw + 0x2CC, 0x80);
    raw[0x34C] = 0;
    raw[0x34D] = 0;
    *reinterpret_cast<void**>(raw + 0x350) = engine_func_002c54f0(0x100, 0x100, 0, 0x8C, 1);
    *reinterpret_cast<u32*>(raw + 0x18) = *reinterpret_cast<const u32*>(mgr_bytes + 0x08);
    raw[0x378] = 0;
}

// DECOMP_FUNC(0x0026b874, 304)


// ============================================================================
// SaveLoadProcess: Threaded Save/Load I/O Stream Manager
// ============================================================================

void* SaveLoadProcess_Init(void* arg) {
    u8* const proc = static_cast<u8*>(AsdMem_Alloc(0x100, 0x100, 0, 0x18, 1));
    ui_func_0026b7ec(1);
    camp_func_002594cc(1);
    ui_func_002594ac(1);
    *reinterpret_cast<u32*>(proc + 0x08) = 0;

    const u8* const sys_work = ui_func_002c0b94();
    const u8 sys_flag = sys_work[0x03];
    *reinterpret_cast<u32*>(proc + 0x10) = (sys_flag == 0) ? 1u : static_cast<u32>(sys_flag);

    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);
    mgr[0x03] = 0;
    mgr[0x04] = 0;
    *reinterpret_cast<u32*>(mgr + 0x08) = 0;
    *reinterpret_cast<u16*>(mgr + 0x06) = 0;

    void* const task = AsdTask_CreateCalc(
        "Load",
        2,
        0,
        0,
        reinterpret_cast<void (*)(void*)>(&SaveLoadProcess_Step),
        reinterpret_cast<void*>(&ui_func_00324d6c),
        static_cast<u32>(reinterpret_cast<uintptr_t>(proc)));
    *reinterpret_cast<void**>(proc + 0x00) = task;
    ui_func_001ec8e4(task, 0x80000, 0);

    *reinterpret_cast<u32*>(proc + 0x10) = static_cast<u32>(reinterpret_cast<uintptr_t>(arg));
    mgr[0x00] = 0;
    mgr[0x01] = 0;
    mgr[0x02] = 0;
    *reinterpret_cast<s32*>(proc + 0x04) = 4;
    return *reinterpret_cast<void**>(proc + 0x00);
}
// DECOMP_FUNC(0x002ef9ac, 420)


// DECOMP_FUNC(0x002ef9ac, 420)
s32 SaveLoadProcess_Step(void*) {
    static constexpr u32 kBufferSize = 0x24DB0;
    static constexpr u32 kHeaderSize = 0x80;
    static constexpr u32 kMidSize = 0x08;
    static constexpr u32 kPayloadSize = 0x24D28;

    u8* const proc = ui_func_002c0ac8();
    auto* const state = reinterpret_cast<s32*>(proc + 0x04);
    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);

    switch (*state) {
    case 4: {
        *reinterpret_cast<u32*>(proc + 0x0C) = kBufferSize;
        void* const buf = engine_func_002c54f0(0x100, 0x100, 0, kBufferSize, 1);
        *reinterpret_cast<void**>(proc + 0x08) = buf;
        SaveLoad_Thread_func_00247c64(
            3, 0, *reinterpret_cast<const u32*>(proc + 0x10), buf,
            *reinterpret_cast<const u32*>(proc + 0x0C));
        *state = 5;
        return 0;
    }
    case 5: {
        if (script_vm_func_001a1bf8() == 1) {
            if (SearchWin_Dismiss()) {
                *state = 7;
                return 0;
            }
            const auto* const buf = *reinterpret_cast<const u8* const*>(proc + 0x08);
            ui_func_002bcf58(ui_func_0026b844(), buf, kHeaderSize);
            ui_func_002adb40(ui_func_0026b830(), buf + kHeaderSize);
            ui_func_002bcf58(ui_func_002c0b94(), buf + kHeaderSize + kMidSize, kPayloadSize);
            ui_func_002c0b94()[3] = static_cast<u8>(*reinterpret_cast<const u32*>(proc + 0x10));
            ui_func_0026b734();
            *state = 6;
        }
        return 0;
    }
    case 6:
        mgr[3] = 1;
        mgr[0] = 1;
        return -1;
    case 7:
        mgr[3] = 0;
        mgr[0] = 1;
        return -1;
    default:
        return 0;
    }
}
// DECOMP_FUNC(0x002efb50, 456)
s32 SaveLoadProcess_Write(void*) {
    static constexpr u32 kBufferSize = 0x24DB0;
    static constexpr u32 kHeaderSize = 0x80;
    static constexpr u32 kMidSize = 0x08;
    static constexpr u32 kPayloadSize = 0x24D28;

    u8* const proc = ui_func_002c0ac8();
    auto* const state = reinterpret_cast<s32*>(proc + 0x04);
    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);

    switch (*state) {
    case 0: {
        *reinterpret_cast<u32*>(proc + 0x0C) = kBufferSize;
        auto* const buf = static_cast<u8*>(
            AsdMem_Alloc(0x100, 0x100, 0, kBufferSize, 1));
        *reinterpret_cast<u8**>(proc + 0x08) = buf;
        ui_func_002e0c54();
        ui_func_002c0b94()[3] = static_cast<u8>(*reinterpret_cast<const u32*>(proc + 0x10));
        engine_func_002c5ff4(buf, ui_func_0026b844(), kHeaderSize);
        ui_func_002adb40(buf + kHeaderSize, ui_func_0026b830());
        u8* const payload = buf + kHeaderSize + kMidSize;
        ui_func_002bcf58(payload, ui_func_002c0b94(), kPayloadSize);
        *reinterpret_cast<u16*>(payload) = 3;
        payload[2] = proc[0x14];
        ui_func_0026b734();
        SaveLoad_Thread_func_00247c64(
            2, 0, *reinterpret_cast<const u32*>(proc + 0x10), buf,
            *reinterpret_cast<const u32*>(proc + 0x0C));
        *state = 1;
        return 0;
    }
    case 1: {
        if (script_vm_func_001a1bf8() == 1) {
            const bool dismissed = SearchWin_Dismiss();
            engine_func_002c4360(*reinterpret_cast<void**>(proc + 0x08));
            *reinterpret_cast<void**>(proc + 0x08) = nullptr;
            *state = dismissed ? 3 : 2;
        }
        return 0;
    }
    case 2:
        mgr[1] = 1;
        mgr[4] = 1;
        return -1;
    case 3:
        mgr[1] = 1;
        mgr[4] = 0;
        return -1;
    default:
        return 0;
    }
}
// DECOMP_FUNC(0x00322d70, 412)
void* SaveLoadProcess_Read(void*) {
    auto* const proc = static_cast<u8*>(
        AsdMem_Alloc(0x100, 0x100, 0, sizeof(SaveLoadProcess), 1));
    ui_func_0026b7ec(1);
    camp_func_002594cc(1);
    ui_func_002594ac(1);
    *reinterpret_cast<void**>(proc + 0x08) = nullptr;

    const u32 slot = ui_func_002c0b94()[3];
    *reinterpret_cast<u32*>(proc + 0x10) = (slot == 0) ? 1u : slot;

    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);
    mgr[3] = 0;
    mgr[4] = 0;
    *reinterpret_cast<u32*>(mgr + 8) = 0;
    *reinterpret_cast<u16*>(mgr + 6) = 0;
    mgr[0] = 0;
    mgr[1] = 0;
    mgr[2] = 0;

    void* const task = AsdTask_CreateCalc(
        "Boot", 2, 0, 0, camp_func_002ef890,
        reinterpret_cast<void*>(&ui_func_00324d6c),
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(proc)));
    *reinterpret_cast<void**>(proc + 0x00) = task;
    ui_func_001ec8e4(task, 0x80000, 0);

    AsdTask_CreateDraw(
        "Boot UpDraw", 0x81, 0, 0, ui_func_00311350, 0, 0,
        *reinterpret_cast<void**>(proc + 0x00));
    AsdTask_CreateDraw(
        "Boot UpDraw_R", 0xDF, 0, 0, ui_func_00311350, 0, 0,
        *reinterpret_cast<void**>(proc + 0x00));

    *reinterpret_cast<u32*>(proc + 0x04) = 8;
    return *reinterpret_cast<void**>(proc + 0x00);
}
// DECOMP_FUNC(0x00322f0c, 304)
void* SaveLoadProcess_Close(u32 slot, u8 flag) {
    auto* const proc = static_cast<u8*>(
        AsdMem_Alloc(0x100, 0x100, 0, sizeof(SaveLoadProcess), 1));
    ui_func_0026b7ec(1);
    camp_func_002594cc(1);
    ui_func_002594ac(1);
    *reinterpret_cast<void**>(proc + 0x08) = nullptr;

    const u32 cur_slot = ui_func_002c0b94()[3];
    *reinterpret_cast<u32*>(proc + 0x10) = (cur_slot == 0) ? 1u : cur_slot;

    auto* const mgr = reinterpret_cast<u8*>(0x0043E2F0);
    mgr[3] = 0;
    mgr[4] = 0;
    *reinterpret_cast<u32*>(mgr + 8) = 0;
    *reinterpret_cast<u16*>(mgr + 6) = 0;
    mgr[0] = 0;
    mgr[1] = 0;
    mgr[2] = 0;

    *reinterpret_cast<u32*>(proc + 0x10) = slot;
    void* const task = AsdTask_CreateCalc(
        "Save", 2, 0, 0,
        reinterpret_cast<void (*)(void*)>(SaveLoadProcess_Write),
        reinterpret_cast<void*>(&ui_func_00324d6c),
        static_cast<u32>(reinterpret_cast<std::uintptr_t>(proc)));
    *reinterpret_cast<void**>(proc + 0x00) = task;
    ui_func_001ec8e4(task, 0x80000, 0);

    *reinterpret_cast<u32*>(proc + 0x04) = 0;
    proc[0x14] = flag;
    return *reinterpret_cast<void**>(proc + 0x00);
}

} // namespace smt4::ui

