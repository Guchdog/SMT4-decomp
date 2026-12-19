#include <cstdint>

namespace {
using u8 = std::uint8_t;
using s8 = std::int8_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;
using f32 = float;
using f64 = double;
} // namespace

extern "C" {
// Tier 1 Batch F: 100 non_matching functions from src/engine/leaf_batch31_a.cpp

void engine_func_002b2520(void* sub);
u32 engine_func_002c583c(u32 val);
void script_vm_func_003968d4(void* obj);
void func_002a3428(u32* p0, u32* p1);
void ui_func_00297920(void* p);
u32 func_00352150(void* p);
u32 func_003521c8(void* p);
void* camp_func_002a06dc(void* sub, u32 idx);
void script_vm_func_00308d00(void* obj);
u32 script_vm_func_00289a48(void);
void script_vm_func_00289a18(u32);
s32 func_003607f8(u32 arg0);
u32 engine_func_002bce48(u32);
s32 func_003609a4(u32 arg0);
s32 func_00360a10(u32 arg0);
s32 func_00360a4c(u32 arg0);
s32 func_00360a7c(u32 arg0);
s32 func_00360b18(void* out_val);
s32 func_00360b54(u32 arg0);
s32 func_00360b90(u32 arg0);
s32 func_00360c08(u32 arg0);
s32 func_00360c44(u32 arg0);
s32 func_00360c80(u32 arg0);
void func_00235ddc(void* obj);
void ui_func_0039cb84(void* obj);
float ui_func_0027fbbc(void* sub);
u32 func_0035afc8(u32 mask);
u32 func_00128c48(u32 mask);
void camp_func_0036136c(void);
u32 func_003613d4(void);
u32 func_003613e4(void);
u32 script_vm_func_00290694(void);
u32 func_002cbfcc(u32 arg0);
u32 engine_func_00155bd8(void* ctx, void* obj);
u32 func_0015f740(void* obj);
u32 func_0035c048(void* self, u32 arg1, u32 arg2);
u32 engine_func_0037a420(void* arg0);
u32 engine_func_002c3628(void* arg);
u32 script_vm_func_002c0ba8(u32 arg0);
u32 battle_func_002931cc(u32 arg0);
u32 func_002dc3bc(void* obj);
void func_003e70f8(void* sub);
void func_003e7128(void* sub);
void engine_func_003e71c4(void* sub);
void ui_func_00257390(void* old_obj);
void* effP2A_func_00249324(void* arg);
void* ui_func_00380b4c(void* arg0);
void* ui_func_002c5f58(void* p, const void* desc, u32 arg2, u32 arg3);
void func_0034a138(void* self);
u32 func_00357b54(void* self, u32 arg1, u32 arg2);
s32 func_00360ab8(u32 arg0);
u32 script_vm_func_002c3568(void** p_target);
void func_002c68bc(void* p, const void* desc, u32 arg2, u32 arg3);
u32 camp_func_0028c868(void* obj);
u32 script_vm_func_00297704(u32 arg0, void* arg1, u32 arg2);
void* AsdMemory_func_002c23f8(u32 size);
void* engine_func_0034a444(void* obj);
u32 func_002a6d58(void* target);
u32 func_003e6b28(void);
u32 func_0020fe7c(void* sub2);
s32 engine_func_002bb804(void* sub, u32* out_val, u32 arg1, u32 arg2);
u32 nn_sdk_func_002bbd10(s32 res, ...);
s32 func_002aca14(void* sub, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
u32 engine_func_00237ad4(void* self);
u32 engine_func_0035fbf8(void* self);
u32 func_0035ff30(void* self);
u32 func_00379bd4(void* obj);
void func_002bdbc4(void* obj);
u32 func_0037b824(void* sub, u32 arg1);
u32 func_002d5fbc(u32 token);
u32 script_vm_func_002a497c(u32 id);
u32 func_002c1a48(void* arg0, void* arg1, u32 arg2);
s32 func_002a8190(u32 id);
s32 func_002c1320(u32 a0, u32 a1);
void func_002c1b64(void* obj);
u32 func_002c1abc(void* obj);
void func_002c1fa4(u32 id);
void func_002e1470(u32 id);
u32 func_001ffa64(void);
u32 camp_func_002976ac(u32 id);
void engine_func_002c4360(void* obj);
u32 script_vm_func_002935ec(u32 id, u32 flag);
void func_002347f4(void* obj);
void script_vm_func_00152af8(void* sub);
void script_vm_func_002a7aa0(void* sub);
s32 camp_func_00139ae0(void* buf, u32 size, u32 flags);
u32 func_00379c14(void* obj);
void func_00379bcc(void* obj);
void ui_func_00288990(void* sub);
u32 func_003597bc(u32 arg0);
u32 func_00359344(u32 arg0);
s32 nn_sdk_func_002c1570(void);
u32 engine_func_002c3290(u32 str_ptr);
u32 nn_sdk_func_002c153c(void* target, u32 key, u32 val, u32 extra);
u32 func_00359940(u32 arg0);
u32 func_003594c8(u32 arg0);
u32 func_0035997c(u32 arg0);
u32 func_00359504(u32 arg0);
u32 func_00359a04(u32 arg0);
u32 func_0035958c(u32 arg0);
u32 func_00359a98(u32 arg0);
u32 func_00359620(u32 arg0);
s32 func_00360834(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);
s32 func_00360890(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);
s32 func_003608ec(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);
void func_003609e0(void);
s32 func_00360948(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);
void func_00235dbc(void* target);

// DECOMP_FUNC(0x0034afe4, 8)
void engine_func_002b2520(void* sub);

void func_0034afe4(void* sub) {
    engine_func_002b2520(sub);
}

// DECOMP_FUNC(0x0035311c, 8)
void engine_func_0035311c(void) {
}

// DECOMP_FUNC(0x00394ee0, 12)
u32 engine_func_002c583c(u32 val);

u32 script_vm_func_00394ee0(void) {
    return engine_func_002c583c(1);
}

// DECOMP_FUNC(0x003968c0, 20)
void script_vm_func_003968d4(void* obj);

void script_vm_func_003968c0(void* obj) {
    if ((*reinterpret_cast<u32*>(obj) & 1) == 0) {
        script_vm_func_003968d4(obj);
    }
}

// DECOMP_FUNC(0x003eafac, 20)
void func_002a3428(u32* p0, u32* p1);

void func_003eafac(u32* p0, u32* p1) {
    if (p1 != nullptr) {
        func_002a3428(p0 + 1, p1);
    }
}

// DECOMP_FUNC(0x0033858c, 24)
void ui_func_00297920(void* p);

void engine_func_0033858c(void* p) {
    void* sub = *reinterpret_cast<void**>(reinterpret_cast<u8*>(p) + 0x4394);
    if (sub != nullptr) {
        ui_func_00297920(sub);
    }
}

// DECOMP_FUNC(0x00349740, 24)
void func_00349740(void* p) {
    engine_func_002b2520(p);
}

// DECOMP_FUNC(0x00351e98, 24)
u32 func_00352150(void* p);

u32 func_00351e98(void* p) {
    if (p == nullptr) {
        return 0xE0409FFFu;
    }
    return func_00352150(p);
}

// DECOMP_FUNC(0x00351ee0, 24)
u32 func_003521c8(void* p);

u32 func_00351ee0(void* p) {
    if (p == nullptr) {
        return 0xE0409FFFu;
    }
    return func_003521c8(p);
}

// DECOMP_FUNC(0x003c0a90, 24)
void* Tbb_GetSubTable(void* sub, u32 index);

void* func_003c0a90(void* p) {
    void* sub = *reinterpret_cast<void**>(reinterpret_cast<u8*>(p) + 8);
    if (sub != nullptr) {
        return Tbb_GetSubTable(sub, 0);
    }
    return nullptr;
}

// DECOMP_FUNC(0x003d6634, 24)
void* camp_func_002a06dc(void* sub, u32 idx);

void* func_003d6634(void* p) {
    void* sub = *reinterpret_cast<void**>(reinterpret_cast<u8*>(p) + 0x730);
    if (sub != nullptr) {
        return camp_func_002a06dc(sub, 0);
    }
    return nullptr;
}

// DECOMP_FUNC(0x00308c7c, 28)
void script_vm_func_00308d00(void* obj);

void script_vm_func_00308c7c(void) {
    void* obj = *reinterpret_cast<void**>(0x00447E28);
    if (obj != nullptr) {
        script_vm_func_00308d00(obj);
    }
}

// DECOMP_FUNC(0x0030f518, 28)
void script_vm_func_0030f518(void) {
    void* obj = *reinterpret_cast<void**>(0x00447060);
    if (obj != nullptr) {
        script_vm_func_00308d00(obj);
    }
}

// DECOMP_FUNC(0x0031074c, 28)
u32 script_vm_func_00289a48(void);
void script_vm_func_00289a18(u32);

u32 script_vm_func_0031074c(void) {
    if (script_vm_func_00289a48() != 0) {
        script_vm_func_00289a18(1);
    }
    return 1;
}

// DECOMP_FUNC(0x0034b3a0, 28)
void* func_0034b3a0(void* p0, void* p1) {
    if (p1 != nullptr) {
        typedef void* (*Callback)(void*);
        Callback cb = *reinterpret_cast<Callback*>(0x0044E994);
        return cb(p1);
    }
    return nullptr;
}

// DECOMP_FUNC(0x003604a4, 28)
s32 func_003607f8(u32 arg0);
u32 engine_func_002bce48(u32);

u32 func_003604a4(u32 arg0) {
    s32 res = func_003607f8(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x003605ec, 28)
s32 func_003609a4(u32 arg0);

u32 func_003605ec(u32 arg0) {
    s32 res = func_003609a4(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x003606b0, 28)
s32 func_00360a10(u32 arg0);

u32 func_003606b0(u32 arg0) {
    s32 res = func_00360a10(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x003606cc, 28)
s32 func_00360a4c(u32 arg0);

u32 func_003606cc(u32 arg0) {
    s32 res = func_00360a4c(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x003606e8, 28)
s32 func_00360a7c(u32 arg0);

u32 func_003606e8(u32 arg0) {
    s32 res = func_00360a7c(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x0036072c, 28)
s32 func_00360b18(void* out_val);

s32 engine_func_0036072c(void) {
    s8 out_val = 0;
    s32 res = func_00360b18(&out_val);
    if (res < 0) {
        engine_func_002bce48(1);
    }
    return out_val;
}

// DECOMP_FUNC(0x00360748, 28)
s32 func_00360b54(u32 arg0);

u32 func_00360748(u32 arg0) {
    s32 res = func_00360b54(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x00360764, 28)
s32 func_00360b90(u32 arg0);

u32 func_00360764(u32 arg0) {
    s32 res = func_00360b90(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x003607c0, 28)
s32 func_00360c08(u32 arg0);

u32 func_003607c0(u32 arg0) {
    s32 res = func_00360c08(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x003607dc, 28)
s32 func_00360c44(u32 arg0);

u32 nn_sdk_func_003607dc(u32 arg0) {
    s32 res = func_00360c44(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x00360cbc, 28)
s32 func_00360c80(u32 arg0);

u32 func_00360cbc(u32 arg0) {
    s32 res = func_00360c80(arg0);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x0037e7b0, 28)
void func_00235ddc(void* obj);

u32 func_0037e7b0(void* obj, u32 mode, void* target) {
    if (mode == 2) {
        func_00235ddc(obj);
    }
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(target) + 0x98) = 0;
    return 0;
}

// DECOMP_FUNC(0x0030f904, 32)
void ui_func_0039cb84(void* obj);

void script_vm_func_0030f904(void) {
    void* obj = *reinterpret_cast<void**>(0x0044CDF0);
    if (obj != nullptr) {
        ui_func_0039cb84(reinterpret_cast<u8*>(obj) + 0x40);
    }
}

// DECOMP_FUNC(0x00338638, 32)
float ui_func_0027fbbc(void* sub);

float func_00338638(void* p) {
    void* sub = *reinterpret_cast<void**>(reinterpret_cast<u8*>(p) + 0x4394);
    if (sub == nullptr) {
        return -1.0f;
    }
    return ui_func_0027fbbc(sub);
}

// DECOMP_FUNC(0x00355fc0, 32)
u32 func_00355fc0(void* self) {
    if (self == nullptr) {
        return 0xE0E046BCu;
    }
    typedef u32 (*Method)(void*);
    Method* vtable = *reinterpret_cast<Method**>(self);
    return vtable[3](self);
}

// DECOMP_FUNC(0x003560bc, 32)
u32 func_003560bc(void* self) {
    if (self == nullptr) {
        return 0xE0E046BCu;
    }
    typedef u32 (*Method)(void*);
    Method* vtable = *reinterpret_cast<Method**>(self);
    return vtable[5](self);
}

// DECOMP_FUNC(0x0035b084, 32)
u32 func_0035afc8(u32 mask);

u32 func_0035b084(u32 index) {
    if (index >= 4) {
        return 0xD8E06BEDu;
    }
    return func_0035afc8(1u << index);
}

// DECOMP_FUNC(0x0035b0a4, 32)
u32 func_00128c48(u32 mask);

u32 func_0035b0a4(u32 index) {
    if (index >= 4) {
        return 0xD8E06BEDu;
    }
    return func_00128c48(1u << index);
}

// DECOMP_FUNC(0x0038b618, 32)
void camp_func_0036136c(void);
u32 func_003613d4(void);
u32 func_003613e4(void);

u32 func_0038b618(void) {
    camp_func_0036136c();
    u32 res = func_003613d4();
    if (res != 0) {
        return res;
    }
    return func_003613e4();
}

// DECOMP_FUNC(0x0030ab70, 36)
u32 script_vm_func_00290694(void);

u32 camp_func_0030ab70(void) {
    u8* obj = *reinterpret_cast<u8**>(0x0043DD50);
    if (obj[0x5C4] != 0) {
        return 0;
    }
    return script_vm_func_00290694();
}

// DECOMP_FUNC(0x0030f5ec, 36)
u32 func_002cbfcc(u32 arg0);

u32 camp_func_0030f5ec(u32 arg0) {
    u8* obj = *reinterpret_cast<u8**>(0x00447E28);
    if (obj != nullptr && obj[0x3C] != 0) {
        return func_002cbfcc(arg0);
    }
    return arg0;
}

// DECOMP_FUNC(0x00357698, 36)
u32 engine_func_00155bd8(void* ctx, void* obj);

u32 func_00357698(void* obj) {
    if (*reinterpret_cast<void**>(reinterpret_cast<u8*>(obj) + 8) != nullptr) {
        return engine_func_00155bd8(reinterpret_cast<void*>(0x004E6EF0), obj);
    }
    return reinterpret_cast<uintptr_t>(obj);
}

// DECOMP_FUNC(0x00359184, 36)
u32 func_0015f740(void* obj);

u32 func_00359184(void) {
    void* obj = *reinterpret_cast<void**>(0x00473848);
    if (obj == nullptr) {
        return 0xE0810BF8u;
    }
    return func_0015f740(obj);
}

// DECOMP_FUNC(0x0035bb24, 36)
u32 func_0035c048(void* self, u32 arg1, u32 arg2);

u32 func_0035bb24(void* self, u32 arg1) {
    u32* fields = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x10);
    u32 cur = fields[0] + 1;
    u32 max = fields[1];
    fields[0] = cur;
    if (cur == max) {
        return 6;
    }
    return func_0035c048(self, arg1, 4);
}

// DECOMP_FUNC(0x0035bb74, 36)
u32 func_0035bb74(void* self, u32 arg1) {
    u32* fields = reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x10);
    u32 cur = fields[0] + 1;
    u32 max = fields[1];
    fields[0] = cur;
    if (cur == max) {
        return 6;
    }
    return func_0035c048(self, arg1, 2);
}

// DECOMP_FUNC(0x0037a3fc, 36)
u32 engine_func_0037a420(void* arg0);
u32 engine_func_002c3628(void* arg);

u32 func_0037a3fc(void* arg0, void* arg1) {
    u32 res = engine_func_0037a420(arg0);
    if (res != 0) {
        return res;
    }
    return engine_func_002c3628(reinterpret_cast<u8*>(arg1) + 0xC);
}

// DECOMP_FUNC(0x0039f834, 36)
u32 script_vm_func_002c0ba8(u32 arg0);
u32 battle_func_002931cc(u32 arg0);

u32 script_vm_func_0039f834(void) {
    u32 res = script_vm_func_002c0ba8(0x400);
    if (res == 0) {
        return 0;
    }
    return battle_func_002931cc(0x76);
}

// DECOMP_FUNC(0x003af184, 36)
u32 func_002dc3bc(void* obj);

u32 func_003af184(void) {
    u8* obj = *reinterpret_cast<u8**>(0x00439CA8);
    if (obj != nullptr) {
        return func_002dc3bc(obj + 0x2460);
    }
    return 0;
}

// DECOMP_FUNC(0x003e7038, 36)
void func_003e70f8(void* sub);

u32 func_003e7038(void* self) {
    if (*reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 4) == nullptr) {
        return 0;
    }
    func_003e70f8(reinterpret_cast<u8*>(self) + 4);
    return 1;
}

// DECOMP_FUNC(0x003e7080, 36)
void func_003e7128(void* sub);

u32 func_003e7080(void* self) {
    if (*reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 4) == nullptr) {
        return 0;
    }
    func_003e7128(reinterpret_cast<u8*>(self) + 4);
    return 1;
}

// DECOMP_FUNC(0x003e70a4, 36)
void engine_func_003e71c4(void* sub);

u32 func_003e70a4(void* self) {
    if (*reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 4) == nullptr) {
        return 0;
    }
    engine_func_003e71c4(reinterpret_cast<u8*>(self) + 4);
    return 1;
}

// DECOMP_FUNC(0x00302674, 40)
void ui_func_00257390(void* old_obj);
void* effP2A_func_00249324(void* arg);

void engine_func_00302674(void* self, void* new_arg) {
    void** slot = reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x44);
    if (*slot != nullptr) {
        ui_func_00257390(*slot);
    }
    *slot = effP2A_func_00249324(new_arg);
}

// DECOMP_FUNC(0x003408c4, 40)
void* ui_func_00380b4c(void* arg0);
void* ui_func_002c5f58(void* p, const void* desc, u32 arg2, u32 arg3);

void* ui_func_003408c4(void* arg0) {
    void* base = ui_func_00380b4c(arg0);
    u8* res = reinterpret_cast<u8*>(ui_func_002c5f58(
        reinterpret_cast<u8*>(base) + 0x20,
        reinterpret_cast<const void*>(0x00376B78),
        4,
        8
    ));
    return res - 0x20;
}

// DECOMP_FUNC(0x0034752c, 40)
void* ui_func_0034752c(void* arg0) {
    void* base = ui_func_00380b4c(arg0);
    u8* res = reinterpret_cast<u8*>(ui_func_002c5f58(
        reinterpret_cast<u8*>(base) + 0x20,
        reinterpret_cast<const void*>(0x00376B78),
        4,
        4
    ));
    return res - 0x20;
}

// DECOMP_FUNC(0x0034a1f0, 40)
void func_0034a138(void* self);

void func_0034a1f0(void* self) {
    *reinterpret_cast<void**>(self) = reinterpret_cast<void*>(0x00420514);
    func_0034a138(self);
    engine_func_002b2520(self);
}

// DECOMP_FUNC(0x00357b2c, 40)
u32 func_00357b54(void* self, u32 arg1, u32 arg2);

u32 engine_func_00357b2c(void* self, u32 arg1, u32 arg2) {
    if (*reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 4) == nullptr) {
        return 0xC8810BEAu;
    }
    if (arg1 != 0 && arg2 >= 0x70) {
        return func_00357b54(self, arg1, arg2);
    }
    return 0xE0E10BFDu;
}

// DECOMP_FUNC(0x00360704, 40)
s32 func_00360ab8(u32 arg0);

u32 engine_func_00360704(u32 arg0) {
    s32 res = func_00360ab8(arg0);
    if (static_cast<u32>(res) == 0xC9405001u) {
        return 0xC9405001u;
    }
    if (res < 0) {
        engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x0037024c, 40)
u32 script_vm_func_002c3568(void** p_target);

u32 func_0037024c(void* base) {
    u8* ptr = reinterpret_cast<u8*>(base) + 8;
    s32 rel = *reinterpret_cast<s32*>(ptr);
    void* target = (rel != 0) ? (ptr + rel) : nullptr;
    if (target != nullptr) {
        return script_vm_func_002c3568(&target);
    }
    return 0;
}

// DECOMP_FUNC(0x0037e3f8, 40)
void func_002c68bc(void* p, const void* desc, u32 arg2, u32 arg3);

void* func_0037e3f8(void* self) {
    func_002c68bc(
        reinterpret_cast<u8*>(self) + 0x64,
        reinterpret_cast<const void*>(0x00361C60),
        12,
        2
    );
    return self;
}

// DECOMP_FUNC(0x003ade5c, 40)
u32 camp_func_0028c868(void* obj);

u32 func_003ade5c(void) {
    u8* obj = *reinterpret_cast<u8**>(0x00439CA8);
    if (obj == nullptr) {
        return 1;
    }
    return camp_func_0028c868(obj + 0x2460);
}

// DECOMP_FUNC(0x003d7200, 40)
u32 script_vm_func_00297704(u32 arg0, void* arg1, u32 arg2);

u32 engine_func_003d7200(void* arg0, u32 arg1) {
    if (*reinterpret_cast<void**>(reinterpret_cast<u8*>(arg0) + 0x730) == nullptr) {
        return script_vm_func_00297704(arg1, reinterpret_cast<u8*>(arg0) + 0x734, 0);
    }
    return reinterpret_cast<uintptr_t>(arg0);
}

// DECOMP_FUNC(0x003d9fa0, 40)
void* AsdMemory_func_002c23f8(u32 size);
void* engine_func_0034a444(void* obj);

void engine_func_003d9fa0(void* self) {
    void* obj = AsdMemory_func_002c23f8(0x44);
    if (obj != nullptr) {
        obj = engine_func_0034a444(obj);
    }
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x1CF8) = obj;
}

// DECOMP_FUNC(0x003e72fc, 40)
u32 func_002a6d58(void* target);
u32 func_003e6b28(void);

u32 func_003e72fc(void* arg0) {
    void* sub = *reinterpret_cast<void**>(reinterpret_cast<u8*>(arg0) + 4);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<u8*>(sub) + 0x3C);
    if (func_002a6d58(target) != 0) {
        return func_003e6b28();
    }
    return 0;
}

// DECOMP_FUNC(0x0033534c, 44)
u32 func_0020fe7c(void* sub2);

u32 ui_func_0033534c(void* arg0) {
    void* sub1 = *reinterpret_cast<void**>(reinterpret_cast<u8*>(arg0) + 8);
    void* sub2 = *reinterpret_cast<void**>(reinterpret_cast<u8*>(sub1) + 8);
    return func_0020fe7c(sub2);
}

// DECOMP_FUNC(0x003489e8, 44)
void* func_003489e8(void* self) {
    func_002c68bc(
        reinterpret_cast<u8*>(self) + 4,
        reinterpret_cast<const void*>(0x0033B7F0),
        0x544,
        2
    );
    return self;
}

// DECOMP_FUNC(0x0034f61c, 44)
void* func_0034f61c(void* self, u32 index) {
    return *reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x10 + index * 4);
}

// DECOMP_FUNC(0x00354ef0, 44)
s32 engine_func_002bb804(void* sub, u32* out_val, u32 arg1, u32 arg2);
u32 nn_sdk_func_002bbd10(s32 res, ...);

u32 engine_func_00354ef0(void* self, u32 arg1, u32 arg2) {
    u32 out_val = 0;
    s32 res = engine_func_002bb804(reinterpret_cast<u8*>(self) + 4, &out_val, arg1, arg2);
    if (res < 0) {
        nn_sdk_func_002bbd10(res);
    }
    return out_val;
}

// DECOMP_FUNC(0x00354f1c, 44)
s32 func_002aca14(void* sub, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

u32 func_00354f1c(void* self, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 res = func_002aca14(reinterpret_cast<u8*>(self) + 4, arg1, arg2, arg3, arg4);
    if (res < 0) {
        return nn_sdk_func_002bbd10(res);
    }
    return res;
}

// DECOMP_FUNC(0x0035f9ec, 44)
u32 engine_func_00237ad4(void* self);
u32 engine_func_0035fbf8(void* self);

u32 func_0035f9ec(void* self) {
    if (engine_func_00237ad4(self) == 0) {
        return 0xC8A0D018u;
    }
    return engine_func_0035fbf8(self);
}

// DECOMP_FUNC(0x0035fa18, 44)
u32 func_0035ff30(void* self);

u32 func_0035fa18(void* self) {
    if (engine_func_00237ad4(self) == 0) {
        return 0xC8A0D018u;
    }
    return func_0035ff30(self);
}

// DECOMP_FUNC(0x00370220, 44)
u32 func_00370220(void* base) {
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(base) + 0x2C) = 0;
    u8* ptr = reinterpret_cast<u8*>(base) + 8;
    s32 rel = *reinterpret_cast<s32*>(ptr);
    if (rel != 0) {
        void* target = ptr + rel;
        return script_vm_func_002c3568(&target);
    }
    return reinterpret_cast<uintptr_t>(ptr);
}

// DECOMP_FUNC(0x00376b20, 44)
u32 func_00379bd4(void* obj);
void func_002bdbc4(void* obj);

void func_00376b20(void* self, void* arg1) {
    *reinterpret_cast<void**>(self) = arg1;
    if (func_00379bd4(arg1) != 0) {
        func_002bdbc4(*reinterpret_cast<void**>(self));
    }
    void* inner = *reinterpret_cast<void**>(self);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(inner) + 8) = self;
}

