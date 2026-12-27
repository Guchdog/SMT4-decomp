#ifndef SMT4_HOST_MEMORY_H
#define SMT4_HOST_MEMORY_H

#if !defined(__arm__) || defined(SMT4_HOST_BUILD)

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>

// Match project primitive typedefs if types.h has not yet been included.
#ifndef SMT4_TYPES_H
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using s8 = int8_t;
using s16 = int16_t;
using s32 = int32_t;
using s64 = int64_t;
#endif

namespace smt4 {

// Default guest memory window matching the 3DS SMT4 image (.text/.rodata/.data/.bss)
// plus configurable scratch heap / stack / IO regions for Paso 3 HAL integration.
constexpr u32 kGuestCodeBase = 0x00100000u;
constexpr u32 kGuestDefaultArenaSize = 0x02000000u; // 32 MiB flat arena
constexpr u32 kGuestIoBase = 0x10000000u;
constexpr u32 kGuestIoSize = 0x00100000u;

using HostSvcHandler = u32 (*)(u32 imm, u32 r0, u32 r1, u32 r2, u32 r3, void* user);
using HostIoReadHandler = u32 (*)(u32 addr, u32 width, void* user);
using HostIoWriteHandler = void (*)(u32 addr, u32 width, u32 value, void* user);

struct HostMemory {
    u8* arena = nullptr;
    u32 arena_base = kGuestCodeBase;
    u32 arena_size = kGuestDefaultArenaSize;
    u32 tls_ptr = 0u;
    bool bounds_check = true;

    HostSvcHandler svc_handler = nullptr;
    void* svc_user = nullptr;
    HostIoReadHandler io_read = nullptr;
    HostIoWriteHandler io_write = nullptr;
    void* io_user = nullptr;

    inline u8* translate(u32 guest_addr, u32 width) const {
        if (arena == nullptr) {
            return nullptr;
        }
        if (guest_addr >= arena_base) {
            const u32 off = guest_addr - arena_base;
            if (off <= arena_size && width <= (arena_size - off)) {
                return arena + off;
            }
        }
        return nullptr;
    }

    inline u32 read_u(u32 addr, u32 width) const {
        if (io_read != nullptr && addr >= kGuestIoBase && addr < (kGuestIoBase + kGuestIoSize)) {
            return io_read(addr, width, io_user);
        }
        u8* p = translate(addr, width);
        if (p == nullptr) {
            return 0u;
        }
        if (width == 1u) {
            return *p;
        }
        if (width == 2u) {
            u16 v = 0;
            std::memcpy(&v, p, 2);
            return v;
        }
        u32 v = 0;
        std::memcpy(&v, p, 4);
        return v;
    }

    inline void write_u(u32 addr, u32 width, u32 val) const {
        if (io_write != nullptr && addr >= kGuestIoBase && addr < (kGuestIoBase + kGuestIoSize)) {
            io_write(addr, width, val, io_user);
            return;
        }
        u8* p = translate(addr, width);
        if (p == nullptr) {
            return;
        }
        if (width == 1u) {
            *p = static_cast<u8>(val);
        } else if (width == 2u) {
            u16 v = static_cast<u16>(val);
            std::memcpy(p, &v, 2);
        } else {
            std::memcpy(p, &val, 4);
        }
    }
};

inline HostMemory& host_memory() {
    static HostMemory mem;
    return mem;
}

} // namespace smt4

// C hooks for Paso 3 HAL / runtime harness integration.
extern "C" inline void smt4_host_set_arena(u8* buf, u32 base, u32 size) {
    auto& m = smt4::host_memory();
    m.arena = buf;
    m.arena_base = base;
    m.arena_size = size;
}

extern "C" inline void smt4_host_set_tls(u32 tls_guest_addr) {
    smt4::host_memory().tls_ptr = tls_guest_addr;
}

extern "C" inline void smt4_host_register_svc_handler(smt4::HostSvcHandler fn, void* user) {
    auto& m = smt4::host_memory();
    m.svc_handler = fn;
    m.svc_user = user;
}

extern "C" inline void smt4_host_register_io_handlers(
    smt4::HostIoReadHandler rd, smt4::HostIoWriteHandler wr, void* user) {
    auto& m = smt4::host_memory();
    m.io_read = rd;
    m.io_write = wr;
    m.io_user = user;
}

// ---------------------------------------------------------------------------
// Portable replacement for per-TU H18_CFG_HELPERS_H on 64-bit host builds.
// Defining H18_CFG_HELPERS_H prevents TUs from emitting ARM-only inline asm.
// ---------------------------------------------------------------------------
#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#ifndef H18_CFG_SEL_HELPERS_H
#define H18_CFG_SEL_HELPERS_H
#endif

