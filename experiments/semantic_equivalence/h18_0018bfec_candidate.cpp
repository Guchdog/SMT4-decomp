#include "types.h"
#include <cstddef>
#include <cstdint>

namespace {

constexpr u32 kResultManagerAddr = 0x0044DC20u;
constexpr u32 kDemonSortCmpAddr = 0x00217590u;

constexpr u32 kUiElemStride = 0x8Cu;
constexpr u32 kUnitSlotStride = 0x620u;
constexpr s32 kUnitSlotCount = 25;
constexpr s32 kDemonSlotCount = 24;
constexpr s32 kMaxLevel = 99;

template <typename T>
inline T read_at(const void* base, u32 offset) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(base) + offset);
}

template <typename T>
inline void write_at(void* base, u32 offset, T value) {
    *reinterpret_cast<T*>(static_cast<u8*>(base) + offset) = value;
}

inline u8* ptr_at(void* base, u32 offset) {
    return static_cast<u8*>(base) + offset;
}

inline const u8* ptr_at(const void* base, u32 offset) {
    return static_cast<const u8*>(base) + offset;
}

inline u8* get_result_work() {
    return *reinterpret_cast<u8* const*>(static_cast<std::uintptr_t>(kResultManagerAddr));
}

// External callee wrappers (pinned code.bin VAs)
inline s32 call_00296cbc(void* work) { return reinterpret_cast<s32 (*)(void*)>(0x00296CBCu)(work); }
inline s32 call_002bf9f0(void* elem) { return reinterpret_cast<s32 (*)(void*)>(0x002BF9F0u)(elem); }
inline s32 call_002034ac() { return reinterpret_cast<s32 (*)()>(0x002034ACu)(); }
inline void call_00308c7c() { reinterpret_cast<void (*)()>(0x00308C7Cu)(); }
inline void call_0030f518() { reinterpret_cast<void (*)()>(0x0030F518u)(); }
inline void call_00296bd8() { reinterpret_cast<void (*)()>(0x00296BD8u)(); }
inline void call_00296a18(void* work, u32 state) { reinterpret_cast<void (*)(void*, u32)>(0x00296A18u)(work, state); }
inline u8* call_002b66ec() { return reinterpret_cast<u8* (*)()>(0x002B66ECu)(); }
inline u8* call_002a8a08() { return reinterpret_cast<u8* (*)()>(0x002A8A08u)(); }
inline u8* call_002a89e4(s32 slot) { return reinterpret_cast<u8* (*)(s32)>(0x002A89E4u)(slot); }
inline void call_00296718(void* work) { reinterpret_cast<void (*)(void*)>(0x00296718u)(work); }
inline void call_0029e8e8(s32 a0, s32 a1) { reinterpret_cast<void (*)(s32, s32)>(0x0029E8E8u)(a0, a1); }
inline void call_0029e8c0(u32 a0, s32 a1) { reinterpret_cast<void (*)(u32, s32)>(0x0029E8C0u)(a0, a1); }
inline u8* call_002bf6d0(s32 a0, s32 a1) { return reinterpret_cast<u8* (*)(s32, s32)>(0x002BF6D0u)(a0, a1); }
inline u32 call_002c615c(u32 val, u32 div) { return reinterpret_cast<u32 (*)(u32, u32)>(0x002C615Cu)(val, div); }
inline void call_002b90e0(void* elem, u32 a1) { reinterpret_cast<void (*)(void*, u32)>(0x002B90E0u)(elem, a1); }
inline void call_002b2808(void* elem, s32 a1, s32 a2) { reinterpret_cast<void (*)(void*, s32, s32)>(0x002B2808u)(elem, a1, a2); }
inline void call_00296690(void* elem, s16 x, s16 y) { reinterpret_cast<void (*)(void*, s16, s16)>(0x00296690u)(elem, x, y); }
inline void call_002a0640(u32 a0, s32 a1, s32 a2) { reinterpret_cast<void (*)(u32, s32, s32)>(0x002A0640u)(a0, a1, a2); }
inline void call_00296528(void* elem, s32 a1, s32 a2) { reinterpret_cast<void (*)(void*, s32, s32)>(0x00296528u)(elem, a1, a2); }
inline void call_002b9220(void* elem, s32 a1) { reinterpret_cast<void (*)(void*, s32)>(0x002B9220u)(elem, a1); }
inline void call_00296390(void* work) { reinterpret_cast<void (*)(void*)>(0x00296390u)(work); }
inline void call_002961f8(void* work) { reinterpret_cast<void (*)(void*)>(0x002961F8u)(work); }
inline void call_002af854(void* elem, s32 a1, s32 a2) { reinterpret_cast<void (*)(void*, s32, s32)>(0x002AF854u)(elem, a1, a2); }
inline void call_0029c6dc(u32 a0, s32 a1) { reinterpret_cast<void (*)(u32, s32)>(0x0029C6DCu)(a0, a1); }
inline void call_001e255c() { reinterpret_cast<void (*)()>(0x001E255Cu)(); }
inline u32 call_002961cc(s32 lv) { return reinterpret_cast<u32 (*)(s32)>(0x002961CCu)(lv); }
inline void call_002b91c4(u32 se_id) { reinterpret_cast<void (*)(u32)>(0x002B91C4u)(se_id); }
inline void call_002bf030(void* elem, s32 a1) { reinterpret_cast<void (*)(void*, s32)>(0x002BF030u)(elem, a1); }
inline void call_00296154(void* elem, s32 a1, s32 a2) { reinterpret_cast<void (*)(void*, s32, s32)>(0x00296154u)(elem, a1, a2); }
inline u32 call_002960c8(u16 id, s32 lv, s32 base_lv) { return reinterpret_cast<u32 (*)(u16, s32, s32)>(0x002960C8u)(id, lv, base_lv); }
inline s32 call_00296020(void* demon) { return reinterpret_cast<s32 (*)(void*)>(0x00296020u)(demon); }
inline u32 call_002bf9e8(u32 se_id) { return reinterpret_cast<u32 (*)(u32)>(0x002BF9E8u)(se_id); }
inline s32 call_002c1830(s32 a0, s32 a1) { return reinterpret_cast<s32 (*)(s32, s32)>(0x002C1830u)(a0, a1); }
inline void call_00295fcc(u32 handle) { reinterpret_cast<void (*)(u32)>(0x00295FCCu)(handle); }
inline s32 call_003c2010(u8 lv, u32* exp_ptr) { return reinterpret_cast<s32 (*)(u8, u32*)>(0x003C2010u)(lv, exp_ptr); }
inline s32 call_00295fac(s32 a0) { return reinterpret_cast<s32 (*)(s32)>(0x00295FACu)(a0); }
inline void call_002c4b30(void* dst, u32 size) { reinterpret_cast<void (*)(void*, u32)>(0x002C4B30u)(dst, size); }
inline void call_002bcf58(void* dst, const void* src, u32 size) { reinterpret_cast<void (*)(void*, const void*, u32)>(0x002BCF58u)(dst, src, size); }
inline u32 call_00295f90() { return reinterpret_cast<u32 (*)()>(0x00295F90u)(); }
inline void call_003c1d40(void* hero, s32 lv_up) { reinterpret_cast<void (*)(void*, s32)>(0x003C1D40u)(hero, lv_up); }
inline s32 call_003c1e6c(u16 id, u8 lv) { return reinterpret_cast<s32 (*)(u16, u8)>(0x003C1E6Cu)(id, lv); }
inline s32 call_0029ee4c(void* demon, s32 a1) { return reinterpret_cast<s32 (*)(void*, s32)>(0x0029EE4Cu)(demon, a1); }
inline u32 call_00295f04(u16 id, u8 lv) { return reinterpret_cast<u32 (*)(u16, u8)>(0x00295F04u)(id, lv); }
inline s32 call_003c2254(void* demon) { return reinterpret_cast<s32 (*)(void*)>(0x003C2254u)(demon); }
inline void call_003c2538(void* demon, s32 lv_up) { reinterpret_cast<void (*)(void*, s32)>(0x003C2538u)(demon, lv_up); }
inline u32 call_0033c074(void* demon) { return reinterpret_cast<u32 (*)(void*)>(0x0033C074u)(demon); }
inline s32 call_0033ba6c(void* demon, s32 lv_up, s32 flag) { return reinterpret_cast<s32 (*)(void*, s32, s32)>(0x0033BA6Cu)(demon, lv_up, flag); }
inline s32 call_0033b9d4(void* demon, s32 lv_up, s32 flag) { return reinterpret_cast<s32 (*)(void*, s32, s32)>(0x0033B9D4u)(demon, lv_up, flag); }
inline void call_00295eac(u32 a0) { reinterpret_cast<void (*)(u32)>(0x00295EACu)(a0); }
inline void call_002c3b48(void* dst, u32 size) { reinterpret_cast<void (*)(void*, u32)>(0x002C3B48u)(dst, size); }
inline void call_qsort_thumb(void* base, u32 count, u32 elem_size, u32 cmp_addr) {
    reinterpret_cast<void (*)(void*, u32, u32, u32)>(0x002B7F0Bu)(base, count, elem_size, cmp_addr);
}
inline s32 call_00295e74() { return reinterpret_cast<s32 (*)()>(0x00295E74u)(); }
inline void call_00295e48(s32 a0) { reinterpret_cast<void (*)(s32)>(0x00295E48u)(a0); }
inline void call_00295cbc(u32 a0, u32 a1) { reinterpret_cast<void (*)(u32, u32)>(0x00295CBCu)(a0, a1); }
inline void call_002bdac0(void* elem, s32 a1, s32 a2) { reinterpret_cast<void (*)(void*, s32, s32)>(0x002BDAC0u)(elem, a1, a2); }
inline void call_0029cee4(s32 a0) { reinterpret_cast<void (*)(s32)>(0x0029CEE4u)(a0); }
inline void call_002bc200(u32 se_id) { reinterpret_cast<void (*)(u32)>(0x002BC200u)(se_id); }
inline void call_00295b9c(s32 id, s32 a1) { reinterpret_cast<void (*)(s32, s32)>(0x00295B9Cu)(id, a1); }
inline void call_0029eb14(s32 a0) { reinterpret_cast<void (*)(s32)>(0x0029EB14u)(a0); }
inline void call_0029ea28() { reinterpret_cast<void (*)()>(0x0029EA28u)(); }
inline s32 call_0029e398() { return reinterpret_cast<s32 (*)()>(0x0029E398u)(); }
inline void call_0029a3c4(s32 a0) { reinterpret_cast<void (*)(s32)>(0x0029A3C4u)(a0); }
inline void call_0029c768(s32 a0) { reinterpret_cast<void (*)(s32)>(0x0029C768u)(a0); }
inline void call_0029db94(void* a0, s32 a1, s32 a2) { reinterpret_cast<void (*)(void*, s32, s32)>(0x0029DB94u)(a0, a1, a2); }
inline void call_0029c784(void* d, s32 a1) { reinterpret_cast<void (*)(void*, s32)>(0x0029C784u)(d, a1); }
inline void call_0029d924(s32 a0) { reinterpret_cast<void (*)(s32)>(0x0029D924u)(a0); }
inline void call_0029a384(void* a0) { reinterpret_cast<void (*)(void*)>(0x0029A384u)(a0); }
inline void call_0029a368() { reinterpret_cast<void (*)()>(0x0029A368u)(); }
inline void call_0029fae8(void* a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    reinterpret_cast<void (*)(void*, s32, s32, s32, s32, s32)>(0x0029FAE8u)(a0, a1, a2, a3, a4, a5);
}
inline void call_002041f4(void* work) { reinterpret_cast<void (*)(void*)>(0x002041F4u)(work); }
inline void call_002959c4() { reinterpret_cast<void (*)()>(0x002959C4u)(); }
inline void call_0029c6c4(s32 flag) { reinterpret_cast<void (*)(s32)>(0x0029C6C4u)(flag); }
inline void call_002a0f68(s32 a0) { reinterpret_cast<void (*)(s32)>(0x002A0F68u)(a0); }
inline void* call_002bd25c(u16 id) { return reinterpret_cast<void* (*)(u16)>(0x002BD25Cu)(id); }
inline void call_002bf86c(void* dst, void* src) { reinterpret_cast<void (*)(void*, void*)>(0x002BF86Cu)(dst, src); }
inline void call_00295904(s32 a0, void* buf) { reinterpret_cast<void (*)(s32, void*)>(0x00295904u)(a0, buf); }
inline void* call_002bd020(u16 id, s32 a1) { return reinterpret_cast<void* (*)(u16, s32)>(0x002BD020u)(id, a1); }
inline u8* call_002b9364(u16 id) { return reinterpret_cast<u8* (*)(u16)>(0x002B9364u)(id); }
inline void* call_002c0ec4(s32 id, s32 sub) { return reinterpret_cast<void* (*)(s32, s32)>(0x002C0EC4u)(id, sub); }
inline u8* call_002c0e9c(void* tbl) { return reinterpret_cast<u8* (*)(void*)>(0x002C0E9Cu)(tbl); }
inline u32 call_002c0e4c(void* tbl) { return reinterpret_cast<u32 (*)(void*)>(0x002C0E4Cu)(tbl); }
inline void call_002be7fc(char* dst, const char* fmt, const char* arg) {
    reinterpret_cast<void (*)(char*, const char*, const char*)>(0x002BE7FCu)(dst, fmt, arg);
}
inline u32 call_002c5e2c(const char* path) { return reinterpret_cast<u32 (*)(const char*)>(0x002C5E2Cu)(path); }
inline u32 call_002972f8(u32 a0, u32 mbm) {
    return reinterpret_cast<u32 (*)(u32, u32)>(0x002972F8u)(a0, mbm);
}
inline void call_0029f088(s32 a0, s32 a1, s32 a2, s32 a3) {
    reinterpret_cast<void (*)(s32, s32, s32, s32)>(0x0029F088u)(a0, a1, a2, a3);
}
inline s32 call_002958e0() { return reinterpret_cast<s32 (*)()>(0x002958E0u)(); }
inline s32 call_002971e4(u32 handle, s32 msg_id) { return reinterpret_cast<s32 (*)(u32, s32)>(0x002971E4u)(handle, msg_id); }
inline s32 call_0019dfbc(u32 handle) { return reinterpret_cast<s32 (*)(u32)>(0x0019DFBCu)(handle); }
inline void call_002efe48(u16* ids) { reinterpret_cast<void (*)(u16*)>(0x002EFE48u)(ids); }
inline s32 call_0029cb94(void* demon) { return reinterpret_cast<s32 (*)(void*)>(0x0029CB94u)(demon); }
inline void call_0029f10c(s32 a0, u32 rgba) { reinterpret_cast<void (*)(s32, u32)>(0x0029F10Cu)(a0, rgba); }
inline void call_0029ccf8() { reinterpret_cast<void (*)()>(0x0029CCF8u)(); }
inline s32 call_002958bc() { return reinterpret_cast<s32 (*)()>(0x002958BCu)(); }
inline s32 call_002958a0() { return reinterpret_cast<s32 (*)()>(0x002958A0u)(); }
inline void call_00295798(u16 id, s32 a1) { reinterpret_cast<void (*)(u16, s32)>(0x00295798u)(id, a1); }
inline void call_00295780(s32 a0) { reinterpret_cast<void (*)(s32)>(0x00295780u)(a0); }
inline void call_0029bfec() { reinterpret_cast<void (*)()>(0x0029BFECu)(); }
inline s32 call_002956c0(void* work) { return reinterpret_cast<s32 (*)(void*)>(0x002956C0u)(work); }
inline void call_002efea4() { reinterpret_cast<void (*)()>(0x002EFEA4u)(); }
inline s32 call_002efe0c() { return reinterpret_cast<s32 (*)()>(0x002EFE0Cu)(); }
inline void call_0029c950(void* demon) { reinterpret_cast<void (*)(void*)>(0x0029C950u)(demon); }
inline void call_00295760(void* demon) { reinterpret_cast<void (*)(void*)>(0x00295760u)(demon); }
inline void call_002d9618() { reinterpret_cast<void (*)()>(0x002D9618u)(); }
inline void call_002b8b78(u32 se_id) { reinterpret_cast<void (*)(u32)>(0x002B8B78u)(se_id); }
inline void call_0029c084(void* demon) { reinterpret_cast<void (*)(void*)>(0x0029C084u)(demon); }
inline void call_0030ab34() { reinterpret_cast<void (*)()>(0x0030AB34u)(); }
inline s32 call_0030aae0() { return reinterpret_cast<s32 (*)()>(0x0030AAE0u)(); }
inline s32 call_002956ac() { return reinterpret_cast<s32 (*)()>(0x002956ACu)(); }
inline void call_002f66e8() { reinterpret_cast<void (*)()>(0x002F66E8u)(); }
inline s32 call_002a0f88() { return reinterpret_cast<s32 (*)()>(0x002A0F88u)(); }
inline void call_0029c178(u16 id) { reinterpret_cast<void (*)(u16)>(0x0029C178u)(id); }
inline s32 call_002f6524() { return reinterpret_cast<s32 (*)()>(0x002F6524u)(); }
inline void call_00297128() { reinterpret_cast<void (*)()>(0x00297128u)(); }
inline s32 call_002efde0() { return reinterpret_cast<s32 (*)()>(0x002EFDE0u)(); }
inline s32 call_00297674() { return reinterpret_cast<s32 (*)()>(0x00297674u)(); }
inline void call_0030aa98() { reinterpret_cast<void (*)()>(0x0030AA98u)(); }
inline void call_00317f80() { reinterpret_cast<void (*)()>(0x00317F80u)(); }
inline void call_00216d68(void* work) { reinterpret_cast<void (*)(void*)>(0x00216D68u)(work); }
inline u32 call_0033c308(void* skills) { return reinterpret_cast<u32 (*)(void*)>(0x0033C308u)(skills); }
inline u32 call_0033c0c4(void* skills, u32 slot, u16 id) { return reinterpret_cast<u32 (*)(void*, u32, u16)>(0x0033C0C4u)(skills, slot, id); }
inline void call_0029565c(s32 skill_id) { reinterpret_cast<void (*)(s32)>(0x0029565Cu)(skill_id); }
inline void call_002f6620(u32 a0, u32 a1) { reinterpret_cast<void (*)(u32, u32)>(0x002F6620u)(a0, a1); }
inline s32 call_002efe2c() { return reinterpret_cast<s32 (*)()>(0x002EFE2Cu)(); }
inline s32 call_0032303c() { return reinterpret_cast<s32 (*)()>(0x0032303Cu)(); }
inline s32 call_002f65d4() { return reinterpret_cast<s32 (*)()>(0x002F65D4u)(); }
inline s32 call_00295624(u32 handle) { return reinterpret_cast<s32 (*)(u32)>(0x00295624u)(handle); }
inline void call_002954cc(u16 id, s32 a1) { reinterpret_cast<void (*)(u16, s32)>(0x002954CCu)(id, a1); }
inline void call_0030ab00(s32 a0) { reinterpret_cast<void (*)(s32)>(0x0030AB00u)(a0); }
inline s32 call_0030aac0() { return reinterpret_cast<s32 (*)()>(0x0030AAC0u)(); }
inline void call_001cdffc(void* skills) { reinterpret_cast<void (*)(void*)>(0x001CDFFCu)(skills); }
inline u32 call_0033bb28(void* demon) { return reinterpret_cast<u32 (*)(void*)>(0x0033BB28u)(demon); }
inline s32 call_0029c72c() { return reinterpret_cast<s32 (*)()>(0x0029C72Cu)(); }
inline void call_001ce98c(void* work) { reinterpret_cast<void (*)(void*)>(0x001CE98Cu)(work); }
inline void call_002954b8(s32 a0) { reinterpret_cast<void (*)(s32)>(0x002954B8u)(a0); }
inline void call_002b85bc(s32 a0) { reinterpret_cast<void (*)(s32)>(0x002B85BCu)(a0); }

