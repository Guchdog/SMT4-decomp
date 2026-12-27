// Reserve 3DS guest VA range 0x00101000..0x00801000 (7 MiB) as the VERY FIRST
// input object in `.text` when linked at --image-base=0x00100000.
// On Windows load, host_main.cpp switches it to PAGE_READWRITE via VirtualProtect.
.text
.balign 4096
.globl _smt4_guest_arena_start
_smt4_guest_arena_start:
.space 0x00700000
.globl _smt4_guest_arena_end
_smt4_guest_arena_end:
