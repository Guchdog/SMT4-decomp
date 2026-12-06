#include "types.h"

namespace {

constexpr u32 kMgrItemCountOffset = 0x310;
constexpr u32 kMgrItemsPtrOffset = 0x318;
constexpr u32 kItemStride = 0x50;
constexpr u32 kItemTbbSlotsOffset = 0x4C;
constexpr u32 kSubEntryStride = 0x40;
constexpr u32 kTbbSlotStride = 0x10;

struct SingleSlotDesc {
    u32 count_off;
    u32 ptr_off;
    u32 elem_size;
};

struct PairedSlotDesc {
    u32 count_off;
    u32 ptr_off;
    u32 idx_ptr_off;
    u32 elem_size;
};

constexpr SingleSlotDesc kSingleSlots[] = {
    {0x35C, 0x360, 0x94},
    {0x364, 0x368, 0xA8},
    {0x36C, 0x370, 0x04},
    {0x374, 0x378, 0x28},
    {0x37C, 0x380, 0x22},
    {0x384, 0x388, 0x1B4},
    {0x38C, 0x390, 0x54},
    {0x394, 0x398, 0x10},
    {0x3E4, 0x3E8, 0x20},
    {0x3EC, 0x3F0, 0x0C},
    {0x3F4, 0x3F8, 0x20},
    {0x3FC, 0x400, 0x14},
    {0x404, 0x408, 0x1C},
    {0x40C, 0x410, 0x2C},
    {0x414, 0x418, 0x0C},
    {0x41C, 0x420, 0x0C},
    {0x424, 0x428, 0x18},
    {0x42C, 0x430, 0x18},
    {0x434, 0x438, 0x68},
    {0x43C, 0x440, 0x3C},
};

constexpr PairedSlotDesc kPairedSlots[] = {
    {0x39C, 0x3A0, 0x3A4, 0x58},
    {0x3A8, 0x3AC, 0x3B0, 0x80},
    {0x3B4, 0x3B8, 0x3BC, 0xA8},
    {0x3C0, 0x3C4, 0x3C8, 0x3C},
    {0x3CC, 0x3D0, 0x3D4, 0x30},
    {0x3D8, 0x3DC, 0x3E0, 0x2C},
};

constexpr u32 kCase0Offsets[2] = {0x35C, 0x364};
constexpr u32 kCase0SubTables[2] = {0, 1};

constexpr u32 kCase1Offsets[3] = {0x36C, 0x374, 0x37C};
constexpr u32 kCase1SubTables[3] = {2, 1, 0};

constexpr u32 kCase2Offsets[3] = {0x384, 0x38C, 0x394};

constexpr u32 kCase12Offsets[9] = {
    0x3E4, 0x3EC, 0x3F4, 0x3FC, 0x404, 0x40C, 0x414, 0x41C, 0x424,
};

constexpr u32 kCase2BOffsets[2] = {0x434, 0x43C};

inline s32& mgr_s32(u8* mgr, u32 off) {
    return *reinterpret_cast<s32*>(mgr + off);
}

inline u32& mgr_u32(u8* mgr, u32 off) {
    return *reinterpret_cast<u32*>(mgr + off);
}

inline void*& mgr_ptr(u8* mgr, u32 off) {
    return *reinterpret_cast<void**>(mgr + off);
}

inline u8* mgr_u8_ptr(u8* mgr, u32 off) {
    return *reinterpret_cast<u8**>(mgr + off);
}

}  // namespace

extern "C" {

void engine_func_002b4a50(u8* mgr);
s32 engine_func_002ac3b8(void* item);
u8* engine_func_002ac384(void* item);
u32 engine_func_002ac350(void* item);
void aocTexCtrl_func_00234ca8(void* tbb_slot);
void aocTexCtrl_func_00393838(void* arg0, void* tbb_slot);
void engine_func_003941c0(void* arg0, void* tbb_slot);
void camp_func_002010e8(void* tbb);
void engine_func_0038e4c4(void* tbb);
void* Tbb_GetSubTable(void* tbb, s32 index);
u32 Tbb_GetRowCount(void* sub_table);
void* Tbb_GetPayloadData(void* sub_table);
void* AsdMemory_func_00262ac0(u32 size);
void ui_func_002acd38(void* dst, const void* src, u32 size);
void camp_func_002b7f08(void* base, u32 count, u32 elem_size,
                        s32 (*cmp)(const void*, const void*));
void engine_func_00141080(void* item, s32 flag);

s32 cmp_00385d84(const void* a, const void* b);
s32 Engine_TextureStreamer_Compare(const void* a, const void* b);
s32 cmp_00385d74(const void* a, const void* b);
s32 cmp_00387e78(const void* a, const void* b);
s32 cmp_00140dec(const void* a, const void* b);
s32 cmp_00151a8c(const void* a, const void* b);
s32 cmp_00151a7c(const void* a, const void* b);

}  // extern "C"