// DECOMP_FUNC(0x0037bc48, 44)
u32 func_0037b824(void* sub, u32 arg1);

u32 func_0037bc48(void* self) {
    u8* p = reinterpret_cast<u8*>(self);
    if (p[0x261] == 0) {
        p[0x260] = 0;
        p[0x261] = 1;
        return func_0037b824(p + 0xC, 0);
    }
    return reinterpret_cast<uintptr_t>(self);
}

// DECOMP_FUNC(0x0039493c, 44)
u32 func_002d5fbc(u32 token);

u32 engine_func_0039493c(void) {
    if (engine_func_002c583c(1) != 0) {
        return 1;
    }
    return func_002d5fbc(0x06000001);
}

// DECOMP_FUNC(0x003a6614, 44)
u32 script_vm_func_002a497c(u32 id);

u32 engine_func_003a6614(void) {
    s32* p_count = reinterpret_cast<s32*>(0x0044E06C);
    s32 count = *p_count - 1;
    *p_count = count;
    if (count > 0) {
        return 1;
    }
    return script_vm_func_002a497c(0x17);
}

// DECOMP_FUNC(0x003e0dbc, 44)
u32 func_002c1a48(void* arg0, void* arg1, u32 arg2);

u32 engine_func_003e0dbc(void* arg0, void* arg1) {
    if (arg1 == nullptr) {
        return 0;
    }
    return (func_002c1a48(arg1, arg0, 8) == 0) ? 1 : 0;
}

