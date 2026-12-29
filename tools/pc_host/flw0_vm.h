#pragma once
// Zero-heap, bounds-checked Atlus FLW0 FlowScript bytecode VM.
// Executes real SMT4 .bf scripts (e.g. camp/config.bf, saveLoadUI/saveloadUI.bf)
// with a deterministic operand stack, step limit, and host COMM callback.

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "flw0_parser.h"

namespace smt4::flw0 {

static constexpr uint16_t OP_PUSHI   = 0x00u; // next u32 word pushed as int32
static constexpr uint16_t OP_PUSHF   = 0x01u; // next u32 word pushed as raw float bits
static constexpr uint16_t OP_PUSHIX  = 0x04u; // push global/local int slot
static constexpr uint16_t OP_PROC    = 0x07u; // procedure entry marker
static constexpr uint16_t OP_COMM    = 0x08u; // invoke host function (arg = comm_id)
static constexpr uint16_t OP_END     = 0x09u; // return from procedure
static constexpr uint16_t OP_JUMP    = 0x0Au; // unconditional jump to opcode index
static constexpr uint16_t OP_CALL    = 0x0Cu; // call procedure by opcode index
static constexpr uint16_t OP_PUSHREG = 0x0Du; // push last COMM return value
static constexpr uint16_t OP_BEQ     = 0x0Fu; // pop cond; if == 0 jump to opcode index
static constexpr uint16_t OP_PUSHIS  = 0x1Cu; // push sign-extended 16-bit immediate
static constexpr uint16_t OP_PUSHS   = 0x1Du; // push 16-bit immediate (SMT4 msg/arg id)
static constexpr uint16_t OP_PUSHLI  = 0x1Eu; // push local int variable (arg = slot)
static constexpr uint16_t OP_POPLI   = 0x20u; // pop top (or reg_ret) into local int variable
static constexpr uint16_t OP_POP     = 0x22u; // discard top / pop barrier after COMM

static constexpr size_t kMaxStack = 64u;
static constexpr size_t kMaxCallDepth = 16u;
static constexpr size_t kMaxLocals = 32u;

typedef int32_t (*CommCallback)(uint32_t comm_id, const int32_t* args, uint32_t arg_count, void* user);

struct VmResult {
    bool     ok = false;
    bool     ended = false;
    uint32_t steps = 0;
    uint32_t comm_calls = 0;
    int32_t  last_ret = 0;
};

inline uint16_t read_u16_le(const uint8_t* p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

inline int find_proc_index(const Flw0Info& info, const char* name) {
    if (!name) return -1;
    for (uint32_t i = 0; i < info.proc_count; ++i) {
        if (std::strcmp(info.procs[i].name, name) == 0) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

inline VmResult run_proc(
    const uint8_t* data,
    size_t size,
    const Flw0Info& info,
    uint32_t proc_idx,
    CommCallback on_comm,
    void* user,
    uint32_t max_steps = 256u) {
    VmResult res{};
    if (!data || proc_idx >= info.proc_count || info.opcode_count == 0u) return res;
    if (info.bytecode_offset > size) return res;
    const size_t bc_bytes = static_cast<size_t>(info.opcode_count) * 4u;
    if (bc_bytes > size - info.bytecode_offset) return res;

    uint32_t pc = info.procs[proc_idx].code_index;
    if (pc >= info.opcode_count) return res;

    int32_t stack[kMaxStack]{};
    uint32_t sp = 0u;
    int32_t locals[kMaxLocals]{};
    uint32_t call_stack[kMaxCallDepth]{};
    uint32_t csp = 0u;
    int32_t reg_ret = 0;

    while (res.steps < max_steps) {
        if (pc >= info.opcode_count) return res; // out-of-bounds PC
        const uint8_t* ip = data + info.bytecode_offset + static_cast<size_t>(pc) * 4u;
        const uint16_t op = read_u16_le(ip + 0);
        const uint16_t arg = read_u16_le(ip + 2);
        ++res.steps;
        ++pc;

        switch (op) {
            case OP_PROC:
                break;
            case OP_PUSHS:
                if (sp >= kMaxStack) return res;
                stack[sp++] = static_cast<int32_t>(arg);
                break;
            case OP_PUSHIS:
                if (sp >= kMaxStack) return res;
                stack[sp++] = static_cast<int32_t>(static_cast<int16_t>(arg));
                break;
            case OP_PUSHI:
            case OP_PUSHF: {
                if (pc >= info.opcode_count || sp >= kMaxStack) return res;
                const uint8_t* wp = data + info.bytecode_offset + static_cast<size_t>(pc) * 4u;
                stack[sp++] = static_cast<int32_t>(read_u32_le(wp));
                ++pc;
                break;
            }
            case OP_PUSHREG:
                if (sp >= kMaxStack) return res;
                stack[sp++] = reg_ret;
                break;
            case OP_PUSHIX:
            case OP_PUSHLI:
                if (sp >= kMaxStack || arg >= kMaxLocals) return res;
                stack[sp++] = locals[arg];
                break;
            case OP_POPLI:
                if (arg >= kMaxLocals) return res;
                locals[arg] = (sp > 0u) ? stack[--sp] : reg_ret;
                break;
            case OP_POP:
                if (sp > 0u) --sp;
                break;
            case OP_COMM: {
                ++res.comm_calls;
                const uint32_t argc = sp;
                if (on_comm) {
                    reg_ret = on_comm(static_cast<uint32_t>(arg), stack, argc, user);
                } else {
                    reg_ret = 0;
                }
                res.last_ret = reg_ret;
                sp = 0u;
                break;
            }
            case OP_JUMP:
                if (arg >= info.opcode_count) return res;
                pc = arg;
                break;
            case OP_BEQ: {
                if (sp == 0u || arg >= info.opcode_count) return res;
                const int32_t cond = stack[--sp];
                if (cond == 0) pc = arg;
                break;
            }
            case OP_CALL:
                if (csp >= kMaxCallDepth || arg >= info.opcode_count) return res;
                call_stack[csp++] = pc;
                pc = arg;
                break;
            case OP_END:
                if (csp > 0u) {
                    pc = call_stack[--csp];
                } else {
                    res.ok = true;
                    res.ended = true;
                    return res;
                }
                break;
            default:
                return res; // unknown/unsupported opcode
        }
    }
    return res; // exceeded max_steps
}

} // namespace smt4::flw0