inline u8* ui_elem_at(u8* work, s32 index) {
    return work + 0x20u + static_cast<u32>(index) * kUiElemStride;
}

inline u8* current_unit_slot(u8* work) {
    const u32 idx = read_at<u32>(work, 0xCF78u);
    return work + 0x3654u + idx * kUnitSlotStride;
}

inline void sync_party_exp_snapshots(u8* work) {
    u8* const hero = call_002b66ec();
    write_at<u64>(work, 0xD3A0u, static_cast<u64>(read_at<u32>(hero, 0x30u)) << 12);
    for (s32 i = 0; i < kDemonSlotCount; ++i) {
        u8* const party = call_002a8a08();
        const s8 slot = read_at<s8>(party, 0x90F0u + static_cast<u32>(i));
        if (slot < 0) {
            continue;
        }
        u8* const demon = call_002a89e4(slot);
        const u64 val = demon != nullptr ? (static_cast<u64>(read_at<u32>(demon, 0x30u)) << 12) : 0ULL;
        write_at<u64>(work, 0xD3A8u + static_cast<u32>(slot) * 8u, val);
    }
}

inline void trigger_demon_talk_motion(u8* demon) {
    if (call_002958a0() == 0) {
        call_00295798(read_at<u16>(demon, 0x46u), 1);
        call_00295780(1);
    }
}

inline s32 count_nonzero_slot_skills(const u8* slot_ptr) {
    s32 count = 0;
    for (s32 i = 0; i < 8; ++i) {
        if (read_at<u16>(slot_ptr, 0x608u + static_cast<u32>(i) * 2u) != 0) {
            ++count;
        }
    }
    return count;
}

inline s32 count_empty_demon_skills(u8* demon, s32 max_skills) {
    s32 empty_count = 0;
    for (s32 i = 0; i < max_skills; ++i) {
        if (read_at<u16>(demon, 0x34u + static_cast<u32>(i) * 2u) == 0) {
            ++empty_count;
        }
    }
    return empty_count;
}

inline void compact_slot_skills(u8* slot_ptr) {
    for (s32 i = 0; i < 7; ++i) {
        for (s32 j = i; j < 7; ++j) {
            const u32 off = 0x608u + static_cast<u32>(j) * 2u;
            if (read_at<u16>(slot_ptr, off) == 0) {
                const u16 next = read_at<u16>(slot_ptr, off + 2u);
                if (next != 0) {
                    write_at<u16>(slot_ptr, off, next);
                    write_at<u16>(slot_ptr, off + 2u, 0u);
                }
            }
        }
    }
}

inline void advance_to_next_demon_or_end(u8* work, u8* slot_ptr) {
    if (read_at<u8>(slot_ptr, 0x61Du) != 0) {
        call_00296a18(work, 0xFu);
    } else if (read_at<u8>(slot_ptr, 0x61Cu) != 0) {
        call_00296a18(work, 0x11u);
    } else if (read_at<s32>(slot_ptr, 0x618u) != 1) {
        call_00296a18(work, 0xCu);
    } else if (read_at<u8>(slot_ptr, 0x61Eu) != 0) {
        call_00296a18(work, 0x10u);
    } else {
        call_0029bfec();
        call_002956c0(work);
    }
}

inline void start_demon_status_intro(u8* work) {
    call_0029c768(1);
    const u32 idx = read_at<u32>(work, 0xCF78u);
    u8* const slot_ptr = work + 0x3654u + idx * kUnitSlotStride;
    call_0029db94(slot_ptr + 4, 0, 0);
    u8* const demon = call_002a89e4(read_at<s8>(slot_ptr, 0u));
    call_0029c784(demon, 0);
    call_0029d924(1);
    call_00296a18(work, 0xBu);
}

inline void handle_case_1(u8* work) {
    sync_party_exp_snapshots(work);
    u8* const hero = call_002b66ec();
    write_at<u8>(work, 0xD530u, read_at<u8>(hero, 0x76u));
    for (s32 i = 0; i < kDemonSlotCount; ++i) {
        u8* const party = call_002a8a08();
        const s8 slot = read_at<s8>(party, 0x90F0u + static_cast<u32>(i));
        if (slot >= 0) {
            u8* const demon = call_002a89e4(slot);
            if (demon != nullptr) {
                write_at<u8>(work, 0xD531u + static_cast<u32>(slot), read_at<u8>(demon, 0x48u));
            }
        }
    }
    call_00296718(work);
    call_00296a18(work, 2u);
    call_0029e8e8(1, 0);
    call_0029e8c0(read_at<u32>(work, 0x3650u), 1);

    for (s32 r5 = 0; r5 < 4; ++r5) {
        s32 idx = 0;
        if (r5 > 0) {
            const s8 party_idx = read_at<s8>(call_002a8a08(), 0x9107u + static_cast<u32>(r5));
            if (party_idx < 0) {
                continue;
            }
            idx = static_cast<s32>(read_at<s8>(call_002a8a08(), 0x9107u + static_cast<u32>(r5))) + 1;
        }
        const u32* const exp_ptr = reinterpret_cast<const u32*>(work + 0x35B4u + static_cast<u32>(idx) * 4u);
        u32 rem = *exp_ptr;
        s32 digit_count = 0;
        for (s32 p = 1; p < 1000000; p *= 10) {
            if (rem >= static_cast<u32>(p)) {
                ++digit_count;
            }
        }
        u8* const hdr_tbl = call_002bf6d0(0x28, 0x2E);
        const s32 base_x = read_at<s16>(hdr_tbl, 8u) + (0x54 - 12 * digit_count) / 2;
        s32 drawn = 0;
        s32 div = 1000000;
        s32 pos = 0;
        while (div > 0) {
            if (*exp_ptr >= static_cast<u32>(div)) {
                const s32 elem_idx = 7 * r5 - pos + 0x24;
                const u32 digit = call_002c615c(rem, static_cast<u32>(div));
                u8* const elem = ui_elem_at(work, elem_idx);
                call_002b90e0(elem, digit + 0x80Cu);
                rem -= digit * static_cast<u32>(div);
                u8* const row_tbl = call_002bf6d0(0x28, r5 + 0x30);
                call_002b2808(elem, read_at<s16>(row_tbl, 8u), read_at<s16>(row_tbl, 10u));
                u8* const pos_tbl = call_002bf6d0(0x28, 0x2E);
                const u8* const coord_ptr = *reinterpret_cast<const u8* const*>(pos_tbl + 0xCu);
                const s16 x = static_cast<s16>(base_x + 12 * drawn + read_at<s16>(coord_ptr, 0u) / 2);
                const s16 y = static_cast<s16>(read_at<u16>(pos_tbl, 10u) + read_at<s16>(coord_ptr, 2u) / 2);
                call_00296690(elem, x, y);
                ++drawn;
            }
            div /= 10;
            ++pos;
        }
    }

    const u8 mode = read_at<u8>(work, 0x3560u);
    if (mode == 0u || mode == 2u) {
        call_002a0640(0x0100003Cu, 0, 0x3C);
    }
}

inline void handle_case_5(u8* work) {
    call_00296390(work);
    call_002961f8(work);
    u8* hero = call_002b66ec();
    u8* const done_arr = work + 0xD517u;
    done_arr[0] = 0u;

    if (read_at<u8>(work, 0xD4FEu) != 0u) {
        const s16 timer = static_cast<s16>(read_at<u16>(work, 0xD4CCu) + 1u);
        write_at<s16>(work, 0xD4CCu, timer);
        call_002bf9f0(work + 0x1FD8u);
        if (timer > 0x1E) {
            write_at<u8>(work, 0xD4FEu, 0u);
            write_at<u64>(work, 0xD3A0u, 0ULL);
            write_at<u8>(work, 0xD554u, 0u);
            write_at<s16>(work, 0xD4CCu, 0);
        }
    } else {
        const u64 gain64 = static_cast<u64>(read_at<u32>(work, 0x35B4u)) << 12;
        const u64 cur_exp64 = read_at<u64>(work, 0xD2D8u);
        if (cur_exp64 >= gain64) {
            done_arr[0] = 1u;
        } else {
            u64 step = gain64 / 60ULL;
            if (cur_exp64 + step >= gain64) {
                step = gain64 - cur_exp64;
            }
            const u64 new_snap = read_at<u64>(work, 0xD3A0u) + step;
            write_at<u64>(work, 0xD3A0u, new_snap);
            write_at<u64>(work, 0xD2D8u, cur_exp64 + step);

            const s32 cur_lv = static_cast<s32>(read_at<u8>(hero, 0x76u)) + read_at<s16>(work, 0xD49Au);
            const u64 req64 = static_cast<u64>(call_002961cc(cur_lv)) << 12;
            if (cur_lv >= kMaxLevel) {
                write_at<u8>(work, 0xD4FEu, 0u);
                write_at<u64>(work, 0xD3A0u, 0ULL);
                write_at<s16>(work, 0xD4CCu, 0);
                done_arr[0] = 1u;
            } else if (new_snap >= req64) {
                write_at<s16>(hero, 0x72u, 0);
                const u64 rem = new_snap - req64;
                write_at<u64>(work, 0xD3A0u, req64);
                write_at<u64>(work, 0xD2D8u, (cur_exp64 + step) - rem);
                write_at<s16>(work, 0xD49Au, static_cast<s16>(read_at<u16>(work, 0xD49Au) + 1u));
                write_at<u8>(work, 0xD4FEu, 1u);
                if (read_at<s16>(work, 0xCF96u) < 0) {
                    const u16 idx = read_at<u16>(work, 0xCFCAu);
                    write_at<s16>(work, 0xCF96u, static_cast<s16>(idx));
                    write_at<u16>(work, 0xCFCAu, static_cast<u16>(idx + 1u));
                }
                if (read_at<u8>(work, 0xD554u) == 0u) {
                    call_002b91c4(0x0100017Eu);
                    write_at<u8>(work, 0xD55Cu, 1u);
                }
                write_at<u8>(work, 0xD554u, 1u);
                u8* const elem = work + 0x1FD8u;
                call_002bf030(elem, 2);
                call_002b90e0(elem, 0x1Au);
                call_00296154(elem, 0x28, 0x2F);
                u8* const tbl = call_002bf6d0(0x28, 0x30);
                call_00296690(elem, read_at<s16>(tbl, 8u), read_at<s16>(tbl, 10u));
            }
        }
    }

    for (s32 r7 = 0; r7 < kDemonSlotCount; ++r7) {
        if (read_at<u32>(work, 0x35B4u + static_cast<u32>(r7) * 4u) == 0u) {
            done_arr[r7] = 1u;
        }
        const s8 slot = read_at<s8>(call_002a8a08(), 0x90F0u + static_cast<u32>(r7));
        if (slot < 0) {
            write_at<u8>(work, 0xD518u + static_cast<u32>(r7), 1u);
            continue;
        }
        const u32 uslot = static_cast<u32>(slot);
        write_at<u8>(work, 0xD518u + uslot, 0u);
        u8* const demon = call_002a89e4(slot);
        if (demon == nullptr) {
            continue;
        }
        if (read_at<u8>(work, 0xD4FFu + uslot) != 0u) {
            const s32 lv = static_cast<s32>(read_at<u8>(demon, 0x48u)) + read_at<s16>(work, 0xD49Cu + uslot * 2u);
            const u32 req = call_002960c8(read_at<u16>(demon, 0x46u), lv, read_at<s8>(work, 0xD531u + uslot));
            write_at<u64>(work, 0xD3A8u + uslot * 8u, static_cast<u64>(req) << 12);
            const s16 timer = static_cast<s16>(read_at<u16>(work, 0xD4CEu + uslot * 2u) + 1u);
            write_at<s16>(work, 0xD4CEu + uslot * 2u, timer);
            call_002bf9f0(work + 0x2064u + uslot * kUiElemStride);
            if (timer > 0x1E) {
                write_at<u8>(work, 0xD4FFu + uslot, 0u);
                write_at<u64>(work, 0xD3A8u + uslot * 8u, 0ULL);
                write_at<s16>(work, 0xD4CEu + uslot * 2u, 0);
                write_at<u8>(work, 0xD554u, 0u);
            }
        } else {
            const u64 gain64 = static_cast<u64>(read_at<u32>(work, 0x35B8u + uslot * 4u)) << 12;
            const u64 cur_exp64 = read_at<u64>(work, 0xD2E0u + uslot * 8u);
            if (cur_exp64 >= gain64) {
                write_at<u8>(work, 0xD518u + uslot, 1u);
                continue;
            }
            u64 step = gain64 / 60ULL;
            if (cur_exp64 + step >= gain64) {
                step = gain64 - cur_exp64;
            }
            const u64 new_snap = read_at<u64>(work, 0xD3A8u + uslot * 8u) + step;
            write_at<u64>(work, 0xD3A8u + uslot * 8u, new_snap);
            write_at<u64>(work, 0xD2E0u + uslot * 8u, cur_exp64 + step);

            const s32 lv = static_cast<s32>(read_at<u8>(demon, 0x48u)) + read_at<s16>(work, 0xD49Cu + uslot * 2u);
            if (lv >= kMaxLevel) {
                write_at<u8>(work, 0xD4FFu + uslot, 0u);
                write_at<u64>(work, 0xD3A8u + uslot * 8u, 0ULL);
                write_at<s16>(work, 0xD4CEu + uslot * 2u, 0);
                write_at<u8>(work, 0xD518u + uslot, 1u);
                continue;
            }
            const u64 req64 = static_cast<u64>(call_002960c8(read_at<u16>(demon, 0x46u), lv, read_at<s8>(work, 0xD531u + uslot))) << 12;
            if (new_snap >= req64) {
                write_at<s16>(demon, 0x44u, 0);
                const u64 rem = new_snap - req64;
                write_at<u64>(work, 0xD2E0u + uslot * 8u, (cur_exp64 + step) - rem);
                write_at<u64>(work, 0xD3A8u + uslot * 8u, req64);
                write_at<s16>(work, 0xD49Cu + uslot * 2u, static_cast<s16>(read_at<u16>(work, 0xD49Cu + uslot * 2u) + 1u));
                write_at<u8>(work, 0xD4FFu + uslot, 1u);
                const u32 ord_off = 0xCF96u + (uslot + 1u) * 2u;
                if (read_at<s16>(work, ord_off) < 0) {
                    const u16 idx = read_at<u16>(work, 0xCFCAu);
                    write_at<s16>(work, ord_off, static_cast<s16>(idx));
                    write_at<u16>(work, 0xCFCAu, static_cast<u16>(idx + 1u));
                }
                if (read_at<u8>(work, 0xD554u) == 0u) {
                    call_002b91c4(0x0100017Eu);
                    write_at<u8>(work, 0xD55Cu, 1u);
                }
                write_at<u8>(work, 0xD554u, 1u);
                u8* const elem = work + 0x2064u + uslot * kUiElemStride;
                if (call_00296020(demon) != 0) {
                    s32 p_slot = 0;
                    for (; p_slot < 3; ++p_slot) {
                        if (read_at<s8>(call_002a8a08(), 0x9108u + static_cast<u32>(p_slot)) == slot) {
                            break;
                        }
                    }
                    call_002bf030(elem, 2);
                    call_002b90e0(elem, 0x1Au);
                    call_00296154(elem, 0x28, 0x2F);
                    u8* const tbl = call_002bf6d0(0x28, 0x31 + p_slot);
                    call_00296690(elem, read_at<s16>(tbl, 8u), read_at<s16>(tbl, 10u));
                } else {
                    s32 stock_pos = 0;
                    for (s32 k = 0; k < kDemonSlotCount; ++k) {
                        const s8 s = read_at<s8>(call_002a8a08(), 0x90F0u + static_cast<u32>(k));
                        if (s >= 0 && call_00296020(call_002a89e4(s)) == 0) {
                            if (s == slot) {
                                break;
                            }
                            ++stock_pos;
                        }
                    }
                    call_002bf030(elem, 3);
                    call_002b90e0(elem, 0x62u);
                    call_00296154(elem, 0x28, 0x67);
                    u8* const tbl = call_002bf6d0(0x28, 0x68 + stock_pos);
                    call_00296690(elem, read_at<s16>(tbl, 8u), read_at<s16>(tbl, 10u));
                }
            }
        }
    }

    call_00296718(work);
    s32 all_done = 1;
    for (s32 i = 0; i < kUnitSlotCount; ++i) {
        if (done_arr[i] == 0u) {
            all_done = 0;
        }
    }
    if (read_at<u8>(work, 0xD55Du) == 0u) {
        write_at<u32>(work, 0xD558u, call_002bf9e8(0x0100017Du));
        write_at<u8>(work, 0xD55Du, 1u);
    }

    const bool skip_pressed = (call_002c1830(0, 1) != 0) || (call_002c1830(1, 1) != 0);
    if (skip_pressed) {
        all_done = 1;
        for (s32 i = 0; i < kUnitSlotCount; ++i) {
            write_at<s16>(work, 0xD49Au + static_cast<u32>(i) * 2u, 0);
            write_at<u8>(work, 0xD4FEu + static_cast<u32>(i), 0u);
            write_at<s16>(work, 0xD4CCu + static_cast<u32>(i) * 2u, 0x1E);
        }
    }
    if (all_done != 0) {
        call_00295fcc(read_at<u32>(work, 0xD558u));
    } else {
        return;
    }

    // Finalize hero EXP & level-ups
    hero = call_002b66ec();
    const u32 new_hero_exp = read_at<u32>(hero, 0x30u) + read_at<u32>(work, 0x35B4u);
    write_at<u32>(hero, 0x30u, new_hero_exp);
    s32 hero_lv_up = call_003c2010(read_at<u8>(hero, 0x76u), reinterpret_cast<u32*>(hero + 0x30u));
    if (call_00295fac(1) != 0 || call_00295fac(2) != 0 || call_00295fac(10) != 0) {
        hero_lv_up = 0;
        write_at<u32>(hero, 0x30u, new_hero_exp);
    }

    u8* const slot0 = work + 0x3654u;
    call_002c4b30(slot0 + 4, 0x8Cu);
    write_at<u32>(work, 0x3C5Cu, 0u);
    write_at<u32>(work, 0x3C60u, 0u);
    write_at<u32>(work, 0x3C64u, 0u);
    write_at<u32>(work, 0x3C68u, 0u);
    write_at<u8>(work, 0x3C71u, 0u);
    write_at<u8>(work, 0x3C72u, 0u);
    write_at<u8>(work, 0x3C70u, 0u);
    write_at<u32>(work, 0x3C6Cu, 0u);
    write_at<u8>(slot0, 0u, 0x7Fu);
    call_002bcf58(slot0 + 4, hero, 0x8Cu);

    const u32 cur_val = call_00295f90();
    write_at<u32>(work, 0xD54Cu, cur_val);
    write_at<u32>(work, 0xD550u, cur_val << 12);
    if (hero_lv_up != 0) {
        write_at<u8>(slot0, 0u, 0xFFu);
        call_003c1d40(hero, static_cast<s8>(hero_lv_up));
        write_at<s32>(work, 0xCFCCu, hero_lv_up * 5);
        write_at<s32>(work, 0xCFD0u, hero_lv_up * 5);
        write_at<u16>(work, 0x36CAu, 0u);
    }
    if (read_at<u8>(hero, 0x76u) >= kMaxLevel) {
        write_at<u32>(hero, 0x30u, 0u);
    }

    // Finalize demon EXP & level-ups
    u8* const party = call_002a8a08();
    for (s32 i = 0; i < kDemonSlotCount; ++i) {
        u8* const slot_i = work + 0x3C74u + static_cast<u32>(i) * kUnitSlotStride;
        call_002c4b30(slot_i + 4, 0x8Cu);
        write_at<u32>(slot_i, 0x608u, 0u);
        write_at<u32>(slot_i, 0x60Cu, 0u);
        write_at<u32>(slot_i, 0x610u, 0u);
        write_at<u32>(slot_i, 0x614u, 0u);
        write_at<u8>(slot_i, 0x61Cu, 0u);
        write_at<u8>(slot_i, 0x61Du, 0u);
        write_at<u8>(slot_i, 0x61Eu, 0u);
        write_at<u32>(slot_i, 0x618u, 0u);
        write_at<u8>(slot_i, 0u, 0x7Fu);

        const s8 d_idx = read_at<s8>(party, 0x90F0u + static_cast<u32>(i));
        if (d_idx < 0) {
            continue;
        }
        const u32 ud_idx = static_cast<u32>(d_idx);
        u8* const demon = call_002a89e4(d_idx);
        const u32 gain = read_at<u32>(work, 0x35B8u + ud_idx * 4u);
        const u32 new_d_exp = read_at<u32>(demon, 0x30u) + gain;
        write_at<u32>(demon, 0x30u, new_d_exp);
        s32 d_lv_up = call_003c1e6c(read_at<u16>(demon, 0x46u), read_at<u8>(demon, 0x48u));
        if (call_0029ee4c(demon, 1) != 0 || call_0029ee4c(demon, 2) != 0 || call_0029ee4c(demon, 10) != 0) {
            d_lv_up = 0;
            write_at<u32>(demon, 0x30u, new_d_exp);
        }
        if (d_lv_up == 0 && (read_at<u8>(work, 0xD641u) != 0u || read_at<u8>(work, 0xD642u) != 0u)) {
            const u32 reverted = read_at<u32>(demon, 0x30u) - gain;
            write_at<u32>(demon, 0x30u, reverted);
            const u32 bonus = call_00295f04(read_at<u16>(demon, 0x46u), read_at<u8>(demon, 0x48u));
            write_at<u32>(demon, 0x30u, reverted + bonus);
            d_lv_up = call_003c1e6c(read_at<u16>(demon, 0x46u), read_at<u8>(demon, 0x48u));
        }
        call_002bcf58(slot_i + 4, demon, 0x604u);
        if (d_lv_up != 0) {
            write_at<u8>(slot_i, 0u, static_cast<u8>(d_idx));
            const s32 lv_arg = static_cast<s8>(d_lv_up);
            if (call_003c2254(demon) != 0) {
                if (read_at<u8>(demon, 0x4Bu) == 0u) {
                    write_at<u8>(slot_i, 0x61Cu, 1u);
                } else {
                    write_at<u8>(work, 0xCF7Cu + ud_idx, 1u);
                }
            }
            call_003c2538(demon, lv_arg);
            write_at<u32>(slot_i, 0x618u, call_0033c074(demon));
            if (call_0033ba6c(demon, lv_arg, 0) != 0) {
                write_at<u8>(slot_i, 0x61Du, 1u);
            }
            if (call_0033b9d4(demon, lv_arg, 0) != 0) {
                write_at<u8>(slot_i, 0x61Eu, 1u);
            }
            write_at<u16>(work, 0x3CBCu + static_cast<u32>(i) * kUnitSlotStride, 0u);
        }
        if (read_at<u8>(work, 0xD641u) != 0u && call_0033ba6c(demon, 1, 1) != 0) {
            write_at<u8>(slot_i, 0x61Du, 1u);
        }
        if (read_at<u8>(work, 0xD642u) != 0u && call_0033b9d4(demon, 1, 1) != 0) {
            write_at<u8>(slot_i, 0x61Eu, 1u);
        }
        if (read_at<u8>(demon, 0x48u) >= kMaxLevel) {
            write_at<u32>(demon, 0x30u, 0u);
        }
    }

    call_00295eac(read_at<u32>(work, 0x3650u));
    call_002c3b48(work + 0xD49Au, 0x32u);
    sync_party_exp_snapshots(work);
    call_00296718(work);

    write_at<u32>(work, 0xCF74u, 0u);
    write_at<u32>(work, 0xCF78u, 0u);
    call_qsort_thumb(work + 0x3654u, static_cast<u32>(kUnitSlotCount), kUnitSlotStride, kDemonSortCmpAddr);
    for (s32 i = 0; i < kUnitSlotCount; ++i) {
        if (read_at<u8>(work, 0x3654u + static_cast<u32>(i) * kUnitSlotStride) == 0x7Fu) {
            break;
        }
        write_at<s32>(work, 0xCF74u, read_at<s32>(work, 0xCF74u) + 1);
    }
    if (read_at<u8>(work, 0xD55Cu) == 0u && read_at<s32>(work, 0xCF74u) != 0) {
        call_002b91c4(0x0100017Eu);
    }
    call_00296a18(work, 6u);
}