// DECOMP_FUNC(0x003619cc, 48)
s32 func_002a8190(u32 id);

u32 func_003619cc(void) {
    s32 res = func_002a8190(0x401);
    if (res < 0 && static_cast<u32>(res) != 0xC8A0CFFCu) {
        return engine_func_002bce48(static_cast<u32>(res));
    }
    return static_cast<u32>(res);
}

// DECOMP_FUNC(0x00361b7c, 48)
s32 func_002c1320(u32 a0, u32 a1);

u32 script_vm_func_00361b7c(void) {
    s32 res = func_002c1320(0, 0);
    if (res < 0 && static_cast<u32>(res) != 0xC8A0CFFCu) {
        return engine_func_002bce48(static_cast<u32>(res));
    }
    return static_cast<u32>(res);
}

// DECOMP_FUNC(0x00384dc8, 48)
void func_002c1b64(void* obj);
u32 func_002c1abc(void* obj);

u32 ui_func_00384dc8(void* arg0) {
    u32 val = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(arg0) + 4);
    if (static_cast<s32>(val) > 2) {
        void* global_obj = *reinterpret_cast<void**>(0x0044EA00);
        func_002c1b64(global_obj);
        return func_002c1abc(global_obj);
    }
    return val;
}

// DECOMP_FUNC(0x00394c6c, 48)
void func_002c1fa4(u32 id);
void func_002e1470(u32 id);
u32 func_001ffa64(void);

