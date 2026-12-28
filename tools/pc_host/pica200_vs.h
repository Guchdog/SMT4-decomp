#ifndef SMT4_PC_HOST_PICA200_VS_H
#define SMT4_PC_HOST_PICA200_VS_H

// Standalone, zero-heap, bounds-checked PICA200 vertex-shader VM for SMT4's native PC port.
// Reads parsed DVLB/DVLP/DVLE binaries via nw4c_parser.h and executes real PICA200 instructions.

#include "nw4c_parser.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace smt4::pica {

struct Vec4 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 0.0f;

    float operator[](size_t i) const {
        return (&x)[i];
    }
    float& operator[](size_t i) {
        return (&x)[i];
    }
};

// Decode PICA200 24-bit float (1 sign, 7 exponent bias 63, 16 mantissa) to IEEE-754 float32.
inline float decode_float24(uint32_t raw) {
    raw &= 0x00FFFFFFu;
    if ((raw & 0x007FFFFFu) == 0u) {
        return (raw & 0x00800000u) ? -0.0f : 0.0f;
    }
    const uint32_t sign = (raw >> 23) & 1u;
    const uint32_t exp24 = (raw >> 16) & 0x7Fu;
    const uint32_t mant24 = raw & 0xFFFFu;
    const uint32_t exp32 = (exp24 == 0x7Fu) ? 0xFFu : (exp24 + (127u - 63u));
    const uint32_t f32_bits = (sign << 31) | (exp32 << 23) | (mant24 << 7);
    float out = 0.0f;
    std::memcpy(&out, &f32_bits, sizeof(out));
    return out;
}

inline const char* opcode_name(uint32_t op) {
    switch (op) {
        case 0x00: return "ADD";
        case 0x01: return "DP3";
        case 0x02: return "DP4";
        case 0x03: return "DPH";
        case 0x04: return "DST";
        case 0x05: return "EX2";
        case 0x06: return "LG2";
        case 0x07: return "LITP";
        case 0x08: return "MUL";
        case 0x09: return "SGE";
        case 0x0A: return "SLT";
        case 0x0B: return "FLR";
        case 0x0C: return "MAX";
        case 0x0D: return "MIN";
        case 0x0E: return "RCP";
        case 0x0F: return "RSQ";
        case 0x12: return "MOVA";
        case 0x13: return "MOV";
        case 0x18: return "DPHI";
        case 0x19: return "DSTI";
        case 0x1A: return "SGEI";
        case 0x1B: return "SLTI";
        case 0x20: return "BREAK";
        case 0x21: return "NOP";
        case 0x22: return "END";
        case 0x23: return "BREAKC";
        case 0x24: return "CALL";
        case 0x25: return "CALLC";
        case 0x26: return "CALLU";
        case 0x27: return "IFU";
        case 0x28: return "IFC";
        case 0x29: return "LOOP";
        case 0x2A: return "EMIT";
        case 0x2B: return "SETEMIT";
        case 0x2C: return "JMPC";
        case 0x2D: return "JMPU";
        case 0x2E:
        case 0x2F: return "CMP";
        case 0x30: case 0x31: case 0x32: case 0x33:
        case 0x34: case 0x35: case 0x36: case 0x37: return "MADI";
        case 0x38: case 0x39: case 0x3A: case 0x3B:
        case 0x3C: case 0x3D: case 0x3E: case 0x3F: return "MAD";
        default: return "UNK";
    }
}

struct VsState {
    Vec4 v[16]{};  // input attributes
    Vec4 r[16]{};  // temp registers
    Vec4 c[96]{};  // float uniforms / constants
    Vec4 o[16]{};  // output registers
    int32_t a0[2]{};
    bool cmp[2]{};
};

// Format operand descriptor bits for swizzle/negate/mask.
inline Vec4 read_src_swiz(const VsState& st, uint32_t reg, uint32_t swiz, bool neg) {
    Vec4 base{};
    if (reg < 0x10u) {
        base = st.v[reg];
    } else if (reg < 0x20u) {
        base = st.r[reg - 0x10u];
    } else if (reg < 0x80u) {
        base = st.c[reg - 0x20u];
    }
    Vec4 out{};
    out.x = base[(swiz >> 6) & 3u];
    out.y = base[(swiz >> 4) & 3u];
    out.z = base[(swiz >> 2) & 3u];
    out.w = base[(swiz >> 0) & 3u];
    if (neg) {
        out.x = -out.x;
        out.y = -out.y;
        out.z = -out.z;
        out.w = -out.w;
    }
    return out;
}