inline void handle_case_11(u8* work) {
    u8* const slot_ptr = current_unit_slot(work);
    const s8 slot = read_at<s8>(slot_ptr, 0u);
    u8* const demon = call_002a89e4(slot);
    u32* const sub_ptr = reinterpret_cast<u32*>(work + 0x3534u);

    switch (*sub_ptr) {
    case 0: {
        call_002959c4();
        call_0029c6c4(1);
        call_002a0f68(1);
        u8 buf10[40];
        const u16 id = read_at<u16>(demon, 0x46u);
        call_002bf86c(buf10, call_002bd25c(id));
        call_00295904(8, buf10);
        call_002bf86c(buf10, call_002bd020(id, 1));
        call_00295904(0x10, buf10);

        const s32 race_id = read_at<s8>(call_002b9364(id), 0x30u);
        void* const tbl = call_002c0ec4(0x25, 0);
        u8* payload = call_002c0e9c(tbl);
        const u32 rows = call_002c0e4c(tbl);
        u32 row_idx = 0;
        for (; row_idx < rows; ++row_idx) {
            if (read_at<s8>(payload, 0u) == race_id) {
                break;
            }
            payload += 0x20;
        }
        if (row_idx >= rows) {
            payload = nullptr;
        }
        char mbm_buf[64];
        call_002be7fc(mbm_buf, "battle/DevilMsg/%s.mbm", reinterpret_cast<const char*>(payload + 1));
        const u32 mbm = call_002c5e2c(mbm_buf);
        write_at<u32>(work, 0x3578u, mbm);
        write_at<u32>(work, 0x3574u, call_002972f8(read_at<u32>(work, 0x3570u), mbm));
        call_0029f088(0x18, static_cast<s32>(read_at<u8>(demon, 0x48u)) - static_cast<s32>(read_at<u8>(slot_ptr, 0x4Cu)), -1, 0);
        *sub_ptr += 1u;
        [[fallthrough]];
    }
    case 1:
        if (call_002958e0() != 0 && call_002971e4(read_at<u32>(work, 0x3568u), 2) != 0) {
            *sub_ptr += 1u;
        }
        break;
    case 2:
        if (call_0019dfbc(read_at<u32>(work, 0x3568u)) == 2) {
            call_002a0f68(0);
            *sub_ptr += 1u;
            u16 ids[8];
            s32 out_cnt = 0;
            for (s32 i = 0; i < 8; ++i) {
                const u16 sid = read_at<u16>(slot_ptr, 0x608u + static_cast<u32>(i) * 2u);
                if (sid != 0u) {
                    ids[out_cnt++] = sid;
                    out_cnt = static_cast<s8>(out_cnt);
                }
            }
            call_002efe48(ids);
        }
        break;
    case 3:
        call_0029c768(0);
        call_0029db94(demon, 0, 0);
        if (count_nonzero_slot_skills(slot_ptr) > 0) {
            if (count_empty_demon_skills(demon, call_0029cb94(demon)) > 0) {
                call_00296a18(work, 0xDu);
            } else {
                call_00296a18(work, 0xEu);
            }
        } else {
            call_0029f10c(0, 0x323232FFu);
            if (read_at<u8>(work, 0xCF7Cu + static_cast<u32>(slot)) != 0u) {
                call_0029ccf8();
                *sub_ptr += 1u;
            } else {
                *sub_ptr = 0xAu;
            }
        }
        break;
    case 4:
        if (call_002958bc() != 0) {
            trigger_demon_talk_motion(demon);
            call_002971e4(read_at<u32>(work, 0x3574u), 7);
            *sub_ptr += 1u;
        }
        break;
    case 5:
        if (call_0019dfbc(read_at<u32>(work, 0x3574u)) == 2) {
            *sub_ptr = 0xAu;
        }
        break;
    case 10:
        call_0029c6c4(0);
        advance_to_next_demon_or_end(work, slot_ptr);
        break;
    default:
        break;
    }
}