u32 battle_func_00394c6c(void) {
    u32 res = engine_func_002c583c(1);
    if (res != 0) {
        return res;
    }
    func_002c1fa4(2);
    func_002e1470(2);
    return func_001ffa64();
}

// DECOMP_FUNC(0x003a65e4, 48)
u32 camp_func_002976ac(u32 id);

u32 camp_func_003a65e4(void) {
    s32* counter = reinterpret_cast<s32*>(0x0044E06C);
    u32 ret = 1;
    if (*counter <= 0) {
        ret = camp_func_002976ac(0x17);
    }
    *counter += 1;
    return ret;
}

// DECOMP_FUNC(0x003ca154, 48)
void engine_func_002c4360(void* obj);

void* engine_func_003ca154(void* self) {
    void** slots = reinterpret_cast<void**>(reinterpret_cast<u8*>(self) + 0x38);
    for (u32 i = 0; i < 0x38; ++i) {
        if (slots[i] != nullptr) {
            engine_func_002c4360(slots[i]);
        }
    }
    return self;
}

// DECOMP_FUNC(0x003df0d8, 48)
float func_003df0d8(void* arg0) {
    void* sub = *reinterpret_cast<void**>(reinterpret_cast<u8*>(arg0) + 0x10);
    if (sub == nullptr) {
        return 0.0f;
    }
    u16 idx = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(sub) + 0x10);
    const u8* table = reinterpret_cast<const u8*>(0x003FF7C8);
    return static_cast<float>(table[idx]);
}

