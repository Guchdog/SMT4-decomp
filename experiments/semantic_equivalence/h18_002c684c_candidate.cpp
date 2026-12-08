#include "types.h"

extern "C" void* AsdMem_AllocAlign(u32 a0, u32 a1, u32 a2, u32 size, u32 flag);

extern "C" void* h18_002c684c_candidate(u32 size) {
    return AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 1u);
}