inline void handle_case_13(u8* work) {
    u8* const slot_ptr = current_unit_slot(work);
    u8* const demon = call_002a89e4(read_at<s8>(slot_ptr, 0u));
    u32* const sub_ptr = reinterpret_cast<u32*>(work + 0x3534u);

    switch (*sub_ptr) {
    case 0:
        call_0029ccf8();
        *sub_ptr += 1u;
        break;
    case 1:
        if (call_002958bc() != 0) {
            trigger_demon_talk_motion(demon);
            call_002971e4(read_at<u32>(work, 0x3574u), 5);
            *sub_ptr += 1u;
        }
        break;
    case 2:
        if (call_0019dfbc(read_at<u32>(work, 0x3574u)) == 2) {
            call_002efea4();
            call_002bf9e8(0x01000179u);
            *sub_ptr += 1u;
        }
        break;
    case 3:
        if (call_002efe0c() != 0) {
            const s32 max_skills = call_0029cb94(demon);
            for (s32 i = 0; i < max_skills; ++i) {
                if (read_at<u16>(demon, 0x34u + static_cast<u32>(i) * 2u) == 0u) {
                    write_at<u16>(demon, 0x34u + static_cast<u32>(i) * 2u, read_at<u16>(slot_ptr, 0x608u));
                    break;
                }
            }
            write_at<u16>(slot_ptr, 0x608u, 0u);
            compact_slot_skills(slot_ptr);
            const s32 rem_skills = count_nonzero_slot_skills(slot_ptr);
            call_0029c950(demon);
            call_00295760(demon);
            if (rem_skills > 0) {
                if (count_empty_demon_skills(demon, max_skills) > 0) {
                    *sub_ptr = 2u;
                } else {
                    call_00296a18(work, 0xEu);
                }
            } else {
                call_002d9618();
                call_002b8b78(0xE0u);
                *sub_ptr += 1u;
                call_0029c6c4(0);
            }
            call_0029c084(demon);
        }
        break;
    case 4:
        if (call_002c1830(0, 1) != 0) {
            call_0029f10c(0, 0x323232FFu);
            if (read_at<u8>(slot_ptr, 0x61Du) != 0) {
                call_00296a18(work, 0xFu);
            } else if (read_at<u8>(slot_ptr, 0x61Cu) != 0) {
                call_00296a18(work, 0x11u);
            } else if (read_at<s32>(slot_ptr, 0x618u) != 1) {
                call_00296a18(work, 0xCu);
            } else if (read_at<u8>(slot_ptr, 0x61Eu) != 0) {
                call_00296a18(work, 0x10u);
            } else {
                call_0029bfec();
                if (call_002956c0(work) != 0) {
                    *sub_ptr += 1u;
                }
            }
            call_002bc200(0x0100016Du);
        }
        break;
    case 5:
        if (call_0029e398() != 0) {
            start_demon_status_intro(work);
        }
        break;
    default:
        break;
    }
}