// DECOMP_FUNC(0x0031124c, 52)
u32 script_vm_func_002935ec(u32 id, u32 flag);

u32 func_0031124c(u32 arg0) {
    void* global_obj = *reinterpret_cast<void**>(0x0043DCF0);
    if (global_obj == nullptr) {
        return arg0;
    }
    u32 id = (arg0 == 0) ? 0x16 : 8;
    return script_vm_func_002935ec(id, 1);
}

// DECOMP_FUNC(0x003a07d0, 52)
void func_002347f4(void* obj);

void func_003a07d0(void* obj) {
    func_002347f4(obj);
    engine_func_002b2520(obj);
}

// DECOMP_FUNC(0x00339a5c, 56)
void script_vm_func_00152af8(void* sub);
void script_vm_func_002a7aa0(void* sub);

u32 script_vm_func_00339a5c(void* obj) {
    void** slot = reinterpret_cast<void**>(reinterpret_cast<u8*>(obj) + 0x4398);
    void* sub = *slot;
    if (sub == nullptr) {
        return 0;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<u8*>(sub) + 8);
    s32 flag = *reinterpret_cast<s32*>(reinterpret_cast<u8*>(p) + 0xC);
    if (flag >= 0) {
        script_vm_func_00152af8(sub);
    }
    script_vm_func_002a7aa0(*slot);
    *slot = nullptr;
    return 0;
}