namespace {

inline void accumulate_rows(u8* mgr, void* tbb, s32 sub_idx, u32 count_off) {
    void* sub = Tbb_GetSubTable(tbb, sub_idx);
    mgr_u32(mgr, count_off) += Tbb_GetRowCount(sub);
}

inline void copy_subtable_rows(u8* mgr, void* tbb, s32 sub_idx, u32 ptr_off,
                               u32 elem_size, u32& cursor) {
    void* sub = Tbb_GetSubTable(tbb, sub_idx);
    u32 rows = Tbb_GetRowCount(sub);
    if (rows == 0) {
        return;
    }
    void* payload = Tbb_GetPayloadData(sub);
    u8* dst = mgr_u8_ptr(mgr, ptr_off) + cursor * elem_size;
    ui_func_002acd38(dst, payload, rows * elem_size);
    cursor += rows;
}

inline void copy_paired_subtable_rows(u8* mgr, void* tbb, s32 sub_idx,
                                      u32 ptr_off, u32 idx_ptr_off,
                                      u32 elem_size, u32& cursor,
                                      u16 item_index) {
    void* sub = Tbb_GetSubTable(tbb, sub_idx);
    u32 rows = Tbb_GetRowCount(sub);
    if (rows == 0) {
        return;
    }
    void* payload = Tbb_GetPayloadData(sub);
    u8* dst = mgr_u8_ptr(mgr, ptr_off) + cursor * elem_size;
    ui_func_002acd38(dst, payload, rows * elem_size);
    u16* idx_arr = reinterpret_cast<u16*>(mgr_ptr(mgr, idx_ptr_off));
    for (u32 r = 0; r < rows; ++r) {
        idx_arr[cursor + r] = item_index;
    }
    cursor += rows;
}

inline void dispatch_paired_subentry(u8* sub_entries, u32 sub_count,
                                     u8* tbb_slots, u32 sub_idx,
                                     u8 target_type, bool use_393838) {
    u8* cur_entry = sub_entries + sub_idx * kSubEntryStride;
    u32 key = *reinterpret_cast<u32*>(cur_entry + 0x3C);
    u32 match = 0;
    while (match < sub_count) {
        u8* candidate = sub_entries + match * kSubEntryStride;
        if (candidate[0] == target_type &&
            *reinterpret_cast<u32*>(candidate + 0x3C) == key) {
            if (*reinterpret_cast<u32*>(tbb_slots + match * kTbbSlotStride + 4) == 0) {
                aocTexCtrl_func_00234ca8(tbb_slots + match * kTbbSlotStride);
            }
            break;
        }
        ++match;
    }
    if (match == sub_count) {
        return;
    }
    void* arg0 = *reinterpret_cast<void**>(tbb_slots + match * kTbbSlotStride + 4);
    void* cur_slot = tbb_slots + sub_idx * kTbbSlotStride;
    if (use_393838) {
        aocTexCtrl_func_00393838(arg0, cur_slot);
    } else {
        engine_func_003941c0(arg0, cur_slot);
    }
}

__attribute__((always_inline)) inline void run_texture_streamer(
    u8* mgr, bool skip_sort, bool skip_case_2c) {
    engine_func_002b4a50(mgr);

    s32 item_count = mgr_s32(mgr, kMgrItemCountOffset);
    u8* items = mgr_u8_ptr(mgr, kMgrItemsPtrOffset);

    // Pass 1: resolve sub-entry bindings and accumulate row counts.
    for (s32 i = 0; i < item_count; ++i) {
        u8* item = items + i * kItemStride;
        if (engine_func_002ac3b8(item) == 0) {
            continue;
        }
        u8* sub_entries = engine_func_002ac384(item);
        u32 sub_count = engine_func_002ac350(item);
        u8* tbb_slots = *reinterpret_cast<u8**>(item + kItemTbbSlotsOffset);

        for (u32 j = 0; j < sub_count; ++j) {
            s8 type = *reinterpret_cast<s8*>(sub_entries + j * kSubEntryStride);
            u8* slot = tbb_slots + j * kTbbSlotStride;
            void* tbb = *reinterpret_cast<void**>(slot);

            switch (type) {
                case 0x00:
                    for (u32 k = 0; k < 2; ++k) {
                        accumulate_rows(mgr, tbb, kCase0SubTables[k], kCase0Offsets[k]);
                    }
                    break;
                case 0x01:
                    for (u32 k = 0; k < 3; ++k) {
                        accumulate_rows(mgr, tbb, kCase1SubTables[k], kCase1Offsets[k]);
                    }
                    break;
                case 0x02:
                    for (s32 k = 0; k < 3; ++k) {
                        accumulate_rows(mgr, tbb, k, kCase2Offsets[k]);
                    }
                    break;
                case 0x04:
                    for (s32 k = 0; k < 6; ++k) {
                        accumulate_rows(mgr, tbb, k, kPairedSlots[k].count_off);
                    }
                    break;
                case 0x0B:
                    camp_func_002010e8(tbb);
                    break;
                case 0x12:
                    for (s32 k = 0; k < 9; ++k) {
                        accumulate_rows(mgr, tbb, k, kCase12Offsets[k]);
                    }
                    break;
                case 0x13:
                    engine_func_0038e4c4(tbb);
                    break;
                case 0x15:
                case 0x17:
                case 0x1A:
                    aocTexCtrl_func_00234ca8(slot);
                    break;
                case 0x18:
                    dispatch_paired_subentry(sub_entries, sub_count, tbb_slots, j, 0x17, true);
                    break;
                case 0x19:
                    dispatch_paired_subentry(sub_entries, sub_count, tbb_slots, j, 0x1A, false);
                    break;
                case 0x2B:
                    for (s32 k = 0; k < 2; ++k) {
                        accumulate_rows(mgr, tbb, k, kCase2BOffsets[k]);
                    }
                    break;
                case 0x2C:
                    if (!skip_case_2c) {
                        accumulate_rows(mgr, tbb, 0, 0x42C);
                    }
                    break;
                default:
                    break;
            }
        }
    }

    // Pass 2: allocate buffers for non-empty slots.
    for (u32 s = 0; s < sizeof(kSingleSlots) / sizeof(kSingleSlots[0]); ++s) {
        u32 count = mgr_u32(mgr, kSingleSlots[s].count_off);
        if (count != 0) {
            mgr_ptr(mgr, kSingleSlots[s].ptr_off) =
                AsdMemory_func_00262ac0(count * kSingleSlots[s].elem_size);
        }
    }
    for (u32 s = 0; s < sizeof(kPairedSlots) / sizeof(kPairedSlots[0]); ++s) {
        u32 count = mgr_u32(mgr, kPairedSlots[s].count_off);
        if (count != 0) {
            mgr_ptr(mgr, kPairedSlots[s].ptr_off) =
                AsdMemory_func_00262ac0(count * kPairedSlots[s].elem_size);
            mgr_ptr(mgr, kPairedSlots[s].idx_ptr_off) =
                AsdMemory_func_00262ac0(count * 2);
        }
    }

    // Pass 3: copy sub-table payloads into allocated arrays.
    u32 c0[2] = {0, 0};
    u32 c1[3] = {0, 0, 0};
    u32 c2[3] = {0, 0, 0};
    u32 c4[6] = {0, 0, 0, 0, 0, 0};
    u32 c12[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    u32 c2b[2] = {0, 0};
    u32 c2c = 0;

    item_count = mgr_s32(mgr, kMgrItemCountOffset);
    for (s32 i = 0; i < item_count; ++i) {
        u8* item = mgr_u8_ptr(mgr, kMgrItemsPtrOffset) + i * kItemStride;
        if (engine_func_002ac3b8(item) == 0) {
            continue;
        }
        u8* sub_entries = engine_func_002ac384(item);
        u32 sub_count = engine_func_002ac350(item);
        u16 item_idx = static_cast<u16>(i);

        for (u32 j = 0; j < sub_count; ++j) {
            s8 type = *reinterpret_cast<s8*>(sub_entries + j * kSubEntryStride);
            void* tbb = *reinterpret_cast<void**>(
                *reinterpret_cast<u8**>(item + kItemTbbSlotsOffset) + j * kTbbSlotStride);

            switch (type) {
                case 0x00:
                    copy_subtable_rows(mgr, tbb, 0, 0x360, 0x94, c0[0]);
                    copy_subtable_rows(mgr, tbb, 1, 0x368, 0xA8, c0[1]);
                    break;
                case 0x01:
                    copy_subtable_rows(mgr, tbb, 2, 0x370, 0x04, c1[0]);
                    copy_subtable_rows(mgr, tbb, 1, 0x378, 0x28, c1[1]);
                    copy_subtable_rows(mgr, tbb, 0, 0x380, 0x22, c1[2]);
                    break;
                case 0x02:
                    copy_subtable_rows(mgr, tbb, 0, 0x388, 0x1B4, c2[0]);
                    copy_subtable_rows(mgr, tbb, 1, 0x390, 0x54, c2[1]);
                    copy_subtable_rows(mgr, tbb, 2, 0x398, 0x10, c2[2]);
                    break;
                case 0x04:
                    for (s32 k = 0; k < 6; ++k) {
                        copy_paired_subtable_rows(
                            mgr, tbb, k, kPairedSlots[k].ptr_off,
                            kPairedSlots[k].idx_ptr_off,
                            kPairedSlots[k].elem_size, c4[k], item_idx);
                    }
                    break;
                case 0x12: {
                    static constexpr u32 kCase12Ptrs[9] = {
                        0x3E8, 0x3F0, 0x3F8, 0x400, 0x408, 0x410, 0x418, 0x420, 0x428,
                    };
                    static constexpr u32 kCase12Sizes[9] = {
                        0x20, 0x0C, 0x20, 0x14, 0x1C, 0x2C, 0x0C, 0x0C, 0x18,
                    };
                    for (s32 k = 0; k < 9; ++k) {
                        copy_subtable_rows(mgr, tbb, k, kCase12Ptrs[k], kCase12Sizes[k], c12[k]);
                    }
                    break;
                }
                case 0x2B:
                    copy_subtable_rows(mgr, tbb, 0, 0x438, 0x68, c2b[0]);
                    copy_subtable_rows(mgr, tbb, 1, 0x440, 0x3C, c2b[1]);
                    break;
                case 0x2C:
                    if (!skip_case_2c) {
                        copy_subtable_rows(mgr, tbb, 0, 0x430, 0x18, c2c);
                    }
                    break;
                default:
                    break;
            }
        }
    }

    // Pass 4: sort 7 key-indexed tables.
    if (!skip_sort) {
        struct SortDesc {
            u32 count_off;
            u32 ptr_off;
            u32 elem_size;
            s32 (*cmp)(const void*, const void*);
        };
        const SortDesc kSorts[7] = {
            {0x384, 0x388, 0x1B4, cmp_00385d84},
            {0x35C, 0x360, 0x94, Engine_TextureStreamer_Compare},
            {0x364, 0x368, 0xA8, cmp_00385d74},
            {0x374, 0x378, 0x28, cmp_00387e78},
            {0x42C, 0x430, 0x18, cmp_00140dec},
            {0x434, 0x438, 0x68, cmp_00151a8c},
            {0x43C, 0x440, 0x3C, cmp_00151a7c},
        };
        for (u32 s = 0; s < 7; ++s) {
            u32 count = mgr_u32(mgr, kSorts[s].count_off);
            if (count != 0) {
                camp_func_002b7f08(mgr_ptr(mgr, kSorts[s].ptr_off), count,
                                   kSorts[s].elem_size, kSorts[s].cmp);
            }
        }
    }

    // Pass 5: finalize items.
    item_count = mgr_s32(mgr, kMgrItemCountOffset);
    for (s32 i = 0; i < item_count; ++i) {
        engine_func_00141080(mgr_u8_ptr(mgr, kMgrItemsPtrOffset) + i * kItemStride, 0);
    }
}

}  // namespace

extern "C" void h18_00386184_candidate(u8* mgr) {
    run_texture_streamer(mgr, false, false);
}

extern "C" void h18_00386184_mutant_skip_sort(u8* mgr) {
    run_texture_streamer(mgr, true, false);
}

extern "C" void h18_00386184_mutant_skip_case_2c(u8* mgr) {
    run_texture_streamer(mgr, false, true);
}
