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
// Tier 1 Batch D: 63 non_matching pure-leaf functions from src/engine/leaf_batch20_b.cpp

// DECOMP_FUNC(0x002003f8, 24)
int camp_func_002003f8() {
    return *reinterpret_cast<uint32_t*>(0x0043db10) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00200860, 28)
void func_00200860(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0f8);
    *reinterpret_cast<int32_t*>(p + 0x14) = 3;
    *reinterpret_cast<uint16_t*>(p + 0x18) = static_cast<uint16_t>(a0);
}

// DECOMP_FUNC(0x00200b1c, 28)
uint8_t* func_00200b1c(int32_t a0) {
    int32_t idx = (a0 >= 0x0e) ? 0 : a0;
    return reinterpret_cast<uint8_t*>(0x00433a70) + idx * 0x30;
}

// DECOMP_FUNC(0x002013d4, 20)
void camp_func_002013d4(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e278))[0x25] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00201440, 24)
int32_t script_vm_func_00201440() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dcb4);
    return *reinterpret_cast<int16_t*>(p + 0x670);
}

// DECOMP_FUNC(0x00201458, 20)
uint32_t script_vm_func_00201458() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e128);
    return *reinterpret_cast<uint32_t*>(p + 0x10);
}

// DECOMP_FUNC(0x0020146c, 20)
void script_vm_func_0020146c(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e128);
    *reinterpret_cast<uint32_t*>(p + 0x10) = a0;
}

// DECOMP_FUNC(0x0020194c, 24)
int func_0020194c() {
    return *reinterpret_cast<uint32_t*>(0x0043dcf0) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00208a70, 20)
int ui_func_00208a70() {
    reinterpret_cast<uint8_t*>(0x0049f91c)[0x2f8] = 0;
    return 0;
}

// DECOMP_FUNC(0x0020ce84, 36)
void script_vm_func_0020ce84(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447600);
    *reinterpret_cast<int32_t*>(p + 8) = 0;
    *reinterpret_cast<int32_t*>(p + 4) = 1;
    *reinterpret_cast<uint32_t*>(p + 0x0c) = a0;
    *reinterpret_cast<uint32_t*>(p + 0x10) = a1;
}

// DECOMP_FUNC(0x0020ced4, 44)
void script_vm_func_0020ced4(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447a48);
    *reinterpret_cast<uint16_t*>(p + 0x0a) = 0;
    *reinterpret_cast<uint16_t*>(p + 0x0c) = 0;
    *reinterpret_cast<uint16_t*>(p + 6) = static_cast<uint16_t>(a0);
    *reinterpret_cast<uint16_t*>(p + 8) = static_cast<uint16_t>(a1);
    *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
    p[0x14] = 0;
}

// DECOMP_FUNC(0x0020cf00, 36)
void script_vm_func_0020cf00(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447a60);
    *reinterpret_cast<uint16_t*>(p + 8) = 0;
    *reinterpret_cast<uint16_t*>(p + 0x0a) = 0;
    *reinterpret_cast<uint16_t*>(p + 4) = static_cast<uint16_t>(a0);
    *reinterpret_cast<uint16_t*>(p + 6) = static_cast<uint16_t>(a1);
}

// DECOMP_FUNC(0x0020e5a4, 24)
uint32_t engine_func_0020e5a4(int32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00448c58);
    return *reinterpret_cast<uint32_t*>(p + a0 * 8 + 0x780);
}

// DECOMP_FUNC(0x0020e5bc, 24)
int script_vm_func_0020e5bc() {
    (*reinterpret_cast<uint8_t**>(0x0044cda0))[0x0c] = 1;
    return 1;
}

// DECOMP_FUNC(0x0020fdc8, 24)
uint32_t script_vm_func_0020fdc8(uint32_t a0) {
    if (a0 < 0x0bu) {
        return reinterpret_cast<const uint8_t*>(0x0040780c)[a0];
    }
    return 0x30;
}

// DECOMP_FUNC(0x002107b4, 16)
int32_t func_002107b4() {
    return *reinterpret_cast<const int8_t*>(0x004d4880 + 0x92);
}

// DECOMP_FUNC(0x00210f94, 28)
int camp_func_00210f94() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dad0);
    return p[0x125] != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00211688, 28)
int camp_func_00211688() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043db10);
    return p[0x15c] != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x0021176c, 32)
void func_0021176c(uint32_t a0, uint32_t a1) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0f8);
    *reinterpret_cast<int32_t*>(p + 0x14) = 2;
    *reinterpret_cast<uint16_t*>(p + 0x18) = static_cast<uint16_t>(a0);
    p[0x11] = static_cast<uint8_t>(a1);
}

// DECOMP_FUNC(0x002117e8, 60)
int func_002117e8(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e190);
    p[0x7c] = 3;
    *reinterpret_cast<uint32_t*>(p + 0x70) = a0;
    *reinterpret_cast<uint32_t*>(p + 0x74) = a0;
    p[0x81] = 0;
    *reinterpret_cast<uint32_t*>(p + 0x64) = 0;
    return 1;
}