inline void write_dst_mask(VsState& st, uint32_t dst, uint32_t mask, const Vec4& val) {
    Vec4* target = nullptr;
    if (dst < 0x10u) {
        target = &st.o[dst];
    } else if (dst < 0x20u) {
        target = &st.r[dst - 0x10u];
    }
    if (!target) return;
    if (mask & 0x8u) target->x = val.x;
    if (mask & 0x4u) target->y = val.y;
    if (mask & 0x2u) target->z = val.z;
    if (mask & 0x1u) target->w = val.w;
}

// Load DVLE embedded float24 constant table into VsState::c[].
inline bool load_dvle_constants(const uint8_t* data, size_t size,
                                const smt4::nw4c::DvlbInfo& dvlb,
                                uint32_t dvle_idx, VsState& st) {
    if (!data || !dvlb.valid || dvle_idx >= dvlb.dvle_count) return false;
    const uint32_t dvle_off = dvlb.dvles[dvle_idx].offset;
    uint32_t const_rel = 0, const_cnt = 0;
    if (!smt4::nw4c::read_u32_le(data, size, static_cast<size_t>(dvle_off) + 0x18u, const_rel) ||
        !smt4::nw4c::read_u32_le(data, size, static_cast<size_t>(dvle_off) + 0x1Cu, const_cnt)) {
        return false;
    }
    const size_t base = static_cast<size_t>(dvle_off) + static_cast<size_t>(const_rel);
    for (uint32_t i = 0; i < const_cnt; ++i) {
        const size_t e = base + static_cast<size_t>(i) * 20u;
        uint16_t ctype = 0, reg = 0;
        if (!smt4::nw4c::read_u16_le(data, size, e, ctype) ||
            !smt4::nw4c::read_u16_le(data, size, e + 2u, reg)) {
            return false;
        }
        if (ctype == 2u && reg < 96u) {
            uint32_t r0 = 0, r1 = 0, r2 = 0, r3 = 0;
            if (!smt4::nw4c::read_u32_le(data, size, e + 4u, r0) ||
                !smt4::nw4c::read_u32_le(data, size, e + 8u, r1) ||
                !smt4::nw4c::read_u32_le(data, size, e + 12u, r2) ||
                !smt4::nw4c::read_u32_le(data, size, e + 16u, r3)) {
                return false;
            }
            st.c[reg] = { decode_float24(r0), decode_float24(r1),
                          decode_float24(r2), decode_float24(r3) };
        }
    }
    return true;
}

inline void disassemble_dvlb(const uint8_t* data, size_t size,
                             const smt4::nw4c::DvlbInfo& dvlb, FILE* fp) {
    if (!data || !dvlb.valid || !fp) return;
    for (uint32_t pc = 0; pc < dvlb.insn_count; ++pc) {
        uint32_t w = 0;
        if (!smt4::nw4c::read_u32_le(data, size, dvlb.code_offset + pc * 4u, w)) break;
        const uint32_t op = (w >> 26) & 0x3Fu;
        const char* name = opcode_name(op);
        if (op == 0x21u || op == 0x22u || op == 0x20u || op == 0x2Au) {
            std::fprintf(fp, "  [%2u] %s\n", pc, name);
        } else if (op == 0x24u) {
            const uint32_t target = (w >> 10) & 0xFFFu;
            const uint32_t count = w & 0xFFu;
            std::fprintf(fp, "  [%2u] CALL pc=%u count=%u\n", pc, target, count);
        } else {
            const uint32_t dst = (w >> 21) & 0x1Fu;
            const uint32_t src1 = (w >> 12) & 0x7Fu;
            const uint32_t src2 = (w >> 7) & 0x1Fu;
            const uint32_t desc_idx = w & 0x7Fu;
            std::fprintf(fp, "  [%2u] %-4s dst=0x%02x src1=0x%02x src2=0x%02x desc=%u\n",
                         pc, name, dst, src1, src2, desc_idx);
        }
    }
}

// Execute a parsed DVLB vertex shader starting from DVLE[dvle_idx].main_start.
// Bounds-checked against max_steps to guarantee termination on malformed shaders.
inline bool execute_vs(const uint8_t* data, size_t size,
                       const smt4::nw4c::DvlbInfo& dvlb, uint32_t dvle_idx,
                       VsState& st, uint32_t max_steps = 512u,
                       uint32_t* out_steps = nullptr) {
    if (!data || !dvlb.valid || dvle_idx >= dvlb.dvle_count) return false;
    struct CallFrame { uint32_t ret_pc; uint32_t end_pc; };
    CallFrame stack[8]{};
    int sp = 0;

    uint32_t pc = dvlb.dvles[dvle_idx].main_start;
    uint32_t steps = 0;
    bool finished = false;

    while (steps < max_steps) {
        if (pc >= dvlb.insn_count) return false;
        uint32_t w = 0;
        if (!smt4::nw4c::read_u32_le(data, size, dvlb.code_offset + pc * 4u, w)) return false;
        ++steps;

        const uint32_t op = (w >> 26) & 0x3Fu;
        uint32_t next_pc = pc + 1u;

        if (op == 0x22u) { // END
            finished = true;
            break;
        } else if (op == 0x21u) { // NOP
            // no-op
        } else if (op == 0x24u) { // CALL
            const uint32_t target = (w >> 10) & 0xFFFu;
            const uint32_t count = w & 0xFFu;
            if (sp >= 8 || target >= dvlb.insn_count) return false;
            stack[sp++] = { pc + 1u, target + count };
            next_pc = target;
        } else if (op == 0x2Cu) { // JMPC
            const uint32_t target = (w >> 10) & 0xFFFu;
            const bool cond_x = ((w >> 25) & 1u) ? st.cmp[0] : !st.cmp[0];
            const bool cond_y = ((w >> 24) & 1u) ? st.cmp[1] : !st.cmp[1];
            const bool ref_op = ((w >> 22) & 3u) == 0u ? (cond_x || cond_y) :
                                ((w >> 22) & 3u) == 1u ? (cond_x && cond_y) :
                                ((w >> 22) & 3u) == 2u ? cond_x : cond_y;
            if (ref_op) next_pc = target;
        } else {
            const uint32_t dst = (w >> 21) & 0x1Fu;
            const uint32_t src1_reg = (w >> 12) & 0x7Fu;
            const uint32_t src2_reg = (w >> 7) & 0x1Fu;
            const uint32_t desc_idx = w & 0x7Fu;
            if (desc_idx >= dvlb.desc_count) return false;

            uint32_t dlo = 0, dhi = 0;
            if (!smt4::nw4c::read_u32_le(data, size, dvlb.desc_offset + desc_idx * 8u, dlo) ||
                !smt4::nw4c::read_u32_le(data, size, dvlb.desc_offset + desc_idx * 8u + 4u, dhi)) {
                return false;
            }
            const uint64_t desc = static_cast<uint64_t>(dlo) | (static_cast<uint64_t>(dhi) << 32);
            const uint32_t dst_mask = static_cast<uint32_t>(desc & 0xFu);
            const bool src1_neg = ((desc >> 4) & 1u) != 0u;
            const uint32_t src1_swiz = static_cast<uint32_t>((desc >> 5) & 0xFFu);
            const bool src2_neg = ((desc >> 13) & 1u) != 0u;
            const uint32_t src2_swiz = static_cast<uint32_t>((desc >> 14) & 0xFFu);

            const Vec4 s1 = read_src_swiz(st, src1_reg, src1_swiz, src1_neg);
            const Vec4 s2 = read_src_swiz(st, src2_reg, src2_swiz, src2_neg);
            Vec4 res{};

            switch (op) {
                case 0x00u: // ADD
                    res = { s1.x + s2.x, s1.y + s2.y, s1.z + s2.z, s1.w + s2.w };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                case 0x01u: { // DP3
                    const float dp = s1.x * s2.x + s1.y * s2.y + s1.z * s2.z;
                    res = { dp, dp, dp, dp };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                }
                case 0x02u: { // DP4
                    const float dp = s1.x * s2.x + s1.y * s2.y + s1.z * s2.z + s1.w * s2.w;
                    res = { dp, dp, dp, dp };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                }
                case 0x03u: { // DPH
                    const float dp = s1.x * s2.x + s1.y * s2.y + s1.z * s2.z + s2.w;
                    res = { dp, dp, dp, dp };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                }
                case 0x08u: // MUL
                    res = { s1.x * s2.x, s1.y * s2.y, s1.z * s2.z, s1.w * s2.w };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                case 0x09u: // SGE
                    res = { s1.x >= s2.x ? 1.0f : 0.0f, s1.y >= s2.y ? 1.0f : 0.0f,
                            s1.z >= s2.z ? 1.0f : 0.0f, s1.w >= s2.w ? 1.0f : 0.0f };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                case 0x0Au: // SLT
                    res = { s1.x < s2.x ? 1.0f : 0.0f, s1.y < s2.y ? 1.0f : 0.0f,
                            s1.z < s2.z ? 1.0f : 0.0f, s1.w < s2.w ? 1.0f : 0.0f };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                case 0x0Bu: // FLR
                    res = { std::floor(s1.x), std::floor(s1.y), std::floor(s1.z), std::floor(s1.w) };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                case 0x0Cu: // MAX
                    res = { s1.x > s2.x ? s1.x : s2.x, s1.y > s2.y ? s1.y : s2.y,
                            s1.z > s2.z ? s1.z : s2.z, s1.w > s2.w ? s1.w : s2.w };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                case 0x0Du: // MIN
                    res = { s1.x < s2.x ? s1.x : s2.x, s1.y < s2.y ? s1.y : s2.y,
                            s1.z < s2.z ? s1.z : s2.z, s1.w < s2.w ? s1.w : s2.w };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                case 0x0Eu: { // RCP
                    const float inv = (s1.x != 0.0f) ? (1.0f / s1.x) : 0.0f;
                    res = { inv, inv, inv, inv };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                }
                case 0x0Fu: { // RSQ
                    const float inv = (s1.x > 0.0f) ? (1.0f / std::sqrt(s1.x)) : 0.0f;
                    res = { inv, inv, inv, inv };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                }
                case 0x12u: // MOVA
                    st.a0[0] = static_cast<int32_t>(s1.x);
                    st.a0[1] = static_cast<int32_t>(s1.y);
                    break;
                case 0x13u: // MOV
                    write_dst_mask(st, dst, dst_mask, s1);
                    break;
                case 0x05u: { // EX2
                    const float e = std::exp2(s1.x);
                    res = { e, e, e, e };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                }
                case 0x06u: { // LG2
                    const float l = (s1.x > 0.0f) ? std::log2(s1.x) : 0.0f;
                    res = { l, l, l, l };
                    write_dst_mask(st, dst, dst_mask, res);
                    break;
                }
                default:
                    if (op >= 0x38u) { // MAD
                        const uint32_t m_dst = (w >> 24) & 0x1Fu;
                        const uint32_t m_s1r = (w >> 17) & 0x7Fu;
                        const uint32_t m_s2r = (w >> 10) & 0x1Fu;
                        const uint32_t m_s3r = (w >> 5) & 0x1Fu;
                        const uint32_t m_di  = w & 0x1Fu;
                        if (m_di >= dvlb.desc_count) return false;
                        uint32_t mlo = 0, mhi = 0;
                        if (!smt4::nw4c::read_u32_le(data, size, dvlb.desc_offset + m_di * 8u, mlo) ||
                            !smt4::nw4c::read_u32_le(data, size, dvlb.desc_offset + m_di * 8u + 4u, mhi)) {
                            return false;
                        }
                        const uint64_t mdesc = static_cast<uint64_t>(mlo) | (static_cast<uint64_t>(mhi) << 32);
                        const Vec4 ms1 = read_src_swiz(st, m_s1r, static_cast<uint32_t>((mdesc >> 5) & 0xFFu), ((mdesc >> 4) & 1u) != 0u);
                        const Vec4 ms2 = read_src_swiz(st, m_s2r, static_cast<uint32_t>((mdesc >> 14) & 0xFFu), ((mdesc >> 13) & 1u) != 0u);
                        const Vec4 ms3 = read_src_swiz(st, m_s3r, static_cast<uint32_t>((mdesc >> 23) & 0xFFu), ((mdesc >> 22) & 1u) != 0u);
                        res = { ms1.x * ms2.x + ms3.x, ms1.y * ms2.y + ms3.y,
                                ms1.z * ms2.z + ms3.z, ms1.w * ms2.w + ms3.w };
                        write_dst_mask(st, m_dst, static_cast<uint32_t>(mdesc & 0xFu), res);
                    } else {
                        return false; // unsupported opcode
                    }
                    break;
            }
        }

        while (sp > 0 && next_pc >= stack[sp - 1].end_pc) {
            next_pc = stack[--sp].ret_pc;
        }
        pc = next_pc;
    }

    if (out_steps) *out_steps = steps;
    return finished;
}

} // namespace smt4::pica

#endif // SMT4_PC_HOST_PICA200_VS_H