inline void handle_case_14(u8* work) {
    u8* const slot_ptr = current_unit_slot(work);
    u8* const demon = call_002a89e4(read_at<s8>(slot_ptr, 0u));
    u32* const sub_ptr = reinterpret_cast<u32*>(work + 0x3534u);

    switch (*sub_ptr) {
    case 0:
        call_0029ccf8();
        *sub_ptr += 1u;
        break;
    case 1:
        if (call_002958bc() != 0) {
            trigger_demon_talk_motion(demon);
            call_002971e4(read_at<u32>(work, 0x3574u), 5);
            *sub_ptr += 1u;
        }
        break;
    case 2:
        if (call_0019dfbc(read_at<u32>(work, 0x3574u)) == 2) {
            call_002971e4(read_at<u32>(work, 0x3574u), 6);
            call_0030ab34();
            call_0029c6c4(0);
            call_002b8b78(0x67u);
            *sub_ptr = 6u;
        }
        break;
    case 3:
        if (call_0030aae0() != 0) {
            const s32 max_skills = call_0029cb94(demon);
            const s32 sel = call_002956ac();
            if (sel < max_skills) {
                write_at<u16>(demon, 0x34u + static_cast<u32>(sel) * 2u, read_at<u16>(slot_ptr, 0x608u));
            }
            write_at<u16>(slot_ptr, 0x608u, 0u);
            compact_slot_skills(slot_ptr);
            if (count_nonzero_slot_skills(slot_ptr) > 0) {
                call_002971e4(read_at<u32>(work, 0x3574u), 6);
                call_0030ab34();
                *sub_ptr = 6u;
            } else {
                call_002f66e8();
                *sub_ptr += 1u;
            }
            call_0029c6c4(0);
            call_0029c950(demon);
            call_00295760(demon);
            call_0029c084(demon);
        }
        break;
    case 4:
        if (call_002a0f88() != 0) {
            if (read_at<u8>(work, 0xD640u) != 0u) {
                call_0029c178(read_at<u16>(demon, 0x46u));
                write_at<u8>(work, 0xD640u, 0u);
            }
            call_0029f10c(0, 0x323232FFu);
            if (read_at<u32>(work, 0x3530u) == 0xCu) {
                call_0029bfec();
                if (call_002956c0(work) != 0) {
                    *sub_ptr += 1u;
                }
            } else if (read_at<u8>(slot_ptr, 0x61Du) != 0) {
                call_00296a18(work, 0xFu);
            } else if (read_at<u8>(slot_ptr, 0x61Cu) != 0) {
                call_00296a18(work, 0x11u);
            } else if (read_at<s32>(slot_ptr, 0x618u) != 1) {
                call_00296a18(work, 0xCu);
            } else if (read_at<u8>(slot_ptr, 0x61Eu) != 0) {
                call_00296a18(work, 0x10u);
            } else {
                call_0029bfec();
                if (call_002956c0(work) != 0) {
                    *sub_ptr += 1u;
                }
            }
        }
        break;
    case 5:
        if (call_0029e398() != 0) {
            start_demon_status_intro(work);
        }
        break;
    case 6:
        call_0019dfbc(read_at<u32>(work, 0x3574u));
        if (call_002f6524() != 0) {
            call_00297128();
            call_002b8b78(0x9Au);
            *sub_ptr = 7u;
        }
        break;
    case 7:
        if (call_002a0f88() != 0) {
            const s32 sel = call_002956ac();
            const s32 max_idx = call_002efde0();
            call_002971e4(read_at<u32>(work, 0x3568u), (sel == max_idx) ? 0xA : 9);
            *sub_ptr = 8u;
        }
        break;
    case 8:
        if (call_0019dfbc(read_at<u32>(work, 0x3568u)) == 2) {
            call_0029c6c4(0);
            if (call_00297674() != 0) {
                *sub_ptr = 6u;
                call_002971e4(read_at<u32>(work, 0x3574u), 6);
                call_0030aa98();
                call_002b8b78(0x67u);
            } else {
                call_00317f80();
                *sub_ptr = 3u;
                call_002b8b78(0x67u);
            }
        }
        break;
    default:
        break;
    }
}

inline void handle_case_15(u8* work) {
    u8* const slot_ptr = current_unit_slot(work);
    u8* const demon = call_002a89e4(read_at<s8>(slot_ptr, 0u));
    u32* const sub_ptr = reinterpret_cast<u32*>(work + 0x3534u);

    switch (*sub_ptr) {
    case 0: {
        const u32 slot_idx = call_0033c308(demon + 0x34u);
        write_at<u32>(work, 0xD038u, slot_idx);
        const u32 new_skill = call_0033c0c4(demon + 0x34u, slot_idx, read_at<u16>(demon, 0x46u));
        write_at<u32>(work, 0xD03Cu, new_skill);
        if (new_skill == 0u) {
            *sub_ptr = 100u;
        } else {
            call_0029565c(static_cast<s16>(new_skill));
            call_0029ccf8();
            *sub_ptr += 1u;
        }
        break;
    }
    case 1:
        if (call_002958bc() != 0) {
            trigger_demon_talk_motion(demon);
            call_002971e4(read_at<u32>(work, 0x3574u), 8);
            call_002f6620(read_at<u32>(work, 0xD038u), read_at<u32>(work, 0xD03Cu));
            *sub_ptr += 1u;
            write_at<u32>(work, 0x3544u, 0u);
        }
        break;
    case 2:
        call_0019dfbc(read_at<u32>(work, 0x3574u));
        if (read_at<s32>(work, 0x3544u) > 0x20) {
            if (call_002c1830(0, 1) != 0 || call_002efe2c() != 0) {
                if (call_0032303c() != read_at<s32>(work, 0xD038u) && call_002f65d4() == 0) {
                    call_002bc200(0x0100016Eu);
                } else {
                    call_0029c6c4(1);
                    call_00297128();
                    call_002b8b78(0x9Au);
                    call_002971e4(read_at<u32>(work, 0x3568u), 7);
                    write_at<u32>(work, 0xD048u, call_002bf9e8(0x0100016Du));
                    *sub_ptr = 0x14u;
                }
            } else if (call_002c1830(0xA, 1) != 0) {
                call_0029c6c4(1);
                call_00297128();
                call_002b8b78(0x9Au);
                call_002971e4(read_at<u32>(work, 0x3568u), 8);
                write_at<u32>(work, 0xD048u, call_002bf9e8(0x0100016Eu));
                *sub_ptr = 0x15u;
            }
        }
        break;
    case 3:
    case 10:
        if (call_00295624(read_at<u32>(work, 0xD048u)) == 0) {
            *sub_ptr += 1u;
        }
        break;
    case 4:
        if (call_002a0f88() != 0) {
            call_0029c6c4(1);
            call_002971e4(read_at<u32>(work, 0x3574u), 0xA);
            call_002954cc(read_at<u16>(demon, 0x46u), 0);
            *sub_ptr += 1u;
        }
        break;
    case 5:
        if (call_0019dfbc(read_at<u32>(work, 0x3574u)) == 2) {
            call_0030ab00(1);
            call_002b91c4(0x0100017Au);
            *sub_ptr += 1u;
        }
        break;
    case 6:
        if (call_0030aac0() != 0) {
            call_0029c6c4(0);
            write_at<u16>(demon, 0x34u + read_at<u32>(work, 0xD038u) * 2u, static_cast<u16>(read_at<u32>(work, 0xD03Cu)));
            call_001cdffc(demon + 0x34u);
            *sub_ptr = 99u;
        }
        break;
    case 11:
        if (call_002a0f88() != 0) {
            call_0029c6c4(1);
            call_002971e4(read_at<u32>(work, 0x3574u), 0xB);
            call_002954cc(read_at<u16>(demon, 0x46u), 3);
            call_0030ab00(0);
            *sub_ptr += 1u;
        }
        break;
    case 12:
        if (call_0019dfbc(read_at<u32>(work, 0x3574u)) == 2 && call_0030aac0() != 0) {
            call_0029c6c4(0);
            *sub_ptr = 100u;
        }
        break;
    case 20:
        if (call_0019dfbc(read_at<u32>(work, 0x3568u)) == 2) {
            call_0029c6c4(0);
            *sub_ptr = (call_00297674() != 0) ? 10u : 3u;
            call_002b8b78(0x65u);
        }
        break;
    case 21:
        if (call_0019dfbc(read_at<u32>(work, 0x3568u)) == 2) {
            call_0029c6c4(0);
            if (call_00297674() != 0) {
                *sub_ptr = 2u;
                call_002971e4(read_at<u32>(work, 0x3574u), 8);
                call_002b8b78(0x68u);
            } else {
                *sub_ptr = 10u;
                call_002b8b78(0x65u);
            }
        }
        break;
    case 99:
        *sub_ptr = 100u;
        break;
    case 100:
        call_0029c6c4(0);
        call_0029c950(demon);
        call_00295760(demon);
        if (read_at<u8>(slot_ptr, 0x61Cu) != 0) {
            call_00296a18(work, 0x11u);
        } else if (read_at<s32>(slot_ptr, 0x618u) != 1) {
            call_002954b8(0);
            call_00296a18(work, 0xCu);
        } else if (read_at<u8>(slot_ptr, 0x61Eu) != 0) {
            call_00296a18(work, 0x10u);
        } else {
            call_0029bfec();
            call_002956c0(work);
        }
        break;
    default:
        break;
    }
}