// DECOMP_FUNC(0x00211b44, 40)
void func_00211b44(const uint32_t* a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433260);
    *reinterpret_cast<uint32_t*>(p + 0x508) = a0[0];
    *reinterpret_cast<uint32_t*>(p + 0x50c) = a0[1];
    *reinterpret_cast<uint32_t*>(p + 0x510) = a0[2];
}

// DECOMP_FUNC(0x00211b6c, 40)
void func_00211b6c(const uint32_t* a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433260);
    *reinterpret_cast<uint32_t*>(p + 0x514) = a0[0];
    *reinterpret_cast<uint32_t*>(p + 0x518) = a0[1];
    *reinterpret_cast<uint32_t*>(p + 0x51c) = a0[2];
}

// DECOMP_FUNC(0x00215918, 16)
int32_t ui_func_00215918() {
    return *reinterpret_cast<const int8_t*>(0x0044de28);
}

// DECOMP_FUNC(0x00215928, 16)
int32_t engine_func_00215928() {
    return *reinterpret_cast<const int8_t*>(0x0044de29);
}

// DECOMP_FUNC(0x00215b60, 64)
uint32_t func_00215b60(uint32_t a0) {
    uint8_t* base = *reinterpret_cast<uint8_t**>(0x0043e2ac);
    uint32_t* val = reinterpret_cast<uint32_t*>(base + 0x9870);
    uint32_t cur = *val;
    uint32_t res = (cur < a0) ? 0u : (cur - a0);
    *val = res;
    return res;
}

// DECOMP_FUNC(0x00215ba0, 32)
int script_vm_func_00215ba0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd50);
    return *reinterpret_cast<uint32_t*>(p + 4) == 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00215bc0, 24)
int32_t camp_func_00215bc0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd50);
    return *reinterpret_cast<const int8_t*>(p + 0x5c5);
}

// DECOMP_FUNC(0x002168b4, 28)
int ui_func_002168b4() {
    return *reinterpret_cast<uint32_t*>(0x0044dc50) == 0 ? 1 : 0;
}

// DECOMP_FUNC(0x0021e668, 24)
int script_vm_func_0021e668() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447e70);
    *reinterpret_cast<uint32_t*>(p + 0x6d4) = 0;
    return 0;
}

// DECOMP_FUNC(0x0021f3f8, 24)
uint32_t script_vm_func_0021f3f8(uint32_t a0) {
    if (a0 < 0x0bu) {
        return reinterpret_cast<const uint8_t*>(0x00407801)[a0];
    }
    return 0x50;
}

// DECOMP_FUNC(0x00220bf8, 24)
int32_t func_00220bf8() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    return *reinterpret_cast<const int8_t*>(p + 0x4c5);
}

// DECOMP_FUNC(0x00220c10, 24)
int32_t camp_func_00220c10() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    return *reinterpret_cast<const int8_t*>(p + 0x55c);
}

// DECOMP_FUNC(0x00220c28, 20)
void ui_func_00220c28(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    p[0x55c] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00221678, 72)
int func_00221678() {
    uint8_t* p1 = reinterpret_cast<uint8_t*>(0x0044ea80);
    *reinterpret_cast<uint32_t*>(p1 + 0x60) = 0;
    *reinterpret_cast<uint32_t*>(p1 + 0x64) = 0;
    *reinterpret_cast<uint32_t*>(p1 + 0x68) = 0;

    uint8_t* p2 = reinterpret_cast<uint8_t*>(0x0044fd88);
    *reinterpret_cast<uint32_t*>(p2 + 0x10) |= 0x10u;
    *reinterpret_cast<uint32_t*>(p2 + 0x80) |= 0x10u;
    *reinterpret_cast<uint32_t*>(p2 + 0x0c) = 0;
    *reinterpret_cast<uint32_t*>(p2 + 0x7c) = 0;
    return 0;
}

// DECOMP_FUNC(0x00221a60, 24)
void func_00221a60(float s0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433260);
    *reinterpret_cast<float*>(p + 0x520) = s0;
}

// DECOMP_FUNC(0x002227dc, 32)
uint32_t camp_func_002227dc() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e2ac);
    return p[0x00024baf];
}

// DECOMP_FUNC(0x00223a18, 28)
void func_00223a18(uint32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e2ac);
    *reinterpret_cast<uint32_t*>(p + 0x1f4dc) = a0;
}

// DECOMP_FUNC(0x00223be8, 24)
int32_t camp_func_00223be8() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd50);
    return *reinterpret_cast<const int8_t*>(p + 0x5c6);
}

// DECOMP_FUNC(0x00223fa0, 36)
int func_00223fa0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd68);
    return p[0x956c] == 0 ? 1 : 0;
}

// DECOMP_FUNC(0x00225134, 32)
int camp_func_00225134(const uint8_t* a0) {
    return *reinterpret_cast<const uint32_t*>(a0 + 0x2180) != 2u ? 1 : 0;
}

// DECOMP_FUNC(0x002253c8, 24)
int ui_func_002253c8() {
    return *reinterpret_cast<uint32_t*>(0x00434210) != 0 ? 1 : 0;
}