// DECOMP_FUNC(0x0035a238, 56)
s32 camp_func_00139ae0(void* buf, u32 size, u32 flags);

u32 camp_func_0035a238(void) {
    u8 buf[0xC4];
    s32 res = camp_func_00139ae0(buf, 0xC0, 0xC0000);
    if (res < 0) {
        nn_sdk_func_002bbd10(res);
    }
    u32 val = *reinterpret_cast<u32*>(buf);
    return (val >> 5) & 1;
}

// DECOMP_FUNC(0x00368cc0, 56)
void* func_00368cc0(void* self) {
    using VTableFn = void* (*)(void*, u32, u32);
    VTableFn* vtable = *reinterpret_cast<VTableFn**>(self);
    void* res = vtable[2](self, 8, 4);
    if (res != nullptr) {
        void** out = reinterpret_cast<void**>(res);
        out[0] = reinterpret_cast<void*>(0x004210EC);
        out[1] = self;
    }
    return res;
}

// DECOMP_FUNC(0x0036c070, 56)
void* func_0036c070(void* self) {
    using VTableFn = void* (*)(void*, u32, u32);
    VTableFn* vtable = *reinterpret_cast<VTableFn**>(self);
    void* res = vtable[2](self, 8, 4);
    if (res != nullptr) {
        void** out = reinterpret_cast<void**>(res);
        out[0] = reinterpret_cast<void*>(0x0042122C);
        out[1] = self;
    }
    return res;
}