inline void handle_case_18(u8* work) {
    u32* const sub_ptr = reinterpret_cast<u32*>(work + 0x3534u);
    switch (*sub_ptr) {
    case 0: {
        u8* const hero = call_002b66ec();
        const u32 idx = read_at<u32>(work, 0xCF78u);
        const u8 prev_lv = read_at<u8>(work, 0x36CEu + idx * kUnitSlotStride);
        const s32 pts = (static_cast<s32>(read_at<u8>(hero, 0x76u)) - static_cast<s32>(prev_lv)) * 10;
        call_0029f088(0x18, pts, -1, 0);
        call_002bdac0(work + 0x598u, 0, 0);
        *sub_ptr += 1u;
        [[fallthrough]];
    }
    case 1:
        call_002b9220(work + 0x598u, 0);
        if (read_at<s8>(work, 0x598u + 0x8Au) != 0) {
            if (call_002971e4(read_at<u32>(work, 0x3568u), 1) != 0) {
                *sub_ptr += 1u;
                write_at<u32>(work, 0xD558u, call_002bf9e8(0x0100017Du));
                write_at<u8>(work, 0xD55Du, 1u);
            }
        }
        break;
    case 2: {
        call_0019dfbc(read_at<u32>(work, 0x3568u));
        const u32 cur = call_00295f90();
        const u32 prev = read_at<u32>(work, 0xD54Cu);
        const u64 inc = (static_cast<u64>(cur - prev) << 12) / 20ULL;
        const u32 new_gauge = read_at<u32>(work, 0xD550u) + static_cast<u32>(inc);
        write_at<u32>(work, 0xD550u, new_gauge);
        const u64 target64 = static_cast<u64>(call_00295f90()) << 12;
        if (static_cast<u64>(new_gauge) >= target64) {
            write_at<u32>(work, 0xD550u, call_00295f90() << 12);
            if (read_at<u8>(work, 0xD55Du) != 0u) {
                call_00295fcc(read_at<u32>(work, 0xD558u));
                write_at<u8>(work, 0xD55Du, 0u);
            }
        }
        if (call_002a0f88() != 0) {
            if (read_at<u8>(work, 0xD55Du) != 0u) {
                call_00295fcc(read_at<u32>(work, 0xD558u));
                write_at<u8>(work, 0xD55Du, 0u);
            }
            write_at<u32>(work, 0xD550u, call_00295f90() << 12);
            call_002bdac0(work + 0x598u, 1, 0);
            *sub_ptr += 1u;
        }
        break;
    }
    case 3:
        if (call_002bf9f0(work + 0x598u) != 0) {
            *sub_ptr += 1u;
        }
        break;
    case 4:
        if (call_002a0f88() != 0) {
            const u32 next_idx = read_at<u32>(work, 0xCF78u) + 1u;
            write_at<u32>(work, 0xCF78u, next_idx);
            if (read_at<u32>(work, 0xCF74u) == next_idx) {
                call_00296a18(work, 0x14u);
            } else {
                call_0029a3c4(6);
                start_demon_status_intro(work);
            }
        }
        break;
    default:
        break;
    }
}

} // namespace

extern "C" s32 h18_0018bfec_candidate(void* task_ctx) {
    (void)task_ctx;
    u8* const work = get_result_work();
    if (work == nullptr || call_00296cbc(work) == 0) {
        return 0;
    }

    call_002bf9f0(work + 0x3F4u);
    call_002bf9f0(work + 0x480u);

    switch (read_at<u32>(work, 0x352Cu)) {
    case 0:
        if (call_002034ac() != 0) {
            call_00308c7c();
            call_0030f518();
            call_00296bd8();
            call_00296a18(work, 1u);
        }
        break;
    case 1:
        handle_case_1(work);
        break;
    case 2: {
        call_00296528(work + 0x20u, 0, 0);
        const s32 step = read_at<s32>(work, 0x3544u);
        for (s32 i = 0; i < 6; ++i) {
            if (step > i) {
                call_002b9220(ui_elem_at(work, i + 1), 0);
            }
        }
        bool ready = true;
        for (s32 i = 0; i < 7; ++i) {
            if (read_at<s8>(ui_elem_at(work, i), 0x8Au) == 0) {
                ready = false;
                break;
            }
        }
        if (ready) {
            call_00296a18(work, 3u);
        }
        break;
    }
    case 3:
        call_00296390(work);
        call_002961f8(work);
        for (s32 r7 = 0; r7 < 4; ++r7) {
            for (s32 r5 = 0; r5 < 7; ++r5) {
                call_002bf9f0(ui_elem_at(work, 7 * r7 + r5 + 0x1E));
            }
        }
        if (read_at<s8>(work, 0x1112u) != 0 && read_at<s32>(work, 0x3544u) >= 0x18) {
            for (s32 r7 = 0; r7 < 4; ++r7) {
                for (s32 r5 = 0; r5 < 7; ++r5) {
                    call_002af854(ui_elem_at(work, 7 * r7 + r5 + 0x1E), 2, 0);
                }
            }
            call_0029c6dc(read_at<u32>(work, 0x3650u), 1);
            call_00296a18(work, 4u);
        }
        break;
    case 4:
        call_00296390(work);
        call_002961f8(work);
        for (s32 r7 = 0; r7 < 4; ++r7) {
            for (s32 r5 = 0; r5 < 7; ++r5) {
                call_002bf9f0(ui_elem_at(work, 7 * r7 + r5 + 0x1E));
            }
        }
        if (read_at<s8>(work, 0x1112u) != 0) {
            call_00296a18(work, 5u);
            write_at<u32>(work, 0xD558u, 0u);
            write_at<u8>(work, 0xD55Cu, 0u);
            write_at<u8>(work, 0xD55Du, 0u);
            if (read_at<u8>(work, 0x3560u) == 0u) {
                call_001e255c();
            }
        }
        break;
    case 5:
        handle_case_5(work);
        break;
    case 6:
        call_00296390(work);
        call_002961f8(work);
        if (call_002c1830(0, 1) != 0) {
            if (call_00295e74() != 0) {
                call_00295e48(1);
            }
            for (s32 i = 0; i < 6; ++i) {
                const u32 v = read_at<u32>(work, 0x3618u + static_cast<u32>(i) * 4u);
                if (v != 0u) {
                    call_00295cbc(v, read_at<u32>(work, 0x3630u + static_cast<u32>(i) * 4u));
                }
            }
            call_00296a18(work, 7u);
            for (s32 i = 0; i < 7; ++i) {
                call_002bdac0(ui_elem_at(work, i), 1, 0);
            }
            call_0029cee4(1);
            call_002bc200(0x0100016Du);
        }
        break;
    case 7:
        for (s32 i = 0; i < 7; ++i) {
            call_002bf9f0(ui_elem_at(work, i));
        }
        if (read_at<s8>(work, 0xAAu) != 0) {
            u8* const party = call_002a8a08();
            call_00295b9c(-1, 1);
            for (s32 i = 0; i < 3; ++i) {
                const s8 slot = read_at<s8>(party, 0x9108u + static_cast<u32>(i));
                if (slot >= 0) {
                    u8* const demon = call_002a89e4(slot);
                    call_00295b9c(read_at<s16>(demon, 0x46u), 1);
                }
            }
            if (read_at<s32>(work, 0xCF74u) == read_at<s32>(work, 0xCF78u)) {
                call_00296a18(work, 0x14u);
            } else {
                call_0029eb14(1);
                call_0029ea28();
                call_00296a18(work, 9u);
            }
        }
        break;
    case 8:
        break;
    case 9:
        if (call_0029e398() != 0) {
            const u32 idx = read_at<u32>(work, 0xCF78u);
            u8* const slot_ptr = work + 0x3654u + idx * kUnitSlotStride;
            const s8 slot = read_at<s8>(slot_ptr, 0u);
            if (slot != -1) {
                call_0029a3c4(6);
                call_0029c768(1);
                call_0029db94(slot_ptr + 4, 0, 0);
                call_0029c784(call_002a89e4(slot), 0);
                call_0029d924(1);
                call_00296a18(work, 0xBu);
            } else {
                call_0029a3c4(5);
                call_0029c768(1);
                call_0029a384(slot_ptr + 4);
                call_002b66ec();
                call_0029a368();
                call_0029d924(1);
                call_00296a18(work, 0xAu);
                call_0029fae8(work + 0xCFD4u, 5, 5, 1, 0, 1);
            }
        }
        break;
    case 10:
        call_002041f4(work);
        break;
    case 11:
        handle_case_11(work);
        break;
    case 12:
        call_00216d68(work);
        break;
    case 13:
        handle_case_13(work);
        break;
    case 14:
        handle_case_14(work);
        break;
    case 15:
        handle_case_15(work);
        break;
    case 16: {
        u8* const slot_ptr = current_unit_slot(work);
        u8* const demon = call_002a89e4(read_at<s8>(slot_ptr, 0u));
        u32* const sub_ptr = reinterpret_cast<u32*>(work + 0x3534u);
        if (*sub_ptr == 0u) {
            write_at<u32>(work, 0xD040u, call_0033bb28(demon));
            call_0029ccf8();
            call_0029bfec();
            *sub_ptr += 1u;
        } else if (*sub_ptr == 1u) {
            if (call_002958bc() != 0 && call_0029c72c() != 0) {
                trigger_demon_talk_motion(demon);
                call_002971e4(read_at<u32>(work, 0x3574u), 0xD);
                *sub_ptr += 1u;
            }
        } else if (*sub_ptr == 2u) {
            if (call_0019dfbc(read_at<u32>(work, 0x3574u)) == 2) {
                call_0029bfec();
                call_002956c0(work);
            }
        }
        break;
    }
    case 17:
        call_001ce98c(work);
        break;
    case 18:
        handle_case_18(work);
        break;
    case 19:
        if (call_0019dfbc(read_at<u32>(work, 0x3568u)) == 2) {
            call_002954b8(0);
            call_002b85bc(3);
            write_at<u32>(work, 0x352Cu, 0x14u);
        }
        break;
    default:
        break;
    }

    write_at<s32>(work, 0x3544u, read_at<s32>(work, 0x3544u) + 1);
    return 0;
}