// DECOMP_FUNC(0x002253e0, 28)
int32_t camp_func_002253e0() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00434210);
    if (p == nullptr) {
        return 0;
    }
    return *reinterpret_cast<const int8_t*>(p + 0x2f5);
}

// DECOMP_FUNC(0x00225704, 76)
float func_00225704(float s0, float s1, float s2, float s3, float s4, float s5) {
    float t = s4 / s5;
    float tm1 = t - 1.0f;
    return s0 + (s0 - s2) * (2.0f * t - 3.0f) * (t * t) + (s4 * tm1) * (tm1 * s1 + t * s3);
}

// DECOMP_FUNC(0x00228b14, 28)
float func_00228b14(float s0, int32_t a0, int32_t a1) {
    (void)a0;
    union {
        uint32_t u;
        float f;
    } c = {0x3f2aaaabU};
    float scale = (a1 != 0) ? 1.5f : c.f;
    return s0 * scale;
}

// DECOMP_FUNC(0x00229c68, 60)
void func_00229c68(const uint8_t* const* a0) {
    const uint8_t* obj = *a0;
    uint32_t idx = *reinterpret_cast<const uint32_t*>(obj + 0x84);
    uint32_t flags = *reinterpret_cast<const uint32_t*>(obj + 0x7c);
    uint8_t* base = *reinterpret_cast<uint8_t**>(0x0043427c);
    base[idx * 0xf1c + 9] = (flags & 1u) ? 0x0a : 0x0b;
}

// DECOMP_FUNC(0x0022a018, 16)
uint32_t camp_func_0022a018() {
    return *reinterpret_cast<uint32_t*>(0x0043e2b4);
}

// DECOMP_FUNC(0x0022af18, 24)
void ui_func_0022af18(uint32_t a0, uint32_t a1) {
    uint32_t* p = *reinterpret_cast<uint32_t**>(0x00464fac);
    if (p != nullptr) {
        p[0] = a0;
        p[1] = a1;
    }
}

// DECOMP_FUNC(0x0022b130, 20)
void engine_func_0022b130(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e128))[0x20] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x0022cb04, 24)
uint8_t* unite_func_0022cb04(int32_t a0) {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044ea28);
    return p + a0 * 0x18;
}

// DECOMP_FUNC(0x0022e614, 36)
void engine_func_0022e614(uint8_t* a0) {
    float* f = reinterpret_cast<float*>(a0);
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    *reinterpret_cast<int32_t*>(a0 + 0x10) = -1;
}

// DECOMP_FUNC(0x0022e7c4, 24)
int32_t func_0022e7c4() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043dd24);
    return *reinterpret_cast<const int8_t*>(p + 0x74d);
}

// DECOMP_FUNC(0x0023077c, 20)
void engine_func_0023077c(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e140))[0x10] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00230f84, 20)
void shop_func_00230f84(uint32_t a0) {
    (*reinterpret_cast<uint8_t**>(0x0043e190))[0x32] = static_cast<uint8_t>(a0);
}

// DECOMP_FUNC(0x00231318, 32)
int func_00231318() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043da2c);
    return *reinterpret_cast<uint32_t*>(p + 0x10) != 1u ? 1 : 0;
}

// DECOMP_FUNC(0x00231b38, 28)
void func_00231b38(uint32_t a0, const uint32_t* a1) {
    (void)a0;
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    *reinterpret_cast<uint32_t*>(p + 0x38) = a1[0];
    *reinterpret_cast<uint32_t*>(p + 0x3c) = a1[1];
}

// DECOMP_FUNC(0x00231f44, 20)
float func_00231f44() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<float*>(p + 0x18);
}

// DECOMP_FUNC(0x00231f58, 20)
uint8_t* func_00231f58() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return p + 0x38;
}

// DECOMP_FUNC(0x00231f6c, 20)
uint32_t func_00231f6c() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<uint32_t*>(p + 0x0c);
}

// DECOMP_FUNC(0x002327c4, 20)
uint32_t func_002327c4() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<uint32_t*>(p + 0x10);
}

// DECOMP_FUNC(0x002327d8, 20)
uint32_t func_002327d8() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);
    return *reinterpret_cast<uint32_t*>(p + 0x28);
}

// DECOMP_FUNC(0x002327ec, 20)
uint8_t* func_002327ec() {
    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00447e88);
    return p + 0x1c;
}

// DECOMP_FUNC(0x00232800, 44)
void unite_func_00232800(uint8_t* a0, int32_t a1, int32_t a2, int32_t a3) {
    float* f = reinterpret_cast<float*>(a0);
    f[0] = static_cast<float>(a1);
    f[1] = static_cast<float>(a2);
    f[2] = 0.0f;
    f[3] = 0.0f;
    *reinterpret_cast<int32_t*>(a0 + 0x10) = a3;
}

// DECOMP_FUNC(0x002333ac, 16)
float func_002333ac() {
    return *reinterpret_cast<float*>(0x004d4680 + 0x84);
}

} // extern "C"
