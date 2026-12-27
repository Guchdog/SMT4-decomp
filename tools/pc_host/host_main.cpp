// Native Windows i686 PC host boot harness for SMT4decomp.
// Lives outside src/ so the ARMv6K build remains strictly 204 game TUs.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "smt4/host_memory.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

extern "C" {
u16* crt_func_00100c74(u16* dst, const u16* src, u32 n);
uint64_t _ZN2nn2os13GetSystemTickEv(void);
uint32_t engine_svc_002addd4(uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3);
}

static u32 g_svc_calls = 0;

static u32 host_svc_logger(u32 imm, u32 r0, u32 r1, u32 r2, u32 r3, void* /*user*/) {
    ++g_svc_calls;
    std::printf("[SVC] #0x%08x r0=0x%x r1=0x%x r2=0x%x r3=0x%x\n", imm, r0, r1, r2, r3);
    return 0u;
}

static bool read_file_slice(FILE* fp, long offset, u8* dst, size_t size) {
    if (std::fseek(fp, offset, SEEK_SET) != 0) {
        return false;
    }
    return std::fread(dst, 1, size, fp) == size;
}

#if defined(_WIN32)
static LRESULT CALLBACK smt4_host_wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);

        // Background
        HBRUSH bg = CreateSolidBrush(RGB(16, 20, 28));
        FillRect(hdc, &rc, bg);
        DeleteObject(bg);

        // Dual-screen 3DS layout: Top 400x240, Bottom 320x240 (centered)
        const int top_x = (rc.right - 400) / 2;
        const int top_y = 20;
        RECT top_rc = { top_x, top_y, top_x + 400, top_y + 240 };

        const int bot_x = (rc.right - 320) / 2;
        const int bot_y = top_y + 240 + 20;
        RECT bot_rc = { bot_x, bot_y, bot_x + 320, bot_y + 240 };

        HBRUSH screen_top = CreateSolidBrush(RGB(28, 38, 56));
        HBRUSH screen_bot = CreateSolidBrush(RGB(22, 30, 44));
        HBRUSH border = CreateSolidBrush(RGB(96, 140, 200));

        FillRect(hdc, &top_rc, screen_top);
        FrameRect(hdc, &top_rc, border);
        FillRect(hdc, &bot_rc, screen_bot);
        FrameRect(hdc, &bot_rc, border);

        DeleteObject(screen_top);
        DeleteObject(screen_bot);
        DeleteObject(border);

        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(220, 232, 248));
        DrawTextA(hdc,
                  "SMT4 Native PC Host (i686-w64-mingw32)\nTop Screen Framebuffer (400 x 240)\nHostMemory Boot OK",
                  -1, &top_rc, DT_CENTER | DT_VCENTER | DT_WORDBREAK);
        DrawTextA(hdc,
                  "Bottom Screen Framebuffer (320 x 240)\n204 TUs linked | 0 unresolved",
                  -1, &bot_rc, DT_CENTER | DT_VCENTER | DT_WORDBREAK);

        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) {
            PostQuitMessage(0);
            return 0;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        break;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

static int run_win32_window(void) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = smt4_host_wndproc;
    wc.hInstance = GetModuleHandleA(nullptr);
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
    wc.lpszClassName = "SMT4NativeHostWnd";
    if (!RegisterClassA(&wc)) {
        std::fprintf(stderr, "ERROR: RegisterClassA failed\n");
        return 10;
    }

    HWND hwnd = CreateWindowExA(
        0,
        wc.lpszClassName,
        "Shin Megami Tensei IV — Native PC Host",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        460, 580,
        nullptr, nullptr, wc.hInstance, nullptr
    );
    if (!hwnd) {
        std::fprintf(stderr, "ERROR: CreateWindowExA failed\n");
        return 11;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
#endif

int main(int argc, char** argv) {
    const char* code_bin_path = "extracted/exefs/code.bin";
    bool open_window = false;
    bool self_test = false;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--window") == 0) {
            open_window = true;
        } else if (std::strcmp(argv[i], "--self-test") == 0) {
            self_test = true;
        } else if (std::strcmp(argv[i], "--code-bin") == 0 && i + 1 < argc) {
            code_bin_path = argv[++i];
        } else {
            code_bin_path = argv[i];
        }
    }

    std::printf("=== SMT4 Native PC Host (i686-w64-mingw32) Boot Banner ===\n");
    std::printf("Pointer size: %zu bytes (32-bit guest ABI aligned)\n", sizeof(void*));

    // Allocate and initialize 32 MiB flat guest arena at 0x00100000.
    // Use calloc/free rather than operator new so we do not touch uninitialized game AsdMem_Alloc.
    constexpr u32 kBase = smt4::kGuestCodeBase;         // 0x00100000
    constexpr u32 kSize = smt4::kGuestDefaultArenaSize; // 0x02000000 (32 MiB)
    u8* arena = static_cast<u8*>(std::calloc(kSize, 1));
    if (!arena) {
        std::fprintf(stderr, "ERROR: failed to allocate 32 MiB arena\n");
        return 1;
    }
    smt4_host_set_arena(arena, kBase, kSize);
    smt4_host_register_svc_handler(host_svc_logger, nullptr);
    smt4_host_set_tls(kBase + 0x01F00000u);

    auto& mem = smt4::host_memory();
    std::printf("HostMemory ready: base=0x%08x size=%u bytes (32 MiB) tls=0x%08x\n",
                mem.arena_base, mem.arena_size, mem.tls_ptr);

    // Load real .rodata and .data from extracted/exefs/code.bin and zero .bss.
    constexpr long kRodataFileOff = 0x2FF000;
    constexpr u32  kRodataVA      = 0x003FF000u;
    constexpr u32  kRodataSize    = 0x0002BB78u;

    constexpr long kDataFileOff   = 0x32B000;
    constexpr u32  kDataVA        = 0x0042B000u;
    constexpr u32  kDataSize      = 0x0004B644u;

    constexpr u32  kBssVA         = 0x00477000u;
    constexpr u32  kBssSize       = 0x000797F0u;

    FILE* fp = std::fopen(code_bin_path, "rb");
    if (!fp) {
        std::free(arena);
        std::fprintf(stderr, "ERROR: failed to open %s\n", code_bin_path);
        return 1;
    }

    u8* ro_dst = mem.translate(kRodataVA, kRodataSize);
    u8* da_dst = mem.translate(kDataVA, kDataSize);
    u8* bs_dst = mem.translate(kBssVA, kBssSize);
    if (!ro_dst || !da_dst || !bs_dst) {
        std::fclose(fp);
        std::free(arena);
        std::fprintf(stderr, "ERROR: HostMemory translate failed\n");
        return 2;
    }

    if (!read_file_slice(fp, kRodataFileOff, ro_dst, kRodataSize) ||
        !read_file_slice(fp, kDataFileOff, da_dst, kDataSize)) {
        std::fclose(fp);
        std::free(arena);
        std::fprintf(stderr, "ERROR: failed to read code.bin sections\n");
        return 3;
    }
    std::fclose(fp);
    std::memset(bs_dst, 0, kBssSize);

    std::printf("Loaded code.bin sections from %s:\n", code_bin_path);
    std::printf("  .rodata: VA=0x%08x size=0x%x (%u bytes)\n", kRodataVA, kRodataSize, kRodataSize);
    std::printf("  .data  : VA=0x%08x size=0x%x (%u bytes)\n", kDataVA, kDataSize, kDataSize);
    std::printf("  .bss   : VA=0x%08x size=0x%x (%u bytes zeroed)\n", kBssVA, kBssSize, kBssSize);

    // Verify real .rodata strings via HostMemory::translate.
    const char* s1 = reinterpret_cast<const char*>(mem.translate(0x003FF148u, 17));
    const char* s2 = reinterpret_cast<const char*>(mem.translate(0x003FF194u, 25));
    const char* s3 = reinterpret_cast<const char*>(mem.translate(0x00400BD8u, 12));
    std::printf("HostMemory .rodata readback:\n");
    std::printf("  0x003FF148 = \"%s\"\n", s1 ? s1 : "<null>");
    std::printf("  0x003FF194 = \"%s\"\n", s2 ? s2 : "<null>");
    std::printf("  0x00400BD8 = \"%s\"\n", s3 ? s3 : "<null>");

    // Smoke-call 1: real compiled game function `crt_func_00100c74` (UTF-16 padded copy).
    const u16 src16[] = { 'S', 'M', 'T', '4', 0 };
    u16 dst16[8] = { 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF };
    u16* ret = crt_func_00100c74(dst16, src16, 8u);
    std::printf("Call crt_func_00100c74 (real compiled TU func): ret==dst(%d) chars=[%c%c%c%c] pad=[%u,%u,%u,%u]\n",
                (ret == dst16) ? 1 : 0,
                static_cast<char>(dst16[0]), static_cast<char>(dst16[1]),
                static_cast<char>(dst16[2]), static_cast<char>(dst16[3]),
                dst16[4], dst16[5], dst16[6], dst16[7]);

    // Smoke-call 2: nn::os::GetSystemTick shim + SVC logger hook.
    const uint64_t t1 = _ZN2nn2os13GetSystemTickEv();
    const uint64_t t2 = _ZN2nn2os13GetSystemTickEv();
    (void)engine_svc_002addd4(0x11u, 0x22u, 0x33u, 0x44u);
    std::printf("SystemTick: t1=%llu t2=%llu (delta=%llu), svc_calls=%u\n",
                static_cast<unsigned long long>(t1),
                static_cast<unsigned long long>(t2),
                static_cast<unsigned long long>(t2 - t1),
                g_svc_calls);

    const bool ok = (s1 && std::strcmp(s1, "addon/aoc_scr.bf") == 0) &&
                    (s2 && std::strcmp(s2, "event/quest/QuestSys.mbm") == 0) &&
                    (s3 && std::strcmp(s3, "btlMain.cpp") == 0) &&
                    (ret == dst16 && dst16[0] == 'S' && dst16[3] == '4' && dst16[7] == 0) &&
                    (t2 > t1 && g_svc_calls == 1);
    if (!ok) {
        std::free(arena);
        std::fprintf(stderr, "ERROR: smoke check failed!\n");
        return 5;
    }

    int rc = 0;
#if defined(_WIN32)
    if (open_window && !self_test) {
        std::fflush(stdout);
        rc = run_win32_window();
    }
#else
    (void)open_window;
    (void)self_test;
#endif

    std::free(arena);
    std::printf("=== SMT4 Native PC Host Boot OK ===\n");
    std::fflush(stdout);
    return rc;
}