// DECOMP_FUNC(0x00376b4c, 56)
u32 func_00379c14(void* obj);
void func_00379bcc(void* obj);

void* func_00376b4c(void* self, void* arg1) {
    *reinterpret_cast<void**>(self) = arg1;
    if (func_00379c14(arg1) != 0) {
        func_00379bcc(*reinterpret_cast<void**>(self));
    }
    void* inner = *reinterpret_cast<void**>(self);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(inner) + 0xC) = self;
    return inner;
}

// DECOMP_FUNC(0x00337558, 60)
u32 battle_func_002931cc(u32 id);

u32 func_00337558(void* obj) {
    u8* base = reinterpret_cast<u8*>(obj);
    u32 flag_a0 = *reinterpret_cast<u32*>(base + 0x44A0);
    if ((flag_a0 & 0x40) != 0) {
        return 0;
    }
    u32 flag_a8 = *reinterpret_cast<u32*>(base + 0x44A8);
    if ((flag_a8 & 0x20000) != 0) {
        return 1;
    }
    return battle_func_002931cc(0x10);
}

// DECOMP_FUNC(0x00338988, 60)
void ui_func_00288990(void* sub);

u32 ui_func_00338988(void* obj) {
    void** slot = reinterpret_cast<void**>(reinterpret_cast<u8*>(obj) + 0x4394);
    void* sub = *slot;
    if (sub == nullptr) {
        return 0;
    }
    ui_func_00288990(sub);
    sub = *slot;
    if (sub != nullptr) {
        using DtorFn = void (*)(void*);
        DtorFn* vtable = *reinterpret_cast<DtorFn**>(sub);
        vtable[1](sub);
    }
    *slot = nullptr;
    return 0;
}

// DECOMP_FUNC(0x00359088, 60)
u32 func_003597bc(u32 arg0);
u32 func_00359344(u32 arg0);

u32 func_00359088(u32 arg0) {
    if (*reinterpret_cast<void**>(0x0047384C) != nullptr) {
        return func_003597bc(arg0);
    }
    if (*reinterpret_cast<void**>(0x00473848) != nullptr) {
        return func_00359344(arg0);
    }
    return 0xE0810BF8u;
}

// DECOMP_FUNC(0x003591e4, 60)
s32 nn_sdk_func_002c1570(void);
u32 engine_func_002c3290(u32 str_ptr);
u32 nn_sdk_func_002c153c(void* target, u32 key, u32 val, u32 extra);