static inline float _cfg_f32(u32 v) { float f; std::memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; std::memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; std::memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; std::memcpy(&v, &d, 8); return v; }

static inline float _cfg_sqrtf(float x) { return std::sqrt(x); }
static inline u32 _cfg_get_tls(void) { return smt4::host_memory().tls_ptr; }

static inline u32 _cfg_svc(u32 imm, u32 r0 = 0u, u32 r1 = 0u, u32 r2 = 0u, u32 r3 = 0u) {
    auto& m = smt4::host_memory();
    if (m.svc_handler != nullptr) {
        return m.svc_handler(imm, r0, r1, r2, r3, m.svc_user);
    }
    return 0u;
}

static inline u32 _cfg_rd8(u32 a) { return smt4::host_memory().read_u(a, 1u); }
static inline u32 _cfg_rd8s(u32 a) { return static_cast<u32>(static_cast<s32>(static_cast<s8>(_cfg_rd8(a)))); }
static inline u32 _cfg_rd16(u32 a) { return smt4::host_memory().read_u(a, 2u); }
static inline u32 _cfg_rd16s(u32 a) { return static_cast<u32>(static_cast<s32>(static_cast<s16>(_cfg_rd16(a)))); }
static inline u32 _cfg_rd32(u32 a) { return smt4::host_memory().read_u(a, 4u); }
static inline void _cfg_wr8(u32 a, u32 v) { smt4::host_memory().write_u(a, 1u, v); }
static inline void _cfg_wr16(u32 a, u32 v) { smt4::host_memory().write_u(a, 2u, v); }
static inline void _cfg_wr32(u32 a, u32 v) { smt4::host_memory().write_u(a, 4u, v); }

static inline void _cfg_zero_sp(u8* p, u32 n) { std::memset(p, 0, n); }
static inline u32 _cfg_ror32(u32 v, u32 s) { s &= 31u; return s ? ((v >> s) | (v << (32u - s))) : v; }
static inline u32 _cfg_asr32(u32 v, u32 s) { return static_cast<u32>(static_cast<s32>(v) >> (s & 31u)); }

static inline u32 _cfg_add_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u64 wide = static_cast<u64>(a) + static_cast<u64>(b);
    u32 r = static_cast<u32>(wide);
    N = (r >> 31) != 0; Z = (r == 0); C = (wide >> 32) != 0;
    V = (((~(a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}

static inline u32 _cfg_sub_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u32 r = a - b;
    N = (r >> 31) != 0; Z = (r == 0); C = (a >= b);
    V = ((((a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}

static inline void _cfg_logic_f(u32 r, bool& N, bool& Z) { N = (r >> 31) != 0; Z = (r == 0); }
static inline u32 _cfg_clz32(u32 v) { return v ? static_cast<u32>(__builtin_clz(v)) : 32u; }
static inline u32 _cfg_rev32(u32 v) { return __builtin_bswap32(v); }
static inline u32 _cfg_rev16(u32 v) { return ((v & 0x00FF00FFu) << 8) | ((v & 0xFF00FF00u) >> 8); }
static inline u32 _cfg_sbfx(u32 v, u32 lsb, u32 w) {
    return static_cast<u32>((static_cast<s32>(v << (32u - lsb - w))) >> (32u - w));
}

static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}

static inline u32 _cfg_uhadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) >> 1;
        r |= (s << (i * 8u));
    }
    return r;
}

static inline u32 _cfg_uqadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        if (s > 0xFFu) s = 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}

static inline u32 _cfg_uqsub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 x = (a >> (i * 8u)) & 0xFFu;
        u32 y = (b >> (i * 8u)) & 0xFFu;
        u32 d = (x > y) ? (x - y) : 0u;
        r |= (d << (i * 8u));
    }
    return r;
}

static inline u32 _cfg_uadd8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        if (s >= 0x100u) ge |= (1u << i);
        r |= ((s & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}

static inline u32 _cfg_ssub8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        s32 d = static_cast<s32>(static_cast<s8>((a >> (i * 8u)) & 0xFFu))
              - static_cast<s32>(static_cast<s8>((b >> (i * 8u)) & 0xFFu));
        if (d >= 0) ge |= (1u << i);
        r |= ((static_cast<u32>(d) & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}

static inline u32 _cfg_sel(u32 rn, u32 rm, u32 GE) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 lane = ((GE >> i) & 1u) ? ((rn >> (i * 8u)) & 0xFFu) : ((rm >> (i * 8u)) & 0xFFu);
        r |= (lane << (i * 8u));
    }
    return r;
}

#endif // H18_CFG_HELPERS_H

#endif // !defined(__arm__) || defined(SMT4_HOST_BUILD)
#endif // SMT4_HOST_MEMORY_H