u32 nn_sdk_func_003591e4(void) {
    s32 res = nn_sdk_func_002c1570();
    if (res < 0) {
        return static_cast<u32>(res);
    }
    u32 len = engine_func_002c3290(0x004103AA);
    return nn_sdk_func_002c153c(reinterpret_cast<void*>(0x00473848), 0x004103AA, len, 0);
}

// DECOMP_FUNC(0x00359288, 60)
u32 func_00359940(u32 arg0);
u32 func_003594c8(u32 arg0);

u32 func_00359288(u32 arg0) {
    if (*reinterpret_cast<void**>(0x0047384C) != nullptr) {
        return func_00359940(arg0);
    }
    if (*reinterpret_cast<void**>(0x00473848) != nullptr) {
        return func_003594c8(arg0);
    }
    return 0xE0810BF8u;
}

// DECOMP_FUNC(0x003596c4, 60)
u32 func_0035997c(u32 arg0);
u32 func_00359504(u32 arg0);

u32 func_003596c4(u32 arg0) {
    if (*reinterpret_cast<void**>(0x0047384C) != nullptr) {
        return func_0035997c(arg0);
    }
    if (*reinterpret_cast<void**>(0x00473848) != nullptr) {
        return func_00359504(arg0);
    }
    return 0xE0810BF8u;
}

// DECOMP_FUNC(0x00359700, 60)
u32 func_00359a04(u32 arg0);
u32 func_0035958c(u32 arg0);

u32 func_00359700(u32 arg0) {
    if (*reinterpret_cast<void**>(0x0047384C) != nullptr) {
        return func_00359a04(arg0);
    }
    if (*reinterpret_cast<void**>(0x00473848) != nullptr) {
        return func_0035958c(arg0);
    }
    return 0xE0810BF8u;
}

// DECOMP_FUNC(0x00359b94, 60)
u32 func_00359a98(u32 arg0);
u32 func_00359620(u32 arg0);

u32 func_00359b94(u32 arg0) {
    if (*reinterpret_cast<void**>(0x0047384C) != nullptr) {
        return func_00359a98(arg0);
    }
    if (*reinterpret_cast<void**>(0x00473848) != nullptr) {
        return func_00359620(arg0);
    }
    return 0xE0810BF8u;
}

// DECOMP_FUNC(0x003604c0, 60)
s32 func_00360834(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_003604c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    void* obj = *reinterpret_cast<void**>(0x0040B6F0);
    s32 res = func_00360834(obj, a0, a1, a2, a3);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x003604fc, 60)
s32 func_00360890(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_003604fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    void* obj = *reinterpret_cast<void**>(0x0040B6F0);
    s32 res = func_00360890(obj, a0, a1, a2, a3);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x00360538, 60)
s32 func_003608ec(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_00360538(u32 a0, u32 a1, u32 a2, u32 a3) {
    void* obj = *reinterpret_cast<void**>(0x0040B6F0);
    s32 res = func_003608ec(obj, a0, a1, a2, a3);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x00360574, 60)
void func_003609e0(void);

static inline s32 sys_svcCloseHandle(u32 handle) {
    register u32 r0 asm("r0") = handle;
    asm volatile("svc 0x23" : "+r"(r0) : : "r1", "r2", "r3", "memory");
    return static_cast<s32>(r0);
}

// DECOMP_FUNC(0x003605b0, 60)
s32 func_00360948(void* obj, u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_003605b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    void* obj = *reinterpret_cast<void**>(0x0040B6F0);
    s32 res = func_00360948(obj, a0, a1, a2, a3);
    if (res < 0) {
        return engine_func_002bce48(1);
    }
    return 0;
}

// DECOMP_FUNC(0x0037e7f8, 60)
void func_00235dbc(void* target);

void func_0037e7f8(void* arg0, u32 arg1) {
    u8* base = reinterpret_cast<u8*>(arg0);
    base[0xE] = static_cast<u8>(arg1);
    void* sub = *reinterpret_cast<void**>(base + 0x98);
    if (sub == nullptr) {
        return;
    }
    u8* sub_bytes = reinterpret_cast<u8*>(sub);
    if (sub_bytes[0xC6] == 0) {
        return;
    }
    u32 current_c5 = (sub_bytes[0xC5] != 0) ? 1 : 0;
    if (current_c5 == arg1) {
        return;
    }
    sub_bytes[0xC5] = static_cast<u8>(arg1);
    void* target = *reinterpret_cast<void**>(sub_bytes + 0x134);
    func_00235dbc(target);
}

// DECOMP_FUNC(0x0037fc8c, 60)
void func_0037fc8c(void* arg0, void* arg1) {
    if (arg1 != nullptr) {
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(arg1) + 0xC0) = 0;
        using VTableFn = void (*)(void*);
        VTableFn* vtable = *reinterpret_cast<VTableFn**>(arg1);
        vtable[0](arg1);
        func_002a3428(reinterpret_cast<u32*>(reinterpret_cast<u8*>(arg0) + 8), reinterpret_cast<u32*>(arg1));
    }
}

} // extern "C"
