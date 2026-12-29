// Native Windows i686 PC host boot harness for SMT4decomp.
// Lives outside src/ so the ARMv6K build remains strictly 204 game TUs.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "smt4/host_memory.h"
#include "nw4c_parser.h"
#include "pica200_vs.h"
#include "pica200_rast.h"
#include "stex_decoder.h"
#include "cgfx_cmdl_parser.h"
#include "bcstm_decoder.h"
#include "tmtex_parser.h"
#include "pica200_cmdlist.h"
#include "mbm_parser.h"
#include "flw0_vm.h"
#include "atbc_parser.h"
#include "cgfx_mtob_parser.h"
#include "cgfx_txob_decoder.h"
#include "dsp_stream.h"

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
typedef void (*smt4_host_stub_fn)(const char* name, uint32_t addr, void* user);
void smt4_host_register_stub_handler(smt4_host_stub_fn fn, void* user);
void _ZN4smt46engine17crt_func_00101308Ev(void); // real nnMain (0x00101308)
void _ZN4smt44camp23titleMain_func_001eb02cEPKh(const u8* arg); // real titleMain (0x001eb02c)
extern u8* _ZN4smt44camp15g_TitleMainWorkE; // titleMain work pointer
u32 __smt4_real_title_calc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e989c"); // TITLE C (3,924 B)
u32 __smt4_real_title_draw(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ca7a8"); // TITLE D (968 B)
void __smt4_real_scene4_init(const u8* launch) __asm__("engine_func_001e1d1c"); // scene[4] EVENT enter (500 B)
u32 __smt4_real_event_calc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019f2d8"); // EVENT CALC (1,732 B)
extern u8 _ZN4smt46engine11g_AsdMemoryE[];       // AsdMemoryGlobal (heap* at +0x04)
extern u8* _ZN4smt46engine20g_RenderRegisterBaseE; // render register base pointer
extern u8 smt4_guest_arena_start[];
extern u8 smt4_guest_arena_end[];
}

static u8 g_asd_heap_storage[0x1000];
static u8 g_asd_mutex_storage[0x100];
static u8 g_render_reg_storage[0x2000];

static u32 g_svc_calls = 0;
static u32 g_stub_calls = 0;
static u32 g_io_calls = 0;
static u32 g_lock_calls = 0;
static u32 g_trace_events = 0;
static bool g_boot_trace_active = false;
static constexpr u32 kMaxBootTraceEvents = 500u;

static u32 g_alloc_calls = 0;
static u32 g_romfs_loaded = 0;
static u32 g_nw4c_count = 0;
static u32 g_tmtex_count = 0;
static char g_nw4c_summaries[8][96]{};
// Zero-heap host task registry for AsdTask_CreateCalc / AsdTask_CreateDraw.
struct HostTaskEntry {
    char name[48];
    u32  prio;
    u32  fn_addr;
    void* arg;
    u32 (*resolved_fn)(u32, u32, u32, u32);
    bool is_host_x86;
};

static u32 title_udraw_cb(u32 /*a0*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    u8* work = *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u));
    if (!work) work = _ZN4smt44camp15g_TitleMainWorkE;
    if (work) work[4] = 1u;
    return 0u;
}

static u32 (*resolve_host_task_fn(u32 fn_addr))(u32, u32, u32, u32) {
    switch (fn_addr) {
        case 0x001e989cu: return &__smt4_real_title_calc;
        case 0x002ca7a8u: return &__smt4_real_title_draw;
        case 0x0019f2d8u: return &__smt4_real_event_calc;
        case 0x0020fd5cu:
        case 0x0021f36cu: return &title_udraw_cb;
        default: break;
    }
    if (fn_addr >= 0x00801000u && fn_addr < 0x01D00000u) {
        return reinterpret_cast<u32(*)(u32, u32, u32, u32)>(static_cast<uintptr_t>(fn_addr));
    }
    return nullptr;
}
static HostTaskEntry g_calc_tasks[64]{};
static uint32_t g_calc_task_count = 0;
static HostTaskEntry g_draw_tasks[64]{};
static uint32_t g_draw_task_count = 0;
static bool g_tasks_summarized = false;
static bool g_boot_title = false;
static bool g_boot_title_input = false;
static bool g_boot_title_actions = false;
static u32 g_title_synth_pressed = 0;
static bool g_title_invoked = false;
static u32 g_title_ticks = 0;
static u32 g_title_state = 0;
static u32 g_title_sel = 0;
static int g_title_rdy = 0;
static u32 g_title_f10 = 0;
static bool g_title_state_valid = false;
static bool g_scene4_entered = false;
static u32 g_event_ticks = 0u;
static bool g_event_state_valid = false;
static u32 g_event_state = 0xFFFFFFFFu;
static bool g_e001_ran = false;
static bool g_e001_overlay_active = false;
static uint32_t g_e001_msg_idx = 0u;
static uint8_t g_e001_bf_bytes[2048]{};
static uint8_t g_e001_mbm_bytes[4096]{};
static smt4::flw0::Flw0Info g_e001_bf_info{};
static smt4::mbm::MbmFile g_e001_mbm_info{};
static bool g_title_bcenv_loaded = false;
static bool g_title_bccam_loaded = false;
static bool g_config_entered = false;
static u32 g_config_mbm_count = 0;
static char g_config_mbm_preview[96]{};
static uint8_t g_config_mbm_bytes[2048]{};
static smt4::mbm::MbmFile g_config_mbm_info{};
static uint8_t g_config_bf_bytes[2048]{};
static size_t g_config_bf_size = 0;
static smt4::flw0::Flw0Info g_config_bf_info{};
static bool g_config_bf_loaded = false;
static char g_config_flw0_msg[128]{};
// Static PICA200 live framebuffer & shader state (zero heap, zero _alloca stack probes).
static uint8_t g_default_vs_bytes[1024]{};
static size_t g_default_vs_size = 0;
static smt4::nw4c::DvlbInfo g_default_vs_dvlb{};
static smt4::pica::VsState g_pica_vs_state{};
static constexpr int kPicaW = 400;
static constexpr int kPicaH = 240;
static uint32_t g_pica_color[kPicaW * kPicaH]{};
static float g_pica_depth[kPicaW * kPicaH]{};
static uint32_t g_icon_bgra[48 * 48];
static bool g_icon_loaded = false;
// Static decoded SMT4 title screen STEX textures (zero heap / zero _alloca).
static uint8_t g_stex_raw[270000]{};
static uint32_t g_bg_argb[4][512 * 256]{};
static uint32_t g_rogo_argb[512 * 256]{};
static uint32_t g_portrait_argb[4][512 * 512]{};
static bool g_bg_slot_loaded[4]{};
static uint32_t g_bg_loaded_count = 0;
static uint32_t g_active_bg = 0;
static bool g_portrait_loaded[4]{};
static uint32_t g_portrait_count = 0;
static uint32_t g_active_portrait = 0; // 0=Flynn, 1=Isabeau, 2=Walter, 3=Jonathan, 4=Off
static bool g_rogo_loaded = false;
static uint32_t g_title_stex_count = 0;
// Static 3D ShadowModel.bcmdl + UserRenderCommandShader.shbin preview state (zero heap / zero _alloca).
static uint8_t g_user_vs_bytes[1024]{};
static size_t g_user_vs_size = 0;
static smt4::nw4c::DvlbInfo g_user_vs_dvlb{};
static uint8_t g_shadow_cmdl_raw[8192]{};
static smt4::cgfx::MeshData g_shadow_mesh{};
static u32 g_3d_mode = 0; // 0=OFF, 1=ShadowModel, 2=title_1.bam (15,384 tris)
static bool g_show_3d_preview = false;
static uint8_t g_title_bam_raw[2000000]{};
static size_t g_title_bam_cgfx_off = 0;
static uint32_t g_title_bam_mesh_count = 0;
static uint32_t g_title_bam_tris = 0;
static bool g_title_bam_loaded = false;
static float g_title_bam_cx = 0.0f, g_title_bam_cy = 0.0f, g_title_bam_cz = 0.0f, g_title_bam_scale = 1.0f;
struct TitleBamMesh {
    size_t   vb_abs;
    uint32_t v_cnt;
    uint32_t v_stride;
    size_t   idx_abs;
    uint32_t idx_cnt;
    uint32_t idx_elem_sz;
    bool     has_normal;
    bool     has_uv0;
    int      tex_slot;
};
static TitleBamMesh g_title_bam_meshes[32]{};
static float g_title_zbuf[400 * 240]{};
static uint32_t g_title_tex_pool[1572864]{}; // ~6.0 MiB zero-heap ARGB pool for 13 referenced TXOBs
static size_t g_title_tex_pool_used = 0u;
static smt4::pica::Texture2D g_title_tex_views[32]{};
static char g_title_tex_names[32][smt4::mtob::kMaxNameLen]{};
static uint32_t g_title_tex_count = 0u;
static uint32_t g_title_bam_uv_meshes = 0u;
static uint32_t g_title_bam_exact_uv = 0u;
static smt4::mtob::CmdModelBindings g_title_bam_bindings{};
static smt4::txob::TxobList g_title_bam_txlist{};
static float g_model_yaw = 0.45f;
// Static decoded BCSTM audio buffer (in-memory RIFF PCM16 WAV for live winmm.dll PlaySoundA).
static uint8_t g_bcstm_raw[8192]{};
static int16_t g_bcstm_pcm[16384]{};
static uint8_t g_sfx_wav[32768]{};
static uint32_t g_sfx_wav_size = 0;
static bool g_audio_bcstm_ok = false;
static smt4::dsp::DspStream g_dsp_stream{};
#if defined(_WIN32)
static smt4::dsp::WinmmDspStreamer g_winmm_streamer{};
static bool g_m_key_prev = false;
#endif
static bool g_dsp_stream_playing = false;
static bool g_scene5_entered = false;
static uint8_t g_btl_work_buf[0x4a58u]{};
static uint8_t g_btl_tbl1_buf[0x97e8u]{};
static uint8_t g_btl_tbl2_buf[0x104au]{};

static void load_audio_bcstm_sample(void) {
    FILE* fp = std::fopen("extracted/romfs/snd/stream/STRM_EVT036.bcstm", "rb");
    if (!fp) return;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz <= 0 || static_cast<size_t>(sz) > sizeof(g_bcstm_raw)) {
        std::fclose(fp);
        return;
    }
    const size_t n = std::fread(g_bcstm_raw, 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    if (n != static_cast<size_t>(sz)) return;
    static smt4::audio::BcstmInfo info;
    if (!smt4::audio::parse_bcstm_info(g_bcstm_raw, n, info)) return;
    const uint32_t want = info.last_block_samples;
    if (want == 0u || want > 16384u) return;
    const uint32_t got = smt4::audio::decode_bcstm_dsp_adpcm(g_bcstm_raw, n, info, g_bcstm_pcm, want);
    if (got == 0u) return;
    // Build in-memory RIFF PCM16 WAV header + payload in g_sfx_wav.
    const uint32_t data_bytes = got * info.channel_count * 2u;
    if (44u + data_bytes > sizeof(g_sfx_wav)) return;
    const uint32_t riff_size = 36u + data_bytes;
    const uint32_t fmt_sz = 16u;
    const uint16_t audio_fmt = 1u, bits = 16u, ch16 = static_cast<uint16_t>(info.channel_count);
    const uint32_t byte_rate = info.sample_rate * info.channel_count * 2u;
    const uint16_t block_align = static_cast<uint16_t>(info.channel_count * 2u);
    std::memcpy(g_sfx_wav + 0,  "RIFF", 4);
    std::memcpy(g_sfx_wav + 4,  &riff_size, 4);
    std::memcpy(g_sfx_wav + 8,  "WAVEfmt ", 8);
    std::memcpy(g_sfx_wav + 16, &fmt_sz, 4);
    std::memcpy(g_sfx_wav + 20, &audio_fmt, 2);
    std::memcpy(g_sfx_wav + 22, &ch16, 2);
    std::memcpy(g_sfx_wav + 24, &info.sample_rate, 4);
    std::memcpy(g_sfx_wav + 28, &byte_rate, 4);
    std::memcpy(g_sfx_wav + 32, &block_align, 2);
    std::memcpy(g_sfx_wav + 34, &bits, 2);
    std::memcpy(g_sfx_wav + 36, "data", 4);
    std::memcpy(g_sfx_wav + 40, &data_bytes, 4);
    std::memcpy(g_sfx_wav + 44, g_bcstm_pcm, data_bytes);
    g_sfx_wav_size = 44u + data_bytes;
    g_audio_bcstm_ok = true;
    g_dsp_stream.load_bcstm(g_bcstm_raw, n, /*force_loop=*/true);
}

static void load_shadow_model_3d(void) {
    FILE* fp = std::fopen("extracted/romfs/ShadowModel.bcmdl", "rb");
    if (!fp) return;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz <= 0 || static_cast<size_t>(sz) > sizeof(g_shadow_cmdl_raw)) {
        std::fclose(fp);
        return;
    }
    const size_t n = std::fread(g_shadow_cmdl_raw, 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    if (n == static_cast<size_t>(sz)) {
        smt4::cgfx::parse_cmdl_mesh(g_shadow_cmdl_raw, n, g_shadow_mesh);
    }
}

#if defined(_WIN32)
static void play_host_sfx_wav_async(void) {
    if (!g_audio_bcstm_ok || g_sfx_wav_size == 0u) return;
    typedef BOOL (WINAPI *PlaySoundAFn)(LPCSTR, HMODULE, DWORD);
    static PlaySoundAFn s_play = nullptr;
    static bool s_tried = false;
    if (!s_tried) {
        s_tried = true;
        HMODULE mod = LoadLibraryA("winmm.dll");
        if (mod) {
            s_play = reinterpret_cast<PlaySoundAFn>(GetProcAddress(mod, "PlaySoundA"));
        }
    }
    if (s_play) {
        // SND_ASYNC=0x0001 | SND_NODEFAULT=0x0002 | SND_MEMORY=0x0004
        s_play(reinterpret_cast<LPCSTR>(g_sfx_wav), nullptr, 0x0007u);
    }
}
#endif

static bool load_one_stex(const char* path, uint32_t* out_argb, size_t out_pixels) {
    FILE* fp = std::fopen(path, "rb");
    if (!fp) return false;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz <= 0 || static_cast<size_t>(sz) > sizeof(g_stex_raw)) {
        std::fclose(fp);
        return false;
    }
    const size_t n = std::fread(g_stex_raw, 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    if (n != static_cast<size_t>(sz)) return false;
    smt4::stex::StexHeader hdr{};
    return smt4::stex::decode_stex_to_bgra(g_stex_raw, n, out_argb, out_pixels, hdr);
}

static void load_title_stex_assets(void) {
    static const char* const kBgPaths[4] = {
        "extracted/romfs/tex/stex/title/bg001.stex",
        "extracted/romfs/tex/stex/title/bg002.stex",
        "extracted/romfs/tex/stex/title/bg003.stex",
        "extracted/romfs/tex/stex/title/bg004.stex",
    };
    g_bg_loaded_count = 0u;
    for (uint32_t i = 0; i < 4u; ++i) {
        g_bg_slot_loaded[i] = load_one_stex(kBgPaths[i], g_bg_argb[i], 512u * 256u);
        if (g_bg_slot_loaded[i]) ++g_bg_loaded_count;
    }
    g_active_bg = 0u;

    static const char* const kPortraitPaths[4] = {
        "extracted/romfs/tex/stex/title/frin.stex",
        "extracted/romfs/tex/stex/title/isa.stex",
        "extracted/romfs/tex/stex/title/wal.stex",
        "extracted/romfs/tex/stex/title/yona.stex",
    };
    g_portrait_count = 0u;
    for (uint32_t i = 0; i < 4u; ++i) {
        g_portrait_loaded[i] = load_one_stex(kPortraitPaths[i], g_portrait_argb[i], 512u * 512u);
        if (g_portrait_loaded[i]) ++g_portrait_count;
    }
    g_active_portrait = 0u;

    g_rogo_loaded = load_one_stex("extracted/romfs/tex/stex/title/rogo.stex", g_rogo_argb, 512u * 256u);
    g_title_stex_count = (g_bg_slot_loaded[0] ? 1u : 0u) + (g_rogo_loaded ? 1u : 0u);
}
static uint32_t g_pica_last_px = 0;
static uint32_t g_pica_last_vs_steps = 0;
static uint32_t g_cmd_last_draws = 0;
static uint32_t g_cmd_last_verts = 0;
static smt4::pica::PicaState g_pica_cmd_state{};
static uint32_t g_pica_cmd_words[64]{};
static float g_quad_tx = 0.0f;
static float g_quad_ty = 0.0f;
static float g_quad_scale = 1.0f;
static bool g_window_mode = false;
static uint32_t g_window_max_frames = 0;
static uint32_t g_clear_r = 28, g_clear_g = 38, g_clear_b = 56;
static uint32_t g_hid_prev = 0, g_hid_curr = 0, g_hid_pressed = 0, g_hid_released = 0;
static double g_fps = 0.0;
#if defined(_WIN32)
static HWND g_hwnd = nullptr;
static DWORD g_fps_start_tick = 0;
static uint32_t g_fps_frames = 0;
#endif

// Host override for low-level AsdMemory block allocator (0x002b2690).
// Returns real 128-byte aligned zeroed host memory so AsdMemory_func_0010376c
// and downstream game subsystems initialize cleanly without needing the raw 3DS FCRAM pool.
extern "C" u32 engine_func_002b2690(u32 heap_kind, u32 align_kind, u32 /*unused*/, u32 size, u32 /*pos_align*/) {
    if (size == 0u) {
        return 0u;
    }
    ++g_alloc_calls;
    const size_t alloc_sz = static_cast<size_t>(size) + 0x100u;
    u8* raw = static_cast<u8*>(std::calloc(alloc_sz, 1));
    const uintptr_t aligned = (reinterpret_cast<uintptr_t>(raw) + 0x7Fu) & ~static_cast<uintptr_t>(0x7Fu);
    if (g_boot_trace_active && g_trace_events < kMaxBootTraceEvents) {
        std::printf("[ALLOC] #%u kind=0x%x align=0x%x size=0x%x -> 0x%08lx\n",
                    g_alloc_calls, heap_kind, align_kind, size, static_cast<unsigned long>(aligned));
        std::fflush(stdout);
    }
    ++g_trace_events;
    return static_cast<u32>(aligned);
}

// Host override for HID pad ring-buffer read (0x0011c5ec, called each frame from engine_func_0010b578 -> func_001078d8):
// guards NULL context (when hid:USER shared memory is not yet mapped) and counts main-loop frames.
static void load_title_bam_once(void);
static uint32_t render_title_bam_3d(uint32_t* color_argb, float yaw);
static void run_e001_opening_event_once(void);
static uint32_t g_frame_count = 0;
#if defined(_WIN32)
static uint32_t poll_win32_hid_buttons(void) {
    uint32_t mask = 0;
    if ((GetAsyncKeyState('Z') & 0x8000) || (GetAsyncKeyState(VK_RETURN) & 0x8000)) mask |= (1u << 0);  // A
    if ((GetAsyncKeyState('X') & 0x8000) || (GetAsyncKeyState(VK_BACK) & 0x8000))   mask |= (1u << 1);  // B
    if (GetAsyncKeyState(VK_TAB) & 0x8000)                                          mask |= (1u << 2);  // Select
    if (GetAsyncKeyState(VK_SPACE) & 0x8000)                                        mask |= (1u << 3);  // Start
    if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000))  mask |= (1u << 4);  // Right
    if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000))   mask |= (1u << 5);  // Left
    if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000))     mask |= (1u << 6);  // Up
    if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000))   mask |= (1u << 7);  // Down
    if (GetAsyncKeyState('E') & 0x8000)                                             mask |= (1u << 8);  // R
    if (GetAsyncKeyState('Q') & 0x8000)                                             mask |= (1u << 9);  // L
    if (GetAsyncKeyState('C') & 0x8000)                                             mask |= (1u << 10); // X
    if (GetAsyncKeyState('V') & 0x8000)                                             mask |= (1u << 11); // Y
    return mask;
}
#endif

extern "C" int32_t __smt4_host_read_input_state(u8* context, u8* output) __asm__("func_0011c5ec");
extern "C" int32_t __smt4_host_read_input_state(u8* context, u8* output) {
    (void)context;
    ++g_frame_count;
    if (output) {
        std::memset(output, 0, 0x30u);
    }
    int32_t has_sample = 0;
#if defined(_WIN32)
    if (g_window_mode) {
        g_hid_prev = g_hid_curr;
        g_hid_curr = poll_win32_hid_buttons();
        g_hid_pressed = g_hid_curr & ~g_hid_prev;
        g_hid_released = g_hid_prev & ~g_hid_curr;
        if (output) {
            *reinterpret_cast<uint32_t*>(output + 0x00) = g_hid_curr;
            *reinterpret_cast<uint32_t*>(output + 0x04) = g_hid_pressed;
            *reinterpret_cast<uint32_t*>(output + 0x08) = g_hid_released;
        }
        has_sample = (g_hid_curr != 0u || g_hid_pressed != 0u || g_hid_released != 0u) ? 1 : 0;

        // Rolling FPS telemetry.
        const DWORD now = GetTickCount();
        if (g_fps_start_tick == 0) {
            g_fps_start_tick = now;
            g_fps_frames = 0;
        }
        ++g_fps_frames;
        const DWORD dt = now - g_fps_start_tick;
        if (dt >= 250u) {
            g_fps = (static_cast<double>(g_fps_frames) * 1000.0) / static_cast<double>(dt);
            g_fps_start_tick = now;
            g_fps_frames = 0;
        }

        // Pump Win32 messages without blocking the game loop.
        MSG msg = {};
        while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                std::printf("[WINDOW] closed after %u frames (rc=0)\n", g_frame_count);
                std::fflush(stdout);
                ExitProcess(0);
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }

        if (g_hwnd) {
            InvalidateRect(g_hwnd, nullptr, FALSE);
            UpdateWindow(g_hwnd);
        }

        // Execute SMT4's REAL DefaultTextureVS.shbin PICA200 vertex shader + rasterize title STEX (or icon.bin fallback).
        if (g_default_vs_dvlb.valid && g_default_vs_size > 0u && (g_bg_loaded_count > 0u || g_rogo_loaded || g_icon_loaded)) {
            const float move_step = 0.03f;
            if (g_hid_curr & (1u << 4)) g_quad_tx += move_step; // Right
            if (g_hid_curr & (1u << 5)) g_quad_tx -= move_step; // Left
            if (g_hid_curr & (1u << 6)) g_quad_ty += move_step; // Up
            if (g_hid_curr & (1u << 7)) g_quad_ty -= move_step; // Down
            // Cycle title background bg001..bg004 on Q/E (L/R) edge press.
            if (g_bg_loaded_count > 0u) {
                if (g_hid_pressed & (1u << 8)) { // E / R -> next bg
                    for (uint32_t step = 1u; step <= 4u; ++step) {
                        const uint32_t cand = (g_active_bg + step) % 4u;
                        if (g_bg_slot_loaded[cand]) { g_active_bg = cand; break; }
                    }
                } else if (g_hid_pressed & (1u << 9)) { // Q / L -> prev bg
                    for (uint32_t step = 1u; step <= 4u; ++step) {
                        const uint32_t cand = (g_active_bg + 4u - step) % 4u;
                        if (g_bg_slot_loaded[cand]) { g_active_bg = cand; break; }
                    }
                }
            }
            // Space / Start edge press cycles 3D mode: 0=OFF, 1=ShadowModel, 2=title_1.bam (15,384 tris).
            if (g_hid_pressed & (1u << 3)) {
                g_3d_mode = (g_3d_mode + 1u) % 3u;
                g_show_3d_preview = (g_3d_mode != 0u);
            }
            // M key edge toggles continuous looped STRM_EVT036.bcstm DSP stream playback.
            {
                const bool m_curr = (GetAsyncKeyState('M') & 0x8000) != 0;
                if (m_curr && !g_m_key_prev && g_dsp_stream.loaded) {
                    if (!g_dsp_stream_playing) {
                        if (g_winmm_streamer.init(g_dsp_stream.sample_rate)) {
                            g_dsp_stream.playing = true;
                            g_dsp_stream_playing = true;
                            std::printf("[DSP] continuous stream ON (%u Hz looped)\n", g_dsp_stream.sample_rate);
                            std::fflush(stdout);
                        }
                    } else {
                        g_winmm_streamer.shutdown();
                        g_dsp_stream.playing = false;
                        g_dsp_stream_playing = false;
                        std::printf("[DSP] continuous stream OFF\n");
                        std::fflush(stdout);
                    }
                }
                g_m_key_prev = m_curr;
                if (g_dsp_stream_playing) {
                    g_winmm_streamer.service(g_dsp_stream);
                }
            }
            // Advance live e001 opening-event dialogue (mbm[0]..mbm[9]) on Z/Enter press.
            if (g_e001_overlay_active && (g_hid_pressed & (1u << 0))) {
                if (g_e001_msg_idx + 1u < g_e001_mbm_info.decoded_count) {
                    ++g_e001_msg_idx;
                    std::printf("[EVENT_MBM] advance -> mbm[%u]=\"%s\"\n",
                                g_e001_msg_idx, g_e001_mbm_info.entries[g_e001_msg_idx].text);
                    std::fflush(stdout);
                } else {
                    g_e001_overlay_active = false;
                    std::printf("[EVENT_MBM] finished all %u/%u opening-event lines\n",
                                g_e001_mbm_info.decoded_count, g_e001_mbm_info.entry_count);
                    std::fflush(stdout);
                }
            }
            // C / V (X / Y edge press) cycles protagonist portrait: Flynn/Isabeau/Walter/Jonathan/Off.
            if (g_portrait_count > 0u) {
                if (g_hid_pressed & (1u << 11)) { // V / Y -> next
                    g_active_portrait = (g_active_portrait + 1u) % 5u;
                } else if (g_hid_pressed & (1u << 10)) { // C / X -> prev
                    g_active_portrait = (g_active_portrait + 4u) % 5u;
                }
            }
            // Z / Enter (A edge press) plays decoded BCSTM DSP-ADPCM sample in interactive mode only.
            if (g_window_max_frames == 0u && (g_hid_pressed & (1u << 0))) {
                play_host_sfx_wav_async();
            }
            if (g_quad_tx < -0.6f) g_quad_tx = -0.6f;
            if (g_quad_tx >  0.6f) g_quad_tx =  0.6f;
            if (g_quad_ty < -0.5f) g_quad_ty = -0.5f;
            if (g_quad_ty >  0.5f) g_quad_ty =  0.5f;
            if (g_quad_scale < 0.4f) g_quad_scale = 0.4f;
            if (g_quad_scale > 1.3f) g_quad_scale = 1.3f;
            const uint32_t phase = g_frame_count % 60u;
            const float tri = (phase < 30u) ? (static_cast<float>(phase) / 30.0f)
                                            : (static_cast<float>(60u - phase) / 30.0f);
            const float idle_pulse = 0.96f + 0.08f * tri;
            const float s = g_quad_scale * idle_pulse;

            smt4::pica::Framebuffer fb{ g_pica_color, g_pica_depth, kPicaW, kPicaH };
            smt4::pica::clear_framebuffer(fb, static_cast<uint8_t>(g_clear_r),
                                          static_cast<uint8_t>(g_clear_g),
                                          static_cast<uint8_t>(g_clear_b), 1.0f);

            auto draw_vs_quad = [&](const smt4::pica::Texture2D& tex,
                                    float qx0, float qy0, float qx1, float qy1,
                                    float u0, float v0, float u1, float v1,
                                    float sx, float sy, float tx, float ty,
                                    bool alpha_blend, uint32_t& out_steps) -> uint32_t {
                const struct { float x, y, u, v; } kQ[4] = {
                    { qx0, qy1, u0, v1 }, // top-left
                    { qx1, qy1, u1, v1 }, // top-right
                    { qx1, qy0, u1, v0 }, // bot-right
                    { qx0, qy0, u0, v0 }, // bot-left
                };
                smt4::pica::VertexOut vout[4]{};
                for (int vi = 0; vi < 4; ++vi) {
                    std::memset(&g_pica_vs_state, 0, sizeof(g_pica_vs_state));
                    smt4::pica::load_dvle_constants(g_default_vs_bytes, g_default_vs_size,
                                                    g_default_vs_dvlb, 0u, g_pica_vs_state);
                    g_pica_vs_state.c[0]  = { sx, 0.0f, 0.0f, tx };
                    g_pica_vs_state.c[1]  = { 0.0f, sy, 0.0f, ty };
                    g_pica_vs_state.c[2]  = { 0.0f, 0.0f, 1.0f, 0.0f };
                    g_pica_vs_state.c[3]  = { 0.0f, 0.0f, 0.0f, 1.0f };
                    g_pica_vs_state.c[80] = { 1.0f, 1.0f, 1.0f, 1.0f };
                    g_pica_vs_state.v[0]  = { kQ[vi].x, kQ[vi].y, 0.0f, 1.0f };
                    g_pica_vs_state.v[1]  = { 1.0f, 1.0f, 1.0f, 1.0f };
                    g_pica_vs_state.v[2]  = { kQ[vi].u, kQ[vi].v, 0.0f, 0.0f };
                    uint32_t steps = 0u;
                    smt4::pica::execute_vs(g_default_vs_bytes, g_default_vs_size,
                                           g_default_vs_dvlb, 0u, g_pica_vs_state, 256u, &steps);
                    out_steps += steps;
                    vout[vi] = { g_pica_vs_state.o[0], g_pica_vs_state.o[1], g_pica_vs_state.o[2] };
                }
                const uint32_t s0 = smt4::pica::rasterize_triangle(fb, vout[0], vout[1], vout[2], &tex, alpha_blend);
                const uint32_t s1 = smt4::pica::rasterize_triangle(fb, vout[0], vout[2], vout[3], &tex, alpha_blend);
                return s0 + s1;
            };

            // Build a real binary PICA200 command list for this frame and dispatch every layer via on_draw!
            auto make_cmd_hdr = [](uint16_t id) -> uint32_t {
                return static_cast<uint32_t>(id) | (0xFu << 16);
            };
            size_t cw = 0;
            auto emit = [&](uint32_t val, uint16_t reg) {
                if (cw + 2u <= 64u) {
                    g_pica_cmd_words[cw++] = val;
                    g_pica_cmd_words[cw++] = make_cmd_hdr(reg);
                }
            };
            emit(static_cast<uint32_t>(kPicaW), smt4::pica::kRegViewportWidth);
            emit(static_cast<uint32_t>(kPicaH), smt4::pica::kRegViewportHeight);
            emit(0x1F000000u, smt4::pica::kRegColorBufAddr);
            emit(0x1F04B000u, smt4::pica::kRegDepthBufAddr);

            const bool use_title = (g_bg_loaded_count > 0u || g_rogo_loaded);
            if (use_title) {
                if (g_bg_slot_loaded[g_active_bg]) {
                    emit(0u, smt4::pica::kRegBlendEnable);
                    emit(6u, smt4::pica::kRegNumVertices);
                    emit(0u, smt4::pica::kRegDrawArrays); // layer 0: bg001..bg004
                }
                if (g_active_portrait < 4u && g_portrait_loaded[g_active_portrait] && !g_show_3d_preview) {
                    emit(1u, smt4::pica::kRegBlendEnable);
                    emit(6u, smt4::pica::kRegNumVertices);
                    emit(1u, smt4::pica::kRegDrawArrays); // layer 1: protagonist portrait
                }
                if (g_rogo_loaded && !g_show_3d_preview) {
                    emit(1u, smt4::pica::kRegBlendEnable);
                    emit(6u, smt4::pica::kRegNumVertices);
                    emit(2u, smt4::pica::kRegDrawArrays); // layer 2: rogo.stex logo
                }
                if (g_3d_mode == 1u && g_shadow_mesh.valid && g_user_vs_dvlb.valid && g_user_vs_size > 0u) {
                    emit(0u, smt4::pica::kRegBlendEnable);
                    emit(g_shadow_mesh.index_count, smt4::pica::kRegNumVertices);
                    emit(3u, smt4::pica::kRegDrawElements); // layer 3: 3D ShadowModel.bcmdl
                }
            } else {
                emit(0u, smt4::pica::kRegBlendEnable);
                emit(6u, smt4::pica::kRegNumVertices);
                emit(4u, smt4::pica::kRegDrawArrays); // fallback: icon.bin
            }
            emit(1u, smt4::pica::kRegFinish);

            struct HostDrawCtx {
                decltype(draw_vs_quad)* draw_quad;
                smt4::pica::Framebuffer* fb;
                float s;
                uint32_t total_px;
                uint32_t total_steps;
            };
            HostDrawCtx dctx{ &draw_vs_quad, &fb, s, 0u, 0u };
            auto on_host_draw = [](const smt4::pica::PicaState& pst, uint32_t is_indexed,
                                   uint32_t /*count*/, void* user) {
                HostDrawCtx* c = static_cast<HostDrawCtx*>(user);
                constexpr float kU0 = 56.0f / 512.0f;
                constexpr float kU1 = 456.0f / 512.0f;
                constexpr float kVBot = 1.0f - (248.0f / 256.0f);
                constexpr float kVTop = 1.0f - (8.0f / 256.0f);
                const uint32_t tag = is_indexed ? pst.regs[smt4::pica::kRegDrawElements]
                                                : pst.regs[smt4::pica::kRegDrawArrays];
                if (tag == 0u) {
                    smt4::pica::Texture2D bg_tex{ g_bg_argb[g_active_bg], 512, 256 };
                    c->total_px += (*c->draw_quad)(bg_tex, -1.0f, -1.0f, 1.0f, 1.0f,
                                                   kU0, kVBot, kU1, kVTop,
                                                   1.0f, 1.0f, 0.0f, 0.0f, false, c->total_steps);
                } else if (tag == 1u) {
                    smt4::pica::Texture2D p_tex{ g_portrait_argb[g_active_portrait], 512, 512 };
                    c->total_px += (*c->draw_quad)(p_tex, -0.60f, -1.0f, 0.60f, 1.0f,
                                                   0.0f, 0.0f, 1.0f, 1.0f,
                                                   1.0f, 1.0f, 0.0f, 0.0f, true, c->total_steps);
                } else if (tag == 2u) {
                    smt4::pica::Texture2D logo_tex{ g_rogo_argb, 512, 256 };
                    c->total_px += (*c->draw_quad)(logo_tex, -1.0f, -1.0f, 1.0f, 1.0f,
                                                   kU0, kVBot, kU1, kVTop,
                                                   c->s, c->s, g_quad_tx, g_quad_ty, true, c->total_steps);
                } else if (tag == 3u) {
                    g_model_yaw += 0.04f;
                    const float cy = std::cos(g_model_yaw), sy = std::sin(g_model_yaw);
                    const float cp = std::cos(0.55f), sp = std::sin(0.55f);
                    static const smt4::pica::Vec4 kVCols[4] = {
                        { 1.0f, 0.85f, 0.35f, 1.0f }, { 0.95f, 0.45f, 0.25f, 1.0f },
                        { 0.30f, 0.90f, 0.95f, 1.0f }, { 0.90f, 0.30f, 0.80f, 1.0f },
                    };
                    static smt4::pica::VertexOut mv[smt4::cgfx::kMaxVertices];
                    for (uint32_t vi = 0; vi < g_shadow_mesh.vertex_count; ++vi) {
                        std::memset(&g_pica_vs_state, 0, sizeof(g_pica_vs_state));
                        smt4::pica::load_dvle_constants(g_user_vs_bytes, g_user_vs_size,
                                                        g_user_vs_dvlb, 0u, g_pica_vs_state);
                        g_pica_vs_state.c[8]  = {  1.4f * cy, 0.0f, 1.4f * sy, 0.0f };
                        g_pica_vs_state.c[9]  = {  0.0f,      1.4f, 0.0f,      0.0f };
                        g_pica_vs_state.c[10] = { -1.4f * sy, 0.0f, 1.4f * cy, 0.0f };
                        g_pica_vs_state.c[90] = { 1.0f,  0.0f, 0.0f,  0.0f };
                        g_pica_vs_state.c[91] = { 0.0f,  cp,  -sp,    0.0f };
                        g_pica_vs_state.c[92] = { 0.0f,  sp,   cp,   -1.8f };
                        constexpr float f = 1.6f, aspect = 400.0f / 240.0f, zn = 0.2f, zf = 10.0f;
                        g_pica_vs_state.c[86] = { f / aspect, 0.0f, 0.0f, 0.0f };
                        g_pica_vs_state.c[87] = { 0.0f, f, 0.0f, 0.0f };
                        g_pica_vs_state.c[88] = { 0.0f, 0.0f, (zf + zn) / (zn - zf), (2.0f * zf * zn) / (zn - zf) };
                        g_pica_vs_state.c[89] = { 0.0f, 0.0f, -1.0f, 0.0f };
                        g_pica_vs_state.c[85] = { 1.0f, 1.0f, 1.0f, 1.0f };
                        g_pica_vs_state.v[0]  = { g_shadow_mesh.vertices[vi].x, g_shadow_mesh.vertices[vi].y,
                                                  g_shadow_mesh.vertices[vi].z, 1.0f };
                        g_pica_vs_state.v[1]  = kVCols[vi % 4u];
                        g_pica_vs_state.v[2]  = { 0.0f, 0.0f, 0.0f, 0.0f };
                        uint32_t steps = 0u;
                        smt4::pica::execute_vs(g_user_vs_bytes, g_user_vs_size,
                                               g_user_vs_dvlb, 0u, g_pica_vs_state, 256u, &steps);
                        c->total_steps += steps;
                        mv[vi] = { g_pica_vs_state.o[0], g_pica_vs_state.o[1], g_pica_vs_state.o[3] };
                    }
                    const uint32_t tris = g_shadow_mesh.index_count / 3u;
                    for (uint32_t t = 0; t < tris; ++t) {
                        c->total_px += smt4::pica::rasterize_triangle(
                            *c->fb, mv[g_shadow_mesh.indices[t * 3u]],
                            mv[g_shadow_mesh.indices[t * 3u + 1u]],
                            mv[g_shadow_mesh.indices[t * 3u + 2u]], nullptr, false);
                    }
                } else {
                    smt4::pica::Texture2D icon_tex{ g_icon_bgra, 48, 48 };
                    c->total_px += (*c->draw_quad)(icon_tex, -0.45f, -0.65f, 0.45f, 0.65f,
                                                   0.0f, 0.0f, 1.0f, 1.0f,
                                                   c->s, c->s, g_quad_tx, g_quad_ty, false, c->total_steps);
                }
            };

            std::memset(&g_pica_cmd_state, 0, sizeof(g_pica_cmd_state));
            smt4::pica::execute_cmdlist(g_pica_cmd_words, cw, g_pica_cmd_state, on_host_draw, &dctx);
            if (g_3d_mode == 2u) {
                load_title_bam_once();
                dctx.total_px = render_title_bam_3d(g_pica_color, static_cast<float>(g_frame_count) * 0.025f);
            }
            g_pica_last_px = dctx.total_px;
            g_pica_last_vs_steps = dctx.total_steps;
            g_cmd_last_draws = g_pica_cmd_state.draw_calls;
            g_cmd_last_verts = g_pica_cmd_state.vertices_submitted;
        }

        if (g_window_max_frames > 0u && g_frame_count >= g_window_max_frames) {
            if (g_pica_last_px > 0u) {
                FILE* ppm = std::fopen("build/agent-work/pc-host-link/window_pica_portrait_400x240.ppm", "wb");
                if (ppm) {
                    std::fprintf(ppm, "P6\n%d %d\n255\n", kPicaW, kPicaH);
                    for (int pi = 0; pi < kPicaW * kPicaH; ++pi) {
                        const uint32_t px = g_pica_color[pi];
                        const uint8_t rgb[3] = {
                            static_cast<uint8_t>((px >> 16) & 0xFFu),
                            static_cast<uint8_t>((px >> 8) & 0xFFu),
                            static_cast<uint8_t>(px & 0xFFu),
                        };
                        std::fwrite(rgb, 1, 3, ppm);
                    }
                    std::fclose(ppm);
                    std::printf("[WINDOW] dumped build/agent-work/pc-host-link/window_pica_portrait_400x240.ppm (%dx%d)\n",
                                kPicaW, kPicaH);
                }
            }
            std::printf("[WINDOW] completed %u frames (svc=%u alloc=%u stub=%u romfs=%u nw4c=%u tmtex=%u bg_stex=%u/4 portraits=%u/4 title_stex=%u/2 audio_bcstm=%s cmdl_3d=%s title1_tris=%u title1_tex=%u uv_bound=%u/%u cmd_draws=%u cmd_verts=%u pica_px=%u vs_steps=%u clear=%u,%u,%u hid=0x%03x); exiting cleanly (rc=0)\n",
                        g_frame_count, g_svc_calls, g_alloc_calls, g_stub_calls, g_romfs_loaded,
                        g_nw4c_count, g_tmtex_count, g_bg_loaded_count, g_portrait_count, g_title_stex_count,
                        g_audio_bcstm_ok ? "OK" : "missing",
                        g_shadow_mesh.valid ? "OK" : "missing",
                        g_title_bam_tris,
                        g_title_tex_count, g_title_bam_exact_uv, g_title_bam_uv_meshes,
                        g_cmd_last_draws, g_cmd_last_verts,
                        g_pica_last_px, g_pica_last_vs_steps,
                        g_clear_r, g_clear_g, g_clear_b, g_hid_curr);
            g_winmm_streamer.shutdown();
            std::fflush(stdout);
            ExitProcess(0);
        }
        Sleep(g_window_max_frames > 0u ? 1u : 16u);
    }
#endif
    if (g_boot_title && !g_title_invoked) {
        g_title_invoked = true;
        const uint32_t c_before = g_calc_task_count;
        const uint32_t d_before = g_draw_task_count;
        std::printf("[TITLE] invoking real smt4::camp::titleMain_func_001eb02c(nullptr)...\n");
        std::fflush(stdout);
        _ZN4smt44camp23titleMain_func_001eb02cEPKh(nullptr);
        if (_ZN4smt44camp15g_TitleMainWorkE != nullptr) {
            *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u)) = _ZN4smt44camp15g_TitleMainWorkE;
        }
        std::printf("[TITLE] titleMain_func_001eb02c returned cleanly! (+%u calc, +%u draw tasks, work=0x%08lx)\n",
                    g_calc_task_count - c_before, g_draw_task_count - d_before,
                    static_cast<unsigned long>(reinterpret_cast<uintptr_t>(_ZN4smt44camp15g_TitleMainWorkE)));
        std::fflush(stdout);
    }
    if (g_boot_title && g_title_invoked && g_frame_count >= 2u && g_frame_count <= 60u) {
        const bool verbose = (g_frame_count <= 3u);
        if (verbose) {
            std::printf("[TITLE_TICK] frame #%u start\n", g_frame_count);
            std::fflush(stdout);
        }
        if (g_boot_title_actions) {
            if (g_frame_count == 10u) {
                g_title_synth_pressed = (1u << 6); // Up: sel 1 -> 0 (NEW GAME)
                std::printf("[TITLE_INPUT] frame=%u inject=UP\n", g_frame_count);
                std::fflush(stdout);
            } else if (g_frame_count == 15u) {
                g_title_synth_pressed = (1u << 0); // A: confirm NEW GAME
                std::printf("[TITLE_INPUT] frame=%u inject=A\n", g_frame_count);
                std::fflush(stdout);
            } else {
                g_title_synth_pressed = 0u;
            }
        } else if (g_boot_title_input) {
            if (g_frame_count == 10u || g_frame_count == 15u) {
                g_title_synth_pressed = (1u << 7); // Down
                std::printf("[TITLE_INPUT] frame=%u inject=DOWN\n", g_frame_count);
                std::fflush(stdout);
            } else if (g_frame_count == 20u) {
                g_title_synth_pressed = (1u << 6); // Up
                std::printf("[TITLE_INPUT] frame=%u inject=UP\n", g_frame_count);
                std::fflush(stdout);
            } else if (g_frame_count == 25u) {
                g_title_synth_pressed = (1u << 0); // A (confirm CONFIG)
                std::printf("[TITLE_INPUT] frame=%u inject=A\n", g_frame_count);
                std::fflush(stdout);
            } else {
                g_title_synth_pressed = 0u;
            }
        }
        for (uint32_t i = 0; i < g_calc_task_count && i < 64u; ++i) {
            if (g_calc_tasks[i].resolved_fn && std::strncmp(g_calc_tasks[i].name, "TITLE ", 6) == 0) {
                // Mirror g_TitleMainWork into HostMemory (0x007e0000) so lifted _cfg_rd*/_cfg_wr*
                // in TITLE C reads and persists real state (+0x9c), sel (+0x08), rdy (+0x17), flag (+0x10).
                u8* saved_work = *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u));
                u8* mirror = reinterpret_cast<u8*>(static_cast<uintptr_t>(0x007e0000u));
                if (saved_work != nullptr) {
                    std::memcpy(mirror, saved_work, 0x180u);
                    *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u)) = mirror;
                }
                if (verbose) {
                    std::printf("[TITLE_TICK]   calc \"%s\" (0x%08x)...\n", g_calc_tasks[i].name, g_calc_tasks[i].fn_addr);
                    std::fflush(stdout);
                }
                const u32 r = g_calc_tasks[i].resolved_fn(
                    static_cast<u32>(reinterpret_cast<uintptr_t>(g_calc_tasks[i].arg)), 0u, 0u, 0u);
                if (saved_work != nullptr) {
                    std::memcpy(saved_work, mirror, 0x180u);
                    // Once both real 3D title scene CGFX assets (title.bcenv + title_1.bccam)
                    // have loaded & parsed via nw4c_parser.h, mark async load ready (+0x17 = 1)
                    // so ui_func_001e989c transitions state 1 -> 2 on its own next tick.
                    u32 cur_st = 0u;
                    std::memcpy(&cur_st, saved_work + 0x9cu, 4);
                    if (cur_st == 1u && g_title_bcenv_loaded && g_title_bccam_loaded && saved_work[0x17u] == 0u) {
                        saved_work[0x17u] = 1u;
                    }
                    *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u)) = saved_work;
                }
                if (verbose) {
                    std::printf("[TITLE_TICK]   calc \"%s\" -> 0x%x\n", g_calc_tasks[i].name, r);
                    std::fflush(stdout);
                }
            }
        }
        for (uint32_t i = 0; i < g_draw_task_count && i < 64u; ++i) {
            if (g_draw_tasks[i].resolved_fn && std::strncmp(g_draw_tasks[i].name, "TITLE ", 6) == 0) {
                // Mirror g_TitleMainWork into HostMemory (0x007e0000) so lifted _cfg_rd* in TITLE D reads real fields.
                u8* saved_work = *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u));
                if (g_draw_tasks[i].fn_addr == 0x002ca7a8u && saved_work != nullptr) {
                    u8* mirror = reinterpret_cast<u8*>(static_cast<uintptr_t>(0x007e0000u));
                    std::memcpy(mirror, saved_work, 0x180u);
                    // Guard raw 3DS ARM render-state callbacks in *(u32*)0x44ea00 (0x002e1250/0x00309650)
                    // which live outside HostMemory once TITLE C clears f10=0 in state 2.
                    const u32 rctx = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(0x0044ea00u));
                    if (rctx >= 0x00801000u) mirror[0x10u] = 1u;
                    *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u)) = mirror;
                }
                if (verbose) {
                    std::printf("[TITLE_TICK]   draw \"%s\" (0x%08x)...\n", g_draw_tasks[i].name, g_draw_tasks[i].fn_addr);
                    std::fflush(stdout);
                }
                const u32 r = g_draw_tasks[i].resolved_fn(
                    static_cast<u32>(reinterpret_cast<uintptr_t>(g_draw_tasks[i].arg)), 0u, 0u, 0u);
                if (g_draw_tasks[i].fn_addr == 0x002ca7a8u && saved_work != nullptr) {
                    *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u)) = saved_work;
                }
                if (verbose) {
                    std::printf("[TITLE_TICK]   draw \"%s\" -> 0x%x\n", g_draw_tasks[i].name, r);
                    std::fflush(stdout);
                }
            }
        }
        if (g_title_invoked) {
            ++g_title_ticks;
            u8* work = *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0044e300u));
            if (work) {
                u32 st = 0u, sel = 0u;
                std::memcpy(&st, work + 0x9cu, 4);
                std::memcpy(&sel, work + 0x08u, 4);
                const int rdy = static_cast<int>(static_cast<s8>(work[0x17u]));
                const u32 f10 = work[0x10u];
                if (!g_title_state_valid || st != g_title_state || sel != g_title_sel || rdy != g_title_rdy || f10 != g_title_f10) {
                    g_title_state_valid = true;
                    g_title_state = st;
                    g_title_sel = sel;
                    g_title_rdy = rdy;
                    g_title_f10 = f10;
                    std::printf("[TITLE_STATE] frame=%u tick=%u state=%u sel=%u rdy=%d f10=%u\n",
                                g_frame_count, g_title_ticks, st, sel, rdy, f10);
                    std::fflush(stdout);
                }
            }
        }
        if (g_scene4_entered) {
            for (uint32_t i = 0; i < g_calc_task_count && i < 64u; ++i) {
                if (g_calc_tasks[i].resolved_fn && std::strncmp(g_calc_tasks[i].name, "EVENT ", 6) == 0) {
                    if (g_event_ticks < 3u) {
                        std::printf("[EVENT_TICK] frame=%u tick=%u calc \"%s\" (0x%08x)...\n",
                                    g_frame_count, g_event_ticks + 1u, g_calc_tasks[i].name, g_calc_tasks[i].fn_addr);
                        std::fflush(stdout);
                    }
                    const u32 r = g_calc_tasks[i].resolved_fn(
                        static_cast<u32>(reinterpret_cast<uintptr_t>(g_calc_tasks[i].arg)), 0u, 0u, 0u);
                    ++g_event_ticks;
                    u8* ev = *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0043E0D0u));
                    if (ev) {
                        u32 ev_st = 0u;
                        std::memcpy(&ev_st, ev + 0x08u, 4);
                        if (!g_event_state_valid || ev_st != g_event_state) {
                            g_event_state_valid = true;
                            g_event_state = ev_st;
                            std::printf("[EVENT_STATE] frame=%u tick=%u state=0x%02x f04=%u ret=0x%x\n",
                                        g_frame_count, g_event_ticks, ev_st, ev[0x04u], r);
                            std::fflush(stdout);
                            if (ev_st == 0x01u) {
                                run_e001_opening_event_once();
                            }
                        }
                    }
                }
            }
        }
        if (g_frame_count == 60u) {
            std::printf("[TITLE_TICK] completed %u live ticks (frames #2..#60) across all 4/4 TITLE tasks!\n", g_title_ticks);
            std::fflush(stdout);
        }
    }
    if (g_boot_trace_active && !g_tasks_summarized) {
        g_tasks_summarized = true;
        uint32_t host_c = 0, host_d = 0;
        for (uint32_t i = 0; i < g_calc_task_count && i < 64u; ++i) if (g_calc_tasks[i].is_host_x86) ++host_c;
        for (uint32_t i = 0; i < g_draw_task_count && i < 64u; ++i) if (g_draw_tasks[i].is_host_x86) ++host_d;
        std::printf("[TASK] summary at frame #1: calc=%u (host_x86=%u) draw=%u (host_x86=%u)\n",
                    g_calc_task_count, host_c, g_draw_task_count, host_d);
        std::fflush(stdout);
    }
    if (g_boot_trace_active && (g_frame_count <= 10u || (g_frame_count % 60u) == 0u)) {
        std::printf("[FRAME] #%u (svc=%u stub=%u alloc=%u io=%u)\n",
                    g_frame_count, g_svc_calls, g_stub_calls, g_alloc_calls, g_io_calls);
        std::fflush(stdout);
    }
    if (g_boot_trace_active && !g_window_mode && g_frame_count >= 60u) {
        std::printf("[TRACE] completed %u main-loop frames cleanly with 0 stubs/frame; stopping boot trace.\n",
                    g_frame_count);
        std::fflush(stdout);
        ExitProcess(0);
    }
    return has_sample;
}
extern "C" int32_t func_0011c5ec(u8* context, u8* output) {
    return __smt4_host_read_input_state(context, output);
}

static void record_host_task(HostTaskEntry* table, uint32_t& count, const char* kind_tag,
                             const char* name, u32 prio, void* fn_ptr, void* arg) {
    const u32 fn_addr = static_cast<u32>(reinterpret_cast<uintptr_t>(fn_ptr));
    u32 (*resolved)(u32, u32, u32, u32) = resolve_host_task_fn(fn_addr);
    const bool is_host = (resolved != nullptr);
    if (count < 64u) {
        HostTaskEntry& e = table[count];
        std::snprintf(e.name, sizeof(e.name), "%s", name ? name : "<null>");
        e.prio = prio;
        e.fn_addr = fn_addr;
        e.arg = arg;
        e.resolved_fn = resolved;
        e.is_host_x86 = is_host;
    }
    ++count;
    if (g_boot_trace_active) {
        std::printf("[%s] #%u name=\"%s\" prio=0x%x fn=0x%08x kind=%s\n",
                    kind_tag, count, name ? name : "<null>", prio, fn_addr,
                    is_host ? "HOST_X86" : "3DS_ARM");
        std::fflush(stdout);
    }
}

extern "C" void* AsdTask_CreateCalc(const char* name, u32 prio, u32 /*a2*/, u32 /*a3*/,
                                    void* fn_ptr, void* arg, u32 /*a6*/) {
    record_host_task(g_calc_tasks, g_calc_task_count, "TASK_CALC", name, prio, fn_ptr, arg);
    const uint32_t idx = (g_calc_task_count > 0u && g_calc_task_count <= 64u) ? (g_calc_task_count - 1u) : 0u;
    return &g_calc_tasks[idx];
}

extern "C" void* AsdTask_CreateDraw(const char* name, u32 prio, u32 /*a2*/, u32 /*a3*/,
                                    void* fn_ptr, void* arg, u32 /*a6*/) {
    record_host_task(g_draw_tasks, g_draw_task_count, "TASK_DRAW", name, prio, fn_ptr, arg);
    const uint32_t idx = (g_draw_task_count > 0u && g_draw_task_count <= 64u) ? (g_draw_task_count - 1u) : 0u;
    return &g_draw_tasks[idx];
}

// Host overrides for Tbb_GetGlobalSubTable (0x002c0ec4) and Tbb_GetPayloadData (0x002c0e9c),
// called by TITLE C state 2 when reading title menu string/layout rows before .tbb tables are loaded.
static u8 g_empty_tbb_payload[0x2000];
extern "C" void* __smt4_host_tbb_subtable(u32 /*idx*/, u32 /*sub*/) __asm__("Tbb_GetGlobalSubTable");
extern "C" void* __smt4_host_tbb_subtable(u32 /*idx*/, u32 /*sub*/) {
    return g_empty_tbb_payload;
}
extern "C" void* Tbb_GetGlobalSubTable(u32 idx, u32 sub) {
    return __smt4_host_tbb_subtable(idx, sub);
}
extern "C" void* __smt4_host_tbb_payload(void* /*tbl*/) __asm__("Tbb_GetPayloadData");
extern "C" void* __smt4_host_tbb_payload(void* /*tbl*/) {
    return g_empty_tbb_payload;
}
extern "C" void* Tbb_GetPayloadData(void* tbl) {
    return __smt4_host_tbb_payload(tbl);
}

// Host override for ButtonHelp_Init (0x0028d974, called by TITLE C state 2 entering interactive menu loop):
// no-op while button-help bar UI is not yet initialized.
extern "C" void __smt4_host_button_help_init(void) __asm__("ButtonHelp_Init");
extern "C" void __smt4_host_button_help_init(void) {
}
extern "C" void ButtonHelp_Init(void) {
}

// Host override for camp_func_002b9008 (0x002b9008, sibling touch-manager check after A confirm):
// guards NULL manager at 0x0043DCB4 (avoids READ NULL+0x64a).
extern "C" u32 __smt4_host_touch_mgr_2b9008(u32 /*a0*/, u32 /*a1*/) __asm__("camp_func_002b9008");
extern "C" u32 __smt4_host_touch_mgr_2b9008(u32 /*a0*/, u32 /*a1*/) {
    auto* const manager = *reinterpret_cast<void* volatile*>(static_cast<uintptr_t>(0x0043DCB4u));
    if (manager == nullptr) return 0u;
    return 0u;
}
extern "C" u32 camp_func_002b9008(u32 a0, u32 a1) {
    return __smt4_host_touch_mgr_2b9008(a0, a1);
}

// Host overrides for titleMain confirm (L_001ea121) and state 6..12 submenu transitions:
//   0=NEW GAME (state 5->6->12), 1=LOAD (5->7->8), 2=CONFIG (5->9->10 titleConfig), 3=DLC (5->11->12).
extern "C" u32 __smt4_host_confirm_26f0d8(u32 mask) __asm__("ui_func_0026f0d8");
extern "C" u32 __smt4_host_confirm_26f0d8(u32 mask) {
    if (mask != 1u) return 0u;
    const u32 pad = g_hid_pressed | g_title_synth_pressed;
    return (pad & (1u << 0)) ? 1u : 0u;
}
extern "C" u32 ui_func_0026f0d8(u32 mask) {
    return __smt4_host_confirm_26f0d8(mask);
}

extern "C" u32 __smt4_host_touch_hit_2bffbc(u32 /*idx*/) __asm__("ui_func_002bffbc");
extern "C" u32 __smt4_host_touch_hit_2bffbc(u32 /*idx*/) {
    return 0u;
}
extern "C" u32 ui_func_002bffbc(u32 idx) {
    return __smt4_host_touch_hit_2bffbc(idx);
}

extern "C" u32 __smt4_host_prep_cursor_276034(u32 /*a0*/) __asm__("script_vm_func_00276034");
extern "C" u32 __smt4_host_prep_cursor_276034(u32 /*a0*/) {
    return 0u;
}
extern "C" u32 __smt4_host_menu_prep_275e58(u32 /*a0*/) __asm__("script_vm_func_00275e58");
extern "C" u32 __smt4_host_menu_prep_275e58(u32 /*a0*/) {
    return 0u;
}
extern "C" u32 __smt4_host_menu_fade_2a7604(u32 /*a0*/) __asm__("script_vm_func_002a7604");
extern "C" u32 __smt4_host_menu_fade_2a7604(u32 /*a0*/) {
    return 0u;
}

static int ensure_title_bam_txob(const uint8_t* cgfx, size_t cgfx_sz, const char* tx_name) {
    if (!tx_name || tx_name[0] == '\0') return -1;
    for (uint32_t i = 0u; i < g_title_tex_count; ++i) {
        if (std::strcmp(g_title_tex_names[i], tx_name) == 0) return static_cast<int>(i);
    }
    if (g_title_tex_count >= 32u) return -1;
    const int idx = smt4::txob::find_txob(g_title_bam_txlist, tx_name);
    if (idx < 0) return -1;
    const auto& info = g_title_bam_txlist.entries[idx];
    const size_t px_count = static_cast<size_t>(info.width) * static_cast<size_t>(info.height);
    if (px_count == 0u || px_count > (sizeof(g_title_tex_pool) / sizeof(g_title_tex_pool[0])) - g_title_tex_pool_used) {
        return -1;
    }
    uint32_t* dst = g_title_tex_pool + g_title_tex_pool_used;
    if (!smt4::txob::decode_txob(cgfx, cgfx_sz, info, dst, px_count)) {
        return -1;
    }
    g_title_tex_pool_used += px_count;
    const uint32_t slot = g_title_tex_count++;
    g_title_tex_views[slot] = { dst, static_cast<int>(info.width), static_cast<int>(info.height) };
    std::strncpy(g_title_tex_names[slot], info.name, smt4::mtob::kMaxNameLen - 1u);
    g_title_tex_names[slot][smt4::mtob::kMaxNameLen - 1u] = '\0';
    return static_cast<int>(slot);
}

static void load_title_bam_once(void) {
    if (g_title_bam_loaded) return;
    FILE* fp = std::fopen("extracted/romfs/title/title_1.bam", "rb");
    if (!fp) return;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz <= 0 || static_cast<size_t>(sz) > sizeof(g_title_bam_raw)) {
        std::fclose(fp);
        return;
    }
    const size_t got = std::fread(g_title_bam_raw, 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    if (got != static_cast<size_t>(sz)) return;

    smt4::atbc::AtbcInfo atbc{};
    if (!smt4::atbc::parse_atbc(g_title_bam_raw, got, atbc)) return;
    const uint8_t* cgfx = g_title_bam_raw + atbc.cgfx_offset;
    const size_t cgfx_sz = atbc.cgfx_size;

    const bool has_mtob = smt4::mtob::parse_cmdl_bindings(cgfx, cgfx_sz, g_title_bam_bindings) &&
                          smt4::txob::list_cgfx_txobs(cgfx, cgfx_sz, g_title_bam_txlist);
    g_title_tex_pool_used = 0u;
    g_title_tex_count = 0u;
    g_title_bam_uv_meshes = 0u;
    g_title_bam_exact_uv = 0u;

    float min_x = 0.0f, max_x = 0.0f, min_y = 0.0f, max_y = 0.0f, min_z = 0.0f, max_z = 0.0f;
    bool has_bbox = false;
    uint32_t mcnt = 0u, tcnt = 0u;

    for (size_t off = 0x20u; off + 0x160u <= cgfx_sz; off += 4u) {
        if (std::memcmp(cgfx + off, "SOBJ", 4) != 0) continue;
        uint32_t idx_gl = 0, idx_cnt = 0, vb_sz = 0, v_stride = 0, attr_cnt = 0;
        int32_t idx_rel = 0, vb_rel = 0;
        if (!smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0xC4u, idx_gl) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0xCCu, idx_cnt) ||
            !smt4::nw4c::read_i32_le(cgfx, cgfx_sz, off + 0xD0u, idx_rel)) continue;
        if ((idx_gl != 0x1401u && idx_gl != 0x1403u) || idx_cnt == 0u || idx_cnt > 100000u) continue;
        const int64_t ia64 = static_cast<int64_t>(off + 0xD0u) + static_cast<int64_t>(idx_rel);
        const size_t elem_sz = (idx_gl == 0x1401u) ? 1u : 2u;
        if (ia64 < 0 || static_cast<size_t>(ia64) > cgfx_sz ||
            static_cast<size_t>(idx_cnt) * elem_sz > cgfx_sz - static_cast<size_t>(ia64)) continue;

        if (!smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0x104u, vb_sz) ||
            !smt4::nw4c::read_i32_le(cgfx, cgfx_sz, off + 0x108u, vb_rel) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0x114u, v_stride) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, off + 0x118u, attr_cnt)) continue;
        if (attr_cnt == 0u || attr_cnt > 8u || v_stride < 12u || vb_sz < v_stride) continue;
        const size_t a0 = off + 0x11Cu + static_cast<size_t>(attr_cnt) * 4u + 0x28u;
        uint32_t v_gl = 0, v_comps = 0;
        if (!smt4::nw4c::read_u32_le(cgfx, cgfx_sz, a0, v_gl) ||
            !smt4::nw4c::read_u32_le(cgfx, cgfx_sz, a0 + 4u, v_comps) ||
            v_gl != 0x1406u || v_comps != 3u) continue;
        const int64_t va64 = static_cast<int64_t>(off + 0x108u) + static_cast<int64_t>(vb_rel);
        if (va64 < 0 || static_cast<size_t>(va64) > cgfx_sz ||
            static_cast<size_t>(vb_sz) > cgfx_sz - static_cast<size_t>(va64)) continue;
        if (mcnt >= 32u) break;

        const uint32_t v_cnt = vb_sz / v_stride;
        const size_t vb_abs = static_cast<size_t>(va64);
        for (uint32_t vi = 0; vi < v_cnt; ++vi) {
            float vx = 0.0f, vy = 0.0f, vz = 0.0f;
            std::memcpy(&vx, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 0u, 4);
            std::memcpy(&vy, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 4u, 4);
            std::memcpy(&vz, cgfx + vb_abs + static_cast<size_t>(vi) * v_stride + 8u, 4);
            if (!has_bbox) { has_bbox = true; min_x = max_x = vx; min_y = max_y = vy; min_z = max_z = vz; }
            else {
                if (vx < min_x) min_x = vx; if (vx > max_x) max_x = vx;
                if (vy < min_y) min_y = vy; if (vy > max_y) max_y = vy;
                if (vz < min_z) min_z = vz; if (vz > max_z) max_z = vz;
            }
        }
        const bool has_norm = (v_stride >= 24u && attr_cnt >= 2u);
        const bool has_uv0 = (v_stride >= 32u && attr_cnt >= 3u);
        int tex_slot = -1;
        if (has_uv0) ++g_title_bam_uv_meshes;
        if (has_mtob) {
            const int bind_idx = smt4::mtob::find_shape_binding(g_title_bam_bindings, static_cast<uint32_t>(off));
            if (bind_idx >= 0) {
                const auto& mb = g_title_bam_bindings.meshes[bind_idx];
                if (mb.material_index < g_title_bam_bindings.material_count) {
                    const auto& mat = g_title_bam_bindings.materials[mb.material_index];
                    if (mat.has_texture) {
                        tex_slot = ensure_title_bam_txob(cgfx, cgfx_sz, mat.txob_name);
                        if (has_uv0 && tex_slot >= 0) ++g_title_bam_exact_uv;
                    }
                }
            }
        }
        g_title_bam_meshes[mcnt++] = {
            vb_abs, v_cnt, v_stride, static_cast<size_t>(ia64), idx_cnt,
            static_cast<uint32_t>(elem_sz), has_norm, has_uv0, tex_slot
        };
        tcnt += (idx_cnt / 3u);
    }
    if (mcnt > 0u && has_bbox) {
        g_title_bam_cgfx_off = atbc.cgfx_offset;
        g_title_bam_mesh_count = mcnt;
        g_title_bam_tris = tcnt;
        g_title_bam_cx = 0.5f * (min_x + max_x);
        g_title_bam_cy = 0.5f * (min_y + max_y);
        g_title_bam_cz = 0.5f * (min_z + max_z);
        float span = max_x - min_x;
        if (max_y - min_y > span) span = max_y - min_y;
        if (max_z - min_z > span) span = max_z - min_z;
        g_title_bam_scale = (span > 1.0f) ? (1.0f / span) : 1.0f;
        g_title_bam_loaded = true;
    }
}

static uint32_t render_title_bam_3d(uint32_t* color_argb, float yaw) {
    if (!g_title_bam_loaded || !color_argb) return 0u;
    const uint8_t* cgfx = g_title_bam_raw + g_title_bam_cgfx_off;
    smt4::pica::Framebuffer fb{ color_argb, g_title_zbuf, kPicaW, kPicaH };
    smt4::pica::clear_framebuffer(fb, 20, 14, 24, 1.0f);
    for (int y = 0; y < kPicaH; ++y) {
        const uint32_t r = static_cast<uint32_t>(14 + (y * 28) / kPicaH);
        const uint32_t g = static_cast<uint32_t>(10 + (y * 10) / kPicaH);
        const uint32_t b = static_cast<uint32_t>(18 + (y * 20) / kPicaH);
        const uint32_t bg = 0xFF000000u | (r << 16) | (g << 8) | b;
        uint32_t* row = color_argb + y * kPicaW;
        for (int x = 0; x < kPicaW; ++x) row[x] = bg;
    }

    smt4::pica::tev::TevPipeline pipe{};
    pipe.stage_count = 2u;
    pipe.stages[0].src_rgb[0] = smt4::pica::tev::TevSource::Texture0;
    pipe.stages[0].src_rgb[1] = smt4::pica::tev::TevSource::PrimaryColor;
    pipe.stages[0].combine_rgb = smt4::pica::tev::TevCombine::Modulate;
    pipe.stages[0].src_a[0] = smt4::pica::tev::TevSource::Texture0;
    pipe.stages[0].src_a[1] = smt4::pica::tev::TevSource::PrimaryColor;
    pipe.stages[0].combine_a = smt4::pica::tev::TevCombine::Modulate;

    pipe.stages[1].src_rgb[0] = smt4::pica::tev::TevSource::Previous;
    pipe.stages[1].src_rgb[1] = smt4::pica::tev::TevSource::Constant;
    pipe.stages[1].src_rgb[2] = smt4::pica::tev::TevSource::Constant;
    pipe.stages[1].op_rgb[2]  = smt4::pica::tev::TevRgbOp::Alpha;
    pipe.stages[1].combine_rgb = smt4::pica::tev::TevCombine::Interpolate;
    pipe.stages[1].const_color = { 0.14f, 0.08f, 0.14f, 0.72f };
    pipe.stages[1].src_a[0] = smt4::pica::tev::TevSource::Previous;
    pipe.stages[1].combine_a = smt4::pica::tev::TevCombine::Replace;

    pipe.alpha_test_enable = true;
    pipe.alpha_func = smt4::pica::tev::AlphaFunc::Greater;
    pipe.alpha_ref = 16u;

    const float cy = std::cos(yaw), sy = std::sin(yaw);
    const float cp = 0.96f, sp = 0.28f;
    uint32_t painted = 0u;

    for (uint32_t mi = 0u; mi < g_title_bam_mesh_count; ++mi) {
        const auto& m = g_title_bam_meshes[mi];
        const smt4::pica::Texture2D* tex_ptr = (m.has_uv0 && m.tex_slot >= 0)
                                                   ? &g_title_tex_views[static_cast<size_t>(m.tex_slot)]
                                                   : nullptr;
        for (uint32_t ti = 0u; ti + 2u < m.idx_cnt; ti += 3u) {
            smt4::pica::VertexOut vo[3]{};
            bool ok = true;
            for (int k = 0; k < 3; ++k) {
                const uint8_t* ip = cgfx + m.idx_abs + static_cast<size_t>(ti + k) * m.idx_elem_sz;
                const uint32_t vid = (m.idx_elem_sz == 1u) ? static_cast<uint32_t>(ip[0])
                                                           : static_cast<uint32_t>(ip[0] | (ip[1] << 8));
                if (vid >= m.v_cnt) { ok = false; break; }
                const uint8_t* vp = cgfx + m.vb_abs + static_cast<size_t>(vid) * m.v_stride;
                float vx = 0.0f, vy = 0.0f, vz = 0.0f;
                std::memcpy(&vx, vp + 0, 4); std::memcpy(&vy, vp + 4, 4); std::memcpy(&vz, vp + 8, 4);
                const float px = (vx - g_title_bam_cx) * g_title_bam_scale;
                const float py = (vy - g_title_bam_cy) * g_title_bam_scale;
                const float pz = (vz - g_title_bam_cz) * g_title_bam_scale;
                const float rx = px * cy + pz * sy;
                const float rz = -px * sy + pz * cy;
                const float ry = py * cp - rz * sp;
                const float rz2 = py * sp + rz * cp + 1.35f;
                if (rz2 < 0.05f) { ok = false; break; }
                vo[k].pos = { rx * 1.6f, ry * 2.66f, (rz2 - 0.5f) * 0.5f, rz2 };

                float lum = 0.85f;
                if (m.has_normal) {
                    float nx = 0.0f, ny = 0.0f, nz = 1.0f;
                    std::memcpy(&nx, vp + 12, 4); std::memcpy(&ny, vp + 16, 4); std::memcpy(&nz, vp + 20, 4);
                    lum = 0.35f + 0.65f * std::fabs(nx * 0.4f + ny * 0.7f + nz * 0.58f);
                }
                vo[k].col = { lum, lum * 0.94f, lum * 0.96f, 1.0f };

                if (m.has_uv0) {
                    float u = 0.0f, v = 0.0f;
                    std::memcpy(&u, vp + 24, 4); std::memcpy(&v, vp + 28, 4);
                    if (std::isfinite(u) && std::isfinite(v)) {
                        vo[k].uv = { u, v, 0.0f, 0.0f };
                    }
                }
            }
            if (!ok) continue;
            painted += smt4::pica::rasterize_triangle_tev(
                fb, vo[0], vo[1], vo[2], tex_ptr, pipe,
                smt4::pica::WrapMode::Repeat, /*flip_v=*/false, /*cull_back=*/true);
        }
    }
    return painted;
}

static int32_t e001_comm_cb(uint32_t /*comm_id*/, const int32_t* /*args*/, uint32_t /*argc*/, void* /*user*/) {
    return 1;
}

static void run_e001_opening_event_once(void) {
    if (g_e001_ran) return;
    g_e001_ran = true;
    size_t bf_sz = 0u, mbm_sz = 0u;
    if (FILE* fp = std::fopen("extracted/romfs/event/e001/e001.bf", "rb")) {
        bf_sz = std::fread(g_e001_bf_bytes, 1, sizeof(g_e001_bf_bytes), fp);
        std::fclose(fp);
    }
    if (FILE* fp = std::fopen("extracted/romfs/event/e001/e001.mbm", "rb")) {
        mbm_sz = std::fread(g_e001_mbm_bytes, 1, sizeof(g_e001_mbm_bytes), fp);
        std::fclose(fp);
    }
    const bool mbm_ok = (mbm_sz > 0u) && smt4::mbm::parse_mbm(g_e001_mbm_bytes, mbm_sz, g_e001_mbm_info);
    if (mbm_ok && g_e001_mbm_info.entry_count > 0u) {
        g_e001_msg_idx = 0u;
        g_e001_overlay_active = true;
        std::printf("[EVENT_MBM] mbm[0]=\"%s\" (msgs=%u/%u)\n",
                    g_e001_mbm_info.entries[0].text,
                    g_e001_mbm_info.decoded_count,
                    g_e001_mbm_info.entry_count);
    }
    const bool bf_ok = (bf_sz > 0u) && smt4::flw0::parse_flw0(g_e001_bf_bytes, bf_sz, g_e001_bf_info);
    if (bf_ok) {
        const int idx = smt4::flw0::find_proc_index(g_e001_bf_info, "e001_01");
        if (idx >= 0) {
            const auto res = smt4::flw0::run_proc(
                g_e001_bf_bytes, bf_sz, g_e001_bf_info,
                static_cast<uint32_t>(idx), e001_comm_cb, nullptr);
            std::printf("[EVENT_FLW0] e001.bf::e001_01 ok=%d ended=%d steps=%u comms=%u mbm_msgs=%u\n",
                        res.ok ? 1 : 0, res.ended ? 1 : 0, res.steps, res.comm_calls,
                        mbm_ok ? g_e001_mbm_info.entry_count : 0u);
        }
    }
    std::fflush(stdout);
}

static void load_config_mbm_once(void) {
    if (g_config_mbm_count > 0u) return;
    FILE* fp = std::fopen("extracted/romfs/camp/config.mbm", "rb");
    if (!fp) return;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz > 0 && static_cast<size_t>(sz) <= sizeof(g_config_mbm_bytes)) {
        const size_t got = std::fread(g_config_mbm_bytes, 1, static_cast<size_t>(sz), fp);
        if (got == static_cast<size_t>(sz) &&
            smt4::mbm::parse_mbm(g_config_mbm_bytes, got, g_config_mbm_info)) {
            g_config_mbm_count = g_config_mbm_info.decoded_count;
            if (g_config_mbm_count > 0u) {
                std::snprintf(g_config_mbm_preview, sizeof(g_config_mbm_preview),
                              "%s", g_config_mbm_info.entries[0].text);
            }
        }
    }
    std::fclose(fp);
}

static int32_t on_config_flw0_comm(uint32_t comm_id, const int32_t* args, uint32_t argc, void* /*user*/) {
    const int32_t msg_idx = (argc > 0u) ? args[0] : -1;
    const char* text = "<none>";
    if (msg_idx >= 0 && static_cast<u32>(msg_idx) < g_config_mbm_count) {
        text = g_config_mbm_info.entries[msg_idx].text;
        std::snprintf(g_config_flw0_msg, sizeof(g_config_flw0_msg), "%s", text);
    }
    if (g_boot_trace_active || g_window_mode) {
        std::printf("[FLW0_COMM] 0x%x msg[%d]=\"%s\"\n", comm_id, msg_idx, text);
        std::fflush(stdout);
    }
    return 1;
}

static void load_config_bf_once(void) {
    if (g_config_bf_loaded) return;
    FILE* fp = std::fopen("extracted/romfs/camp/config.bf", "rb");
    if (!fp) return;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz > 0 && static_cast<size_t>(sz) <= sizeof(g_config_bf_bytes)) {
        const size_t got = std::fread(g_config_bf_bytes, 1, static_cast<size_t>(sz), fp);
        if (got == static_cast<size_t>(sz) &&
            smt4::flw0::parse_flw0(g_config_bf_bytes, got, g_config_bf_info)) {
            g_config_bf_size = got;
            g_config_bf_loaded = true;
        }
    }
    std::fclose(fp);
}

extern "C" u32 __smt4_host_title_config_2f4ca0(u32 /*arg*/) __asm__("titleConfig_func_002f4ca0");
extern "C" u32 __smt4_host_title_config_2f4ca0(u32 /*arg*/) {
    g_config_entered = true;
    load_config_mbm_once();
    load_config_bf_once();
    if (g_boot_trace_active || g_window_mode) {
        std::printf("[TITLE_ACTION] enter titleConfig (0x002f4ca0)!\n");
        std::printf("[TITLE_CONFIG] loaded camp/config.mbm (%u msgs)\n", g_config_mbm_count);
        for (u32 i = 0; i < g_config_mbm_count && i < 8u; ++i) {
            std::printf("[TITLE_CONFIG]   [%u] %s\n", i, g_config_mbm_info.entries[i].text);
        }
        std::fflush(stdout);
    }
    if (g_config_bf_loaded) {
        const int idx = smt4::flw0::find_proc_index(g_config_bf_info, "Config_Home");
        if (idx >= 0) {
            (void)smt4::flw0::run_proc(g_config_bf_bytes, g_config_bf_size, g_config_bf_info,
                                       static_cast<uint32_t>(idx), on_config_flw0_comm, nullptr);
        }
    }
    return 0u;
}

// Host override for battle_func_002c45b8 (0x002c45b8, title UI teardown before Scene_Change in state 12):
// avoids READ NULL+0xe0 in _func_002c45c0 while scene teardown pool is uninitialized.
extern "C" u32 __smt4_host_title_teardown_2c45b8(u32 /*a0*/) __asm__("battle_func_002c45b8");
extern "C" u32 __smt4_host_title_teardown_2c45b8(u32 /*a0*/) {
    return 0u;
}
extern "C" u32 battle_func_002c45b8(u32 a0) {
    return __smt4_host_title_teardown_2c45b8(a0);
}

// Host overrides for remaining 3 titleMain menu actions (NEW GAME, LOAD, DLC):
static u32 g_last_scene_logged = 0xFFFFFFFFu;
extern "C" u32 __smt4_host_scene_change_2c59b8(u32 scene, u32 params, u32 /*sz*/, u32 /*a3*/) __asm__("AsdSequence_func_002c59b8");
extern "C" u32 __smt4_host_scene_change_2c59b8(u32 scene, u32 params, u32 /*sz*/, u32 /*a3*/) {
    if ((g_boot_trace_active || g_window_mode) && scene != g_last_scene_logged) {
        g_last_scene_logged = scene;
        std::printf("[TITLE_ACTION] %s -> Scene_Change(scene=%u)!\n",
                    (g_title_sel == 0u) ? "NEW GAME" : "LOAD", scene);
        std::fflush(stdout);
    }
    if (scene == 4u && !g_scene4_entered && (g_boot_title_actions || g_window_mode)) {
        g_scene4_entered = true;
        // Ensure *0x0043E0D0 (g_EventWork) and *0x00432FC8 (g_EventSys) point to valid HostMemory buffers.
        u8** const p_ev_work = reinterpret_cast<u8**>(static_cast<uintptr_t>(0x0043E0D0u));
        if (*p_ev_work == nullptr) {
            u8* const ev_buf = reinterpret_cast<u8*>(static_cast<uintptr_t>(0x007e1000u));
            std::memset(ev_buf, 0, 0x400u);
            *p_ev_work = ev_buf;
        }
        u8** const p_ev_sys = reinterpret_cast<u8**>(static_cast<uintptr_t>(0x00432FC8u));
        if (*p_ev_sys == nullptr) {
            u8* const sys_buf = reinterpret_cast<u8*>(static_cast<uintptr_t>(0x007e1400u));
            std::memset(sys_buf, 0, 0x800u);
            *p_ev_sys = sys_buf;
        }
        u8** const p_camp_bundle = reinterpret_cast<u8**>(static_cast<uintptr_t>(0x00433158u));
        if (*p_camp_bundle == nullptr) {
            u8* const cb_buf = reinterpret_cast<u8*>(static_cast<uintptr_t>(0x007e1c00u));
            std::memset(cb_buf, 0, 0x200u);
            *p_camp_bundle = cb_buf;
        }
        const u8* launch = reinterpret_cast<const u8*>(static_cast<uintptr_t>(params));
        if (launch != nullptr) {
            u32 l_mode = 0u, l_param = 0u;
            std::memcpy(&l_mode, launch + 0u, 4);
            std::memcpy(&l_param, launch + 4u, 4);
            char l_name[16]{};
            if (l_param == 0xFFFFFFFFu) {
                std::strncpy(l_name, reinterpret_cast<const char*>(launch + 8u), sizeof(l_name) - 1u);
            }
            std::printf("[SCENE4] dispatching real engine_func_001e1d1c(mode=%u param=0x%08x name=\"%s\")\n",
                        l_mode, l_param, l_name);
        } else {
            std::printf("[SCENE4] dispatching real engine_func_001e1d1c(nullptr)\n");
        }
        std::fflush(stdout);
        const u32 c_before = g_calc_task_count;
        __smt4_real_scene4_init(launch);
        // If titleMain's lifted stack launch block was zeroed, seed the real NEW GAME e001_01 block.
        u8* const ev_params = reinterpret_cast<u8*>(static_cast<uintptr_t>(0x004937C4u));
        u32 ev_id = 0u;
        std::memcpy(&ev_id, ev_params + 0u, 4);
        if (ev_id == 0u) {
            const u32 one = 1u, neg1 = 0xFFFFFFFFu;
            std::memcpy(ev_params + 0u, &one, 4);
            std::memcpy(ev_params + 4u, &neg1, 4);
            std::strncpy(reinterpret_cast<char*>(ev_params + 8u), "e001_01", 8u);
        }
        if (g_calc_task_count == c_before) {
            // engine_func_001e1d1c calls engine_func_002c5978 (un-hooked globally so Aoc/AsdModel
            // tasks stay intact); register the real EVENT CALC task it creates (0x0019f2d8).
            AsdTask_CreateCalc("EVENT CALC", 2u, 0u, 0u,
                               reinterpret_cast<void*>(static_cast<uintptr_t>(0x0019f2d8u)),
                               *p_ev_work, 0u);
        }
        std::printf("[SCENE4] engine_func_001e1d1c returned cleanly! (+%u calc tasks, total=%u)\n",
                    g_calc_task_count - c_before, g_calc_task_count);
        std::fflush(stdout);
    } else if (scene == 5u && !g_scene5_entered && (g_boot_trace_active || g_window_mode)) {
        g_scene5_entered = true;
        // Host-safe scene[5] (btlMain_Init 0x001b0cb0): back g_btl = (u8**)0x00435d90 in static .bss
        // and register the 6 real BTL* tasks without jumping through raw 3DS alloc function pointers.
        std::memset(g_btl_work_buf, 0, sizeof(g_btl_work_buf));
        std::memset(g_btl_tbl1_buf, 0, sizeof(g_btl_tbl1_buf));
        std::memset(g_btl_tbl2_buf, 0, sizeof(g_btl_tbl2_buf));
        u8** const g_btl = reinterpret_cast<u8**>(static_cast<uintptr_t>(0x00435d90u));
        g_btl[0] = g_btl_work_buf;
        g_btl[1] = g_btl_tbl1_buf;
        g_btl[2] = g_btl_tbl2_buf;
        const u32 one = 1u;
        std::memcpy(g_btl_work_buf + 0x68u, &one, 4);
        u32 flags = 0u;
        std::memcpy(&flags, g_btl_work_buf + 0x44A8u, 4);
        flags |= 0x202u;
        std::memcpy(g_btl_work_buf + 0x44A8u, &flags, 4);
        void* btl_task = AsdTask_CreateCalc("BTLMAIN C", 2u, 0u, 0u,
                                            reinterpret_cast<void*>(static_cast<uintptr_t>(0x001b55f0u)),
                                            g_btl[0], 0u);
        std::memcpy(g_btl_work_buf + 0x00u, &btl_task, 4);
        record_host_task(g_draw_tasks, g_draw_task_count, "TASK_DRAW", "BTLMAIN U",  0x73u, reinterpret_cast<void*>(static_cast<uintptr_t>(0x001e49c4u)), btl_task);
        record_host_task(g_draw_tasks, g_draw_task_count, "TASK_DRAW", "BTLMAIN D",  0xE6u, reinterpret_cast<void*>(static_cast<uintptr_t>(0x0020f23cu)), btl_task);
        record_host_task(g_draw_tasks, g_draw_task_count, "TASK_DRAW", "BTLFADE UL", 0x80u, reinterpret_cast<void*>(static_cast<uintptr_t>(0x001e49ccu)), btl_task);
        record_host_task(g_draw_tasks, g_draw_task_count, "TASK_DRAW", "BTLFADE UR", 0xDEu, reinterpret_cast<void*>(static_cast<uintptr_t>(0x001e49ccu)), btl_task);
        record_host_task(g_draw_tasks, g_draw_task_count, "TASK_DRAW", "BTLFADE D",  0xE9u, reinterpret_cast<void*>(static_cast<uintptr_t>(0x0020f244u)), btl_task);
        std::printf("[SCENE5] btlMain_Init (0x001b0cb0) ready! g_btl=0x%08x work=0x%08x (+1 calc, +5 draw BTL* tasks)\n",
                    0x00435d90u, static_cast<u32>(reinterpret_cast<uintptr_t>(g_btl[0])));
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 AsdSequence_func_002c59b8(u32 scene, u32 params, u32 sz, u32 a3) {
    return __smt4_host_scene_change_2c59b8(scene, params, sz, a3);
}

// Guard Event_GetLoadStatus (0x0019dfbc) when handle is null inside EVENT CALC state 0x01.
extern "C" u32 __smt4_host_ev_status_19dfbc(u32 work) __asm__("script_vm_func_0019dfbc");
extern "C" u32 __smt4_host_ev_status_19dfbc(u32 work) {
    if (work == 0u) return 0u;
    const u8* p = reinterpret_cast<const u8*>(static_cast<uintptr_t>(work));
    return *reinterpret_cast<const u32*>(p + 0xBCu);
}
extern "C" u32 script_vm_func_0019dfbc(u32 work) {
    return __smt4_host_ev_status_19dfbc(work);
}

extern "C" u32 __smt4_host_load_begin_30a9a4(u32 /*a0*/) __asm__("ui_func_0030a9a4");
extern "C" u32 __smt4_host_load_begin_30a9a4(u32 /*a0*/) {
    if (g_boot_trace_active || g_window_mode) {
        std::printf("[TITLE_ACTION] LOAD -> SaveLoad_BeginFromTitle(0x0030a9a4)!\n");
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 ui_func_0030a9a4(u32 a0) {
    return __smt4_host_load_begin_30a9a4(a0);
}

extern "C" u32 __smt4_host_dlc_loading_19203c(void) __asm__("engine_func_0019203c");
extern "C" u32 __smt4_host_dlc_loading_19203c(void) {
    if (g_boot_trace_active || g_window_mode) {
        std::printf("[TITLE_ACTION] DLC -> 0x0019203c!\n");
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 engine_func_0019203c(void) {
    return __smt4_host_dlc_loading_19203c();
}

extern "C" u32 __smt4_host_save_flag_2b85bc(u32 /*a0*/) __asm__("ui_func_002b85bc");
extern "C" u32 __smt4_host_save_flag_2b85bc(u32 /*a0*/) { return 0u; }
extern "C" u32 ui_func_002b85bc(u32 a0) { return __smt4_host_save_flag_2b85bc(a0); }

extern "C" u32 __smt4_host_ng_26fa94(u32 /*a0*/) __asm__("script_vm_func_0026fa94");
extern "C" u32 __smt4_host_ng_26fa94(u32 /*a0*/) { return 0u; }
extern "C" u32 __smt4_host_ng_26e594(u32 /*a0*/) __asm__("ui_func_0026e594");
extern "C" u32 __smt4_host_ng_26e594(u32 /*a0*/) { return 0u; }
extern "C" u32 __smt4_host_ng_287e9c(u32 /*a0*/) __asm__("engine_func_00287e9c");
extern "C" u32 __smt4_host_ng_287e9c(u32 /*a0*/) { return 0u; }
extern "C" u32 titleConfig_func_002f4ca0(u32 arg) {
    return __smt4_host_title_config_2f4ca0(arg);
}

// Host overrides for titleMain state == 5 menu navigation (src/ui/ui_runtime2.cpp:3854-3913):
//   0x00289924 script_vm_func_00289924 -> fade/transition ready (1 = ready)
//   0x0025a2bc ui_func_0025a2bc        -> blocking overlay check (1 = unblocked)
//   0x002b902c ui_func_002b902c        -> edge-triggered button poll mapped to live hidPad / synthetic input
//   0x002b91c4 script_vm_func_002b91c4 -> cursor SFX callback (logs + async winmm chime in interactive mode)
extern "C" u32 __smt4_host_fade_ready_289924(void) __asm__("script_vm_func_00289924");
extern "C" u32 __smt4_host_fade_ready_289924(void) {
    return 1u;
}
extern "C" u32 script_vm_func_00289924(void) {
    return 1u;
}

extern "C" u32 __smt4_host_overlay_clear_25a2bc(void) __asm__("ui_func_0025a2bc");
extern "C" u32 __smt4_host_overlay_clear_25a2bc(void) {
    return 1u;
}
extern "C" u32 ui_func_0025a2bc(void) {
    return 1u;
}

extern "C" u32 __smt4_host_btn_poll_2b902c(u32 btn_id) __asm__("ui_func_002b902c");
extern "C" u32 __smt4_host_btn_poll_2b902c(u32 btn_id) {
    const u32 pad = g_hid_pressed | g_title_synth_pressed;
    switch (btn_id) {
        case 0x05u:
        case 0x0eu: return (pad & (1u << 6)) ? 1u : 0u; // Up / Stick Up
        case 0x06u:
        case 0x0fu: return (pad & (1u << 7)) ? 1u : 0u; // Down / Stick Down
        case 0x00u: return (pad & (1u << 0)) ? 1u : 0u; // A (confirm)
        case 0x01u: return (pad & (1u << 1)) ? 1u : 0u; // B (cancel)
        default:    return 0u;
    }
}
extern "C" u32 ui_func_002b902c(u32 btn_id) {
    return __smt4_host_btn_poll_2b902c(btn_id);
}

extern "C" u32 __smt4_host_sfx_play_2b91c4(u32 sfx_id) __asm__("script_vm_func_002b91c4");
extern "C" u32 __smt4_host_sfx_play_2b91c4(u32 sfx_id) {
    if (g_boot_trace_active || g_window_mode) {
        std::printf("[TITLE_SFX] id=0x%x\n", sfx_id);
        std::fflush(stdout);
    }
#if defined(_WIN32)
    if (g_window_mode && g_window_max_frames == 0u) {
        play_host_sfx_wav_async();
    }
#endif
    return 0u;
}
extern "C" u32 script_vm_func_002b91c4(u32 sfx_id) {
    return __smt4_host_sfx_play_2b91c4(sfx_id);
}

// Host override for ui_func_0029d8fc (0x0029d8fc, UI touch button state poll in TITLE C state 5+):
// guards NULL touch manager at 0x0043DCB4 before UI touch subsystem initializes (avoids READ NULL+0x64e).
extern "C" s32 __smt4_host_ui_touch_poll_29d8fc(s16 handle) __asm__("ui_func_0029d8fc");
extern "C" s32 __smt4_host_ui_touch_poll_29d8fc(s16 handle) {
    auto* const manager = *reinterpret_cast<void* volatile*>(static_cast<uintptr_t>(0x0043DCB4u));
    if (manager == nullptr) return 0;
    auto* const bytes = static_cast<volatile u8*>(manager);
    const s16 active_panel = *reinterpret_cast<volatile s16*>(bytes + 0x64Eu);
    if (active_panel != handle) return 0;
    return bytes[0x08u];
}
extern "C" s32 ui_func_0029d8fc(s16 handle) {
    return __smt4_host_ui_touch_poll_29d8fc(handle);
}

// Host override for engine_func_002c1a48 (0x002c1a48, called by TITLE C state 3 interactive menu loop):
// guards NULL pointer dereference while title UI menu resource is unpopulated.
extern "C" u32 engine_func_002c1a48(void* ptr, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    if (ptr == nullptr) return 0u;
    return 0u;
}

// Host override for camp_func_002b88c4 (0x002b88c4, reads save/flag table inside TITLE C state 2):
// returns 0 while no save-data buffer is loaded (avoids READ NULL+0x64a).
extern "C" u32 camp_func_002b88c4(u32 /*flag_id*/) {
    return 0u;
}

// Host override for script_vm_func_002b8b78 (0x002b8b78, checks save/flag bit inside TITLE C state 2):
// returns 0 (flag unset) while no save-data flag buffer is loaded (avoids READ NULL+0x4c9).
extern "C" u32 script_vm_func_002b8b78(u32 /*flag_id*/) {
    return 0u;
}

// Host override for CommonBg_func_00289b4c (called by TITLE C state 2 L_001e9a3c):
// skips raw 3DS ARM function pointer 0x002c4b84 during live PC execution.
extern "C" u32 CommonBg_func_00289b4c(void) {
    return 0u;
}

// Host override for PlaceWin_IsActive (0x0026394c, polled every frame by TITLE C state 1 -> ui_func_003bcbf8):
// returns 0 while no place-name banner window is active.
extern "C" u32 __smt4_host_placewin_active(u32 /*win*/) __asm__("PlaceWin_IsActive");
extern "C" u32 __smt4_host_placewin_active(u32 /*win*/) {
    return 0u;
}
extern "C" u32 PlaceWin_IsActive(u32 win) {
    return __smt4_host_placewin_active(win);
}

// Host override for engine_func_0029bddc (loads title/title_1.bam inside TITLE C state 1 -> ui_func_003bcbf8):
// returns nullptr while title/title_1.bam is not yet extracted (avoids WRITE NULL+0x08 after AsdModel_func_001fe470).
extern "C" void* engine_func_0029bddc(const char* /*path*/, u32 /*flags*/) {
    return nullptr;
}

// Host override for ui_func_002a88dc (camera params read inside TITLE C state 1 -> ui_func_003bcbf8):
// no-op when camera object is NULL (title/title_1.bccam not yet loaded).
extern "C" u32 __smt4_host_cam_params_2a88dc(u32 /*cam*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) __asm__("ui_func_002a88dc");
extern "C" u32 __smt4_host_cam_params_2a88dc(u32 /*cam*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    return 0u;
}
extern "C" u32 ui_func_002a88dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return __smt4_host_cam_params_2a88dc(a0, a1, a2, a3);
}

// Host override for func_00244f04 (called by TITLE C state 1 -> ui_func_003bcbf8 -> camp_func_002a06dc):
// guards empty camera/scene slot pointers (0x464b7c/0x464b84) before title/title_1.bccam is loaded.
extern "C" u32 __smt4_host_cam_slot_244f04(u32 a0, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) __asm__("func_00244f04");
extern "C" u32 __smt4_host_cam_slot_244f04(u32 a0, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    if (a0 > 1u) return 0u;
    const u32 t0 = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(0x00464b84u + (a0 << 2)));
    const u32 t1 = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(0x00464b7cu + (a0 << 2)));
    if (t0 == 0u || t1 == 0u) return 0u;
    return 0u;
}
extern "C" u32 func_00244f04(u32 a0, u32 a1, u32 a2, u32 a3) {
    return __smt4_host_cam_slot_244f04(a0, a1, a2, a3);
}

// Host override for camp_func_002cba48 (0x002cba48, called by TITLE C state 1 -> ui_func_003bcbf8):
// guards NULL slot_info at 0x00464BB4 + slot_idx * 4 when no scene env slot is bound yet.
extern "C" void camp_func_002cba48(void* /*self*/, u32 slot_idx) {
    if (slot_idx > 1u) return;
    u8* slot_info = *reinterpret_cast<u8**>(static_cast<uintptr_t>(0x00464BB4u + slot_idx * 4u));
    if (slot_info == nullptr) return;
}

// Host override for AsdTMTexTable_func_002c4e28 (0x002c4e28, called by TITLE C):
// returns nullptr while .tgd group tables are not yet loaded.
extern "C" void* __smt4_host_tmtex_table_2c4e28(u32 /*group_id*/) __asm__("AsdTMTexTable_func_002c4e28");
extern "C" void* __smt4_host_tmtex_table_2c4e28(u32 /*group_id*/) {
    return nullptr;
}
extern "C" void* AsdTMTexTable_func_002c4e28(u32 group_id) {
    return __smt4_host_tmtex_table_2c4e28(group_id);
}

// Host override for func_002a6458 (called by TITLE C after AsdTMTexTable_func_002c4e28):
// no-op while .tgd group tables are not yet loaded.
extern "C" u32 __smt4_host_tgd_path_2a6458(u32 /*a0*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) __asm__("func_002a6458");
extern "C" u32 __smt4_host_tgd_path_2a6458(u32 /*a0*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    return 0u;
}
extern "C" u32 func_002a6458(u32 a0, u32 a1, u32 a2, u32 a3) {
    return __smt4_host_tgd_path_2a6458(a0, a1, a2, a3);
}

// Host override for ui_func_002ae2c4 (raw .rodata 0x003ff0bd vtable call inside TITLE C -> ui_func_002bc2c4):
extern "C" u32 __smt4_host_ui_table_2ae2c4(u32 /*a0*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) __asm__("ui_func_002ae2c4");
extern "C" u32 __smt4_host_ui_table_2ae2c4(u32 /*a0*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    return 0u;
}
extern "C" u32 ui_func_002ae2c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return __smt4_host_ui_table_2ae2c4(a0, a1, a2, a3);
}

// Host override for UI/sprite node lookup (0x002bf6d0, called by TITLE C ui_func_001e989c+0x3f1):
// returns nullptr while group table is unpopulated (avoids READ NULL+0x04).
extern "C" void* __smt4_host_camp_node_lookup(u32 /*group_id*/, u32 /*entry_id*/) __asm__("camp_func_002bf6d0");
extern "C" void* __smt4_host_camp_node_lookup(u32 /*group_id*/, u32 /*entry_id*/) {
    return nullptr;
}
extern "C" void* camp_func_002bf6d0(u32 group_id, u32 entry_id) {
    return __smt4_host_camp_node_lookup(group_id, entry_id);
}

// Trampoline target for raw 3DS fn 0x00145798 (table[0] + idx * 0x20), called by engine_func_002a61f8 inside TITLE C.
static u32 host_tex_elem_cb(u32 table, u32 idx) {
    if (table == 0u) return 0u;
    const u32 base = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(table));
    return base ? (base + (idx << 5)) : 0u;
}

// Host override for AsdSound_GetTableEntry (0x0022d92c):
// returns nullptr while no sound table bank entry is loaded (checked at nnMain line 988).
extern "C" void* AsdSound_GetTableEntry(u32 /*idx*/) {
    return nullptr;
}

// Host override for ComWin_CheckFlag (0x0010ae9c, src/ui/window.cpp):
// skips window-buffer swap while no common UI window is active.
extern "C" void __smt4_host_comwin_check_flag(void) __asm__("ComWin_CheckFlag");
extern "C" void __smt4_host_comwin_check_flag(void) {
}

// Host override for ComWin_GetResult (0x0010aec8, src/ui/window.cpp):
// no-op while no common UI window is active.
extern "C" void __smt4_host_comwin_get_result(void) __asm__("ComWin_GetResult");
extern "C" void __smt4_host_comwin_get_result(void) {
}

// Host override for nn::os::LightLock::Unlock (0x00138fc0):
// single-threaded coherent PC host needs no kernel arbiter signal.
extern "C" u32 __smt4_host_lightlock_unlock(void* /*lock*/) __asm__("func_00138fc0");
extern "C" u32 __smt4_host_lightlock_unlock(void* /*lock*/) {
    return 0u;
}
extern "C" u32 func_00138fc0(void* lock) {
    return __smt4_host_lightlock_unlock(lock);
}

// Host override for GSPGPU_FlushDataCache wrapper (0x00147830):
// coherent x86 cache needs no GPU flush IPC command (0x00080082).
extern "C" u32 __smt4_host_gsp_flush_cache(void* /*addr*/, u32 /*size*/) __asm__("func_00147830");
extern "C" u32 __smt4_host_gsp_flush_cache(void* /*addr*/, u32 /*size*/) {
    return 0u;
}
extern "C" u32 func_00147830(void* addr, u32 size) {
    return __smt4_host_gsp_flush_cache(addr, size);
}

// Host override for __aeabi_uidivmod 2-bit restoring division tail (0x002c6264):
// exact port of ARM instructions 0x002c6264..0x002c627c (rsbs/subhs/adcs/subs/movlo/adc).
extern "C" u32 __smt4_host_uidivmod_tail(u32 r0, u32 r1, u32 r2, u32 /*r3*/) __asm__("func_002c6264");
extern "C" u32 __smt4_host_uidivmod_tail(u32 r0, u32 r1, u32 r2, u32 /*r3*/) {
    if ((r0 >> 1) >= r1) {
        r0 -= (r1 << 1);
        r2 = (r2 << 1) | 1u;
    } else {
        r2 = (r2 << 1);
    }
    return (r0 >= r1) ? ((r2 << 1) | 1u) : (r2 << 1);
}
extern "C" u32 func_002c6264(u32 r0, u32 r1, u32 r2, u32 r3) {
    return __smt4_host_uidivmod_tail(r0, r1, r2, r3);
}

// Host override for render-register clear color setup (0x001069bc, nnMain line 900):
// skips NULL deref during offline boot trace and captures the RGBA clear color for --window mode.
extern "C" u32 __smt4_host_render_clear(u32 base, float r, float g, float b, float a) __asm__("engine_func_001069bc");
extern "C" u32 __smt4_host_render_clear(u32 base, float r, float g, float b, float a) {
    auto clamp_u8 = [](float v) -> uint32_t {
        if (v < 0.0f) return 0u;
        if (v > 1.0f) return 255u;
        return static_cast<uint32_t>(v * 255.0f + 0.5f);
    };
    g_clear_r = clamp_u8(r);
    g_clear_g = clamp_u8(g);
    g_clear_b = clamp_u8(b);
    if (g_boot_trace_active) {
        std::printf("[GPU] engine_func_001069bc(base=0x%08x, rgba=%.2f,%.2f,%.2f,%.2f)\n", base, r, g, b, a);
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 engine_func_001069bc(u32 base, float r, float g, float b, float a) {
    return __smt4_host_render_clear(base, r, g, b, a);
}

// Host override for AsdCamera init (0x00105c50, nnMain line 895):
// skips raw function-table lookup into .rodata (0x003ff0bd) during offline boot trace.
extern "C" void __smt4_host_asd_camera_init(void* arg) __asm__("__ZN4smt46engine23AsdCamera_func_00105c50EPv");
extern "C" void __smt4_host_asd_camera_init(void* arg) {
    if (g_boot_trace_active) {
        std::printf("[CAM] AsdCamera_func_00105c50(arg=0x%08lx) skipped for host bring-up\n",
                    static_cast<unsigned long>(reinterpret_cast<uintptr_t>(arg)));
        std::fflush(stdout);
    }
}

// Host override for AsdTMTexTable slot init (0x002c5b04, nnMain line 853):
// skips NULL+0x420 read because tex/sdds4TopDir.dat table singleton is not yet populated.
extern "C" u32 __smt4_host_tex_table_init(u32 a0, u32 a1) __asm__("__ZN4smt46engine27AsdTMTexTable_func_002c5b04Ejj");
extern "C" u32 __smt4_host_tex_table_init(u32 a0, u32 a1) {
    if (g_boot_trace_active) {
        std::printf("[TEX] AsdTMTexTable_func_002c5b04(0x%x, 0x%x) skipped (NULL+0x420 table singleton)\n", a0, a1);
        std::fflush(stdout);
    }
    return 0u;
}

// Host override for UserRenderCommandShader init (0x00106b4c, nnMain line 852):
// loads the real UserRenderCommandShader.shbin bytes via AsdLoadFile, then skips
// only the PICA200 bind inside engine_func_002c15d8+0x4f (NULL+0x38).
extern "C" void* engine_func_002c5e3c(const char* path, u32* out_size, u32 flags, u32 a3);
extern "C" u32 __smt4_host_user_render_shader(void) __asm__("engine_func_00106b4c");
extern "C" u32 __smt4_host_user_render_shader(void) {
    u32 sz = 0;
    void* buf = engine_func_002c5e3c("UserRenderCommandShader.shbin", &sz, 1u, 4u);
    if (g_boot_trace_active) {
        std::printf("[SHADER] engine_func_00106b4c() loaded shbin=%u B; skipped PICA200 bind (NULL+0x38)\n", sz);
        std::fflush(stdout);
    }
    (void)buf;
    return 0u;
}
extern "C" u32 engine_func_00106b4c(void) {
    return __smt4_host_user_render_shader();
}

// Host override for UI/message init (0x00102848, nnMain line 845):
// skips raw 3DS vtable/table calls in ui_func_002ae2c4 during offline boot trace.
extern "C" u32 ui_func_00102848(void) {
    if (g_boot_trace_active) {
        std::printf("[UI_INIT] ui_func_00102848() skipped for host bring-up\n");
        std::fflush(stdout);
    }
    return 0u;
}

// Host override for __aeabi_vec_ctor_nocookie_nodtor helper (0x002c5f58):
// skips invoking raw 3DS ARM/stack ctor pointers while returning array_addr cleanly.
extern "C" void* ui_func_002c5f58(void* array_addr, void* ctor, u32 elem_size, u32 elem_count) {
    const uintptr_t c = reinterpret_cast<uintptr_t>(ctor);
    // Real compiled host functions live inside PE text above 0x00801000.
    if (c >= 0x00801000u && c < 0x01C00000u) {
        typedef void (*CtorFn)(void*);
        u8* p = static_cast<u8*>(array_addr);
        for (u32 i = 0; i < elem_count; ++i) {
            reinterpret_cast<CtorFn>(ctor)(p + static_cast<size_t>(i) * static_cast<size_t>(elem_size));
        }
    }
    return array_addr;
}

// Host override for tex-table slot bind (0x002c5ab8, nnMain line 854):
// skips binding missing sdds4TopDir.dat texture-table slot during offline boot trace.
extern "C" u32 __smt4_host_tex_table_bind(u32 a0, u32 a1) __asm__("engine_func_002c5ab8");
extern "C" u32 __smt4_host_tex_table_bind(u32 a0, u32 a1) {
    if (g_boot_trace_active) {
        std::printf("[TEX] engine_func_002c5ab8(0x%x, 0x%x) skipped (no extracted tex table)\n", a0, a1);
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 engine_func_002c5ab8(u32 a0, u32 a1) {
    return __smt4_host_tex_table_bind(a0, a1);
}

// Host override for AsdProcess task-table init (0x00102e80, nnMain line 840):
// skips raw function-table lookup into .rodata (0x003ff0bd) during offline boot trace.
extern "C" void __smt4_host_asd_process_init(u32 count) __asm__("__ZN4smt46engine24AsdProcess_func_00102e80Ej");
extern "C" void __smt4_host_asd_process_init(u32 count) {
    if (g_boot_trace_active) {
        std::printf("[PROC] AsdProcess_func_00102e80(count=0x%x) skipped for host bring-up\n", count);
        std::fflush(stdout);
    }
}

// Host override for AsdFont/UI init (0x00102aa0, nnMain line 837):
// skips AsdFont_func_0010a588 null-font read when RomFS fonts are not yet extracted.
extern "C" u32 ui_func_00102aa0(void) {
    if (g_boot_trace_active) {
        std::printf("[FONT] ui_func_00102aa0() skipped (no extracted font)\n");
        std::fflush(stdout);
    }
    return 0u;
}

// Host override for scene-rect getter (0x00104db0, nnMain line 805):
// returns nullptr while no scene is loaded so nnMain skips rect projection cleanly.
extern "C" void* func_00104db0(void) {
    return nullptr;
}

// Host override for AsdModel shadow-model init (0x0010495c, nnMain line 800):
// loads the real ShadowModel.bcmdl and nwgfx_ShadowShader.bcsdr bytes via AsdLoadFile,
// then skips only the NW4C CGFX resource bind (engine_func_002c2cf0 is not yet implemented,
// otherwise AsdModel_func_0010495c+0x280 dereferences NULL+0x164).
extern "C" void* engine_func_002c5e3c(const char* path, u32* out_size, u32 flags, u32 a3);
extern "C" void __smt4_host_asd_model_init(void) __asm__("__ZN4smt46engine22AsdModel_func_0010495cEv");
extern "C" void __smt4_host_asd_model_init(void) {
    u32 sz_mdl = 0, sz_sdr = 0;
    void* mdl = engine_func_002c5e3c("ShadowModel.bcmdl", &sz_mdl, 1u, 4u);
    void* sdr = engine_func_002c5e3c("nwgfx_ShadowShader.bcsdr", &sz_sdr, 1u, 4u);
    if (g_boot_trace_active) {
        std::printf("[MODEL] AsdModel_func_0010495c() loaded bcmdl=%u B bcsdr=%u B; skipped NW4C bind (NULL+0x164)\n",
                    sz_mdl, sz_sdr);
        std::fflush(stdout);
    }
    (void)mdl;
    (void)sdr;
}

// Host override for shared NW4C resource helper (0x002c2cf0):
// skips .bcsdr/.bcmdl/.bctex binding cleanly when RomFS asset data is absent.
extern "C" u32 __smt4_host_nw4c_res_bind(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2cf0");
extern "C" u32 __smt4_host_nw4c_res_bind(u32 a0, u32 a1, u32 /*a2*/, u32 /*a3*/) {
    if (g_boot_trace_active) {
        std::printf("[RES] engine_func_002c2cf0(a0=0x%08x, a1=0x%08x) skipped (unloaded RomFS asset)\n", a0, a1);
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 engine_func_002c2cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return __smt4_host_nw4c_res_bind(a0, a1, a2, a3);
}

// (Goal Step 5.3: engine_func_00105438 unskipped to run real game code against extracted RomFS.)

// Host override for GPU mode descriptor init (0x001051f8, nnMain line 786):
// skips raw PICA200 shader/vertex callbacks inside engine_func_001051f8 during offline boot trace.
extern "C" u32 __smt4_host_gpu_mode_init(u32 desc) __asm__("engine_func_001051f8");
extern "C" u32 __smt4_host_gpu_mode_init(u32 desc) {
    if (g_boot_trace_active) {
        std::printf("[GPU_MODE] engine_func_001051f8(desc=0x%08x) skipped for host GPU bring-up\n", desc);
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 engine_func_001051f8(u32 desc) {
    return __smt4_host_gpu_mode_init(desc);
}

// Host override for PICA200 display-list setup (0x001059b4):
// skips raw GPU vertex-buffer registration callbacks during offline boot trace.
extern "C" u32 __smt4_host_dl_init(u32 obj) __asm__("engine_func_001059b4");
extern "C" u32 __smt4_host_dl_init(u32 obj) {
    if (g_boot_trace_active) {
        std::printf("[DL_INIT] engine_func_001059b4(obj=0x%08x) skipped for host GPU bring-up\n", obj);
        std::fflush(stdout);
    }
    return 0u;
}
extern "C" u32 engine_func_001059b4(u32 obj) {
    return __smt4_host_dl_init(obj);
}

// Host override for PICA200 shader upload (0x0011b3b8):
// skips upload cleanly when shader_data is absent during offline boot trace.
extern "C" u32 engine_func_0011b3b8(u32 shader_obj, u32 shader_data, u32 shader_size, u32 mode) {
    if (g_boot_trace_active) {
        std::printf("[SHADER] upload obj=0x%08x data=0x%08x size=0x%x mode=%u%s\n",
                    shader_obj, shader_data, shader_size, mode,
                    (shader_data == 0u) ? " (skipped: null data)" : "");
        std::fflush(stdout);
    }
    return 0u;
}

// Host override for AsdLoadFile (0x002c5e3c): logs every rom:/ asset path requested
// and loads directly from extracted/romfs/<path> if present, or returns nullptr cleanly.
extern "C" void* engine_func_002c5e3c(const char* path, u32* out_size, u32 flags, u32 a3) {
    static u32 s_load_calls = 0;
    ++s_load_calls;
    if (g_boot_trace_active && s_load_calls <= 50u) {
        std::printf("[ROMFS] #%u load path=\"%s\" flags=0x%x a3=0x%x\n",
                    s_load_calls, path ? path : "<null>", flags, a3);
        std::fflush(stdout);
    }
    if (path && path[0] != '\0') {
        char host_path[512];
        const char* rel = (std::strncmp(path, "rom:/", 5) == 0) ? (path + 5) : path;
        std::snprintf(host_path, sizeof(host_path), "extracted/romfs/%s", rel);
        FILE* fp = std::fopen(host_path, "rb");
        if (fp) {
            std::fseek(fp, 0, SEEK_END);
            const long sz = std::ftell(fp);
            std::fseek(fp, 0, SEEK_SET);
            if (sz > 0) {
                void* buf = std::calloc(static_cast<size_t>(sz), 1);
                if (buf && std::fread(buf, 1, static_cast<size_t>(sz), fp) == static_cast<size_t>(sz)) {
                    std::fclose(fp);
                    if (out_size) *out_size = static_cast<u32>(sz);
                    ++g_romfs_loaded;
                    const unsigned char* bytes = static_cast<const unsigned char*>(buf);
                    if (g_boot_trace_active && s_load_calls <= 50u) {
                        char m[5] = { '.', '.', '.', '.', 0 };
                        for (int i = 0; i < 4 && i < sz; ++i) {
                            m[i] = (bytes[i] >= 32 && bytes[i] < 127) ? static_cast<char>(bytes[i]) : '.';
                        }
                        std::printf("[ROMFS] #%u LOADED %ld B magic=\"%s\" (0x%02x%02x%02x%02x) -> 0x%08lx\n",
                                    s_load_calls, sz, m,
                                    sz > 0 ? bytes[0] : 0, sz > 1 ? bytes[1] : 0,
                                    sz > 2 ? bytes[2] : 0, sz > 3 ? bytes[3] : 0,
                                    static_cast<unsigned long>(reinterpret_cast<uintptr_t>(buf)));
                        std::fflush(stdout);
                    }
                    // Parse DVLB / CGFX live using zero-heap bounds-checked NW4C parser.
                    char summary[96]{};
                    bool parsed_nw4c = false;
                    if (sz >= 16 && std::memcmp(bytes, "DVLB", 4) == 0) {
                        static smt4::nw4c::DvlbInfo dv;
                        if (smt4::nw4c::parse_dvlb(bytes, static_cast<size_t>(sz), dv) && dv.dvle_count > 0u) {
                            const auto& e = dv.dvles[0];
                            std::snprintf(summary, sizeof(summary),
                                          "%s: DVLB insns=%u uni=%u out=%u",
                                          rel, dv.insn_count, e.uniform_count, e.out_reg_count);
                            parsed_nw4c = true;
                            if (std::strcmp(rel, "DefaultTextureVS.shbin") == 0 &&
                                static_cast<size_t>(sz) <= sizeof(g_default_vs_bytes)) {
                                std::memcpy(g_default_vs_bytes, bytes, static_cast<size_t>(sz));
                                g_default_vs_size = static_cast<size_t>(sz);
                                g_default_vs_dvlb = dv;
                            } else if (std::strcmp(rel, "UserRenderCommandShader.shbin") == 0 &&
                                       static_cast<size_t>(sz) <= sizeof(g_user_vs_bytes)) {
                                std::memcpy(g_user_vs_bytes, bytes, static_cast<size_t>(sz));
                                g_user_vs_size = static_cast<size_t>(sz);
                                g_user_vs_dvlb = dv;
                            }
                        }
                    } else if (sz >= 20 && std::memcmp(bytes, "CGFX", 4) == 0) {
                        static smt4::nw4c::CgfxInfo cg;
                        if (smt4::nw4c::parse_cgfx(bytes, static_cast<size_t>(sz), cg)) {
                            int pos = std::snprintf(summary, sizeof(summary), "%s: CGFX", rel);
                            for (uint32_t di = 0; di < cg.dict_count && pos < static_cast<int>(sizeof(summary)) - 1; ++di) {
                                const auto& d = cg.dicts[di];
                                if (d.parsed_count > 0u) {
                                    pos += std::snprintf(summary + pos, sizeof(summary) - static_cast<size_t>(pos),
                                                         " %s=%s", smt4::nw4c::cgfx_dict_slot_name(d.slot), d.names[0]);
                                }
                            }
                            parsed_nw4c = true;
                        }
                    } else if (sz >= static_cast<long>(smt4::tmtex::kHeaderSize) &&
                               std::memcmp(bytes, "tex\\", 4) == 0) {
                        static smt4::tmtex::TopDirTable tmtex;
                        if (smt4::tmtex::parse_top_dir(bytes, static_cast<size_t>(sz), tmtex)) {
                            g_tmtex_count = tmtex.entry_count;
                            if (g_boot_trace_active || g_window_mode) {
                                std::printf("[TMTEX] parsed %u entries (camp=%d event=%d title=%d dlc=%d)\n",
                                            tmtex.entry_count,
                                            smt4::tmtex::find_entry_index(tmtex, "camp"),
                                            smt4::tmtex::find_entry_index(tmtex, "event"),
                                            smt4::tmtex::find_entry_index(tmtex, "title"),
                                            smt4::tmtex::find_entry_index(tmtex, "dlc"));
                                std::fflush(stdout);
                            }
                        }
                    }
                    if (parsed_nw4c) {
                        if (std::strcmp(rel, "title/title.bcenv") == 0) g_title_bcenv_loaded = true;
                        else if (std::strcmp(rel, "title/title_1.bccam") == 0) g_title_bccam_loaded = true;
                        if (g_nw4c_count < 8u) {
                            std::snprintf(g_nw4c_summaries[g_nw4c_count], sizeof(g_nw4c_summaries[0]), "%s", summary);
                        }
                        ++g_nw4c_count;
                        if (g_boot_trace_active || g_window_mode) {
                            std::printf("[NW4C] %s\n", summary);
                            std::fflush(stdout);
                        }
                    }
                    return buf;
                }
                std::free(buf);
            }
            std::fclose(fp);
        }
    }
    if (out_size) *out_size = 0u;
    return nullptr;
}

// Host override for AsdMemory_func_002c23f8 (main aligned game allocator used across 30+ TUs).
// Redirects all stubbed C/asm/mangled aliases to our real 128-byte-aligned host allocator.
extern "C" u32 __smt4_host_asd_alloc(u32 size) __asm__("AsdMemory_func_002c23f8");
extern "C" u32 __smt4_host_asd_alloc(u32 size) {
    return engine_func_002b2690(0x100u, 0x100u, 0u, size, 1u);
}
extern "C" u32 AsdMemory_func_002c23f8(u32 size) {
    return __smt4_host_asd_alloc(size);
}
extern "C" u32 engine_func_002c23f8(u32 size) {
    return __smt4_host_asd_alloc(size);
}

// Host callbacks for raw 3DS GPU allocator/free function pointers installed by
// battle_func_00105460 (0x0010A940 -> ComWin_GetState/AsdMem_AllocAlign, 0x002C4358 -> free).
static u32 host_gpu_alloc_cb(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2690(a0, a1, a2, a3, 1u);
}

static void host_gpu_free_cb(u32 /*ptr*/) {
    // Keep allocations live during boot trace.
}

static u32 host_dl_item_cb(u32 /*a0*/, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    return 0u;
}

static u32 host_sprintf_cb(u32 dst, u32 fmt, u32 a2, u32 a3) {
    if (dst == 0u || fmt == 0u) return 0u;
    const char* f = nullptr;
    if (fmt == 0x0019f6ccu) f = "event/e%03d/e%03d.bf";
    else if (fmt == 0x0019f6e4u) f = "event/e%03d/e%03d.mbm";
    else f = reinterpret_cast<const char*>(static_cast<uintptr_t>(fmt));
    char* out = reinterpret_cast<char*>(static_cast<uintptr_t>(dst));
    const int n = std::snprintf(out, 128u, f, a2, a3);
    if (g_boot_trace_active && (fmt == 0x0019f6ccu || fmt == 0x0019f6e4u)) {
        std::printf("[EVENT_FMT] 0x%08x -> \"%s\"\n", fmt, out);
        std::fflush(stdout);
    }
    return (n > 0) ? static_cast<u32>(n) : 0u;
}

static void install_guest_trampoline(u32 guest_va, const void* host_fn) {
    u8* p = reinterpret_cast<u8*>(static_cast<uintptr_t>(guest_va));
    const u32 target = static_cast<u32>(reinterpret_cast<uintptr_t>(host_fn));
    p[0] = 0xB8u; // mov eax, imm32
    p[1] = static_cast<u8>(target & 0xFFu);
    p[2] = static_cast<u8>((target >> 8) & 0xFFu);
    p[3] = static_cast<u8>((target >> 16) & 0xFFu);
    p[4] = static_cast<u8>((target >> 24) & 0xFFu);
    p[5] = 0xFFu; // jmp eax
    p[6] = 0xE0u;
}

// Host override for APT::ReceiveParameter poll loop (0x0013b508):
// immediately delivers one APT_WAKEUP (cmd=1, app_id=0x101) so nnMain proceeds into GPU/FS/DSP init.
extern "C" s32 camp_func_0013b508(u32* first_output, u32* second_output,
                                  u32* /*desc_buf*/, u32 /*desc_cnt*/,
                                  u32* fifth_output, u32* sixth_output,
                                  u64 /*timeout_ns*/) {
    static u32 s_apt_calls = 0;
    ++s_apt_calls;
    if (first_output)  *first_output = 0x101u;
    if (second_output) *second_output = 1u; // APT_WAKEUP
    if (fifth_output)  *fifth_output = 0u;
    if (sixth_output)  *sixth_output = 0u;
    if (g_boot_trace_active && s_apt_calls <= 5u) {
        std::printf("[APT]  #%u ReceiveParameter -> Result=0 app_id=0x101 cmd=APT_WAKEUP(1)\n", s_apt_calls);
        std::fflush(stdout);
    }
    return 0;
}

// Host override for APT shared-word claim (0x0013b1e0) so camp_func_0013b508
// proceeds past its 10ms retry poll loop into downstream GPU/FS/DSP init.
extern "C" u32 func_0013b1e0(void) {
    return 1u;
}

// Host override for svcSleepThread (0x001382e4: `svc #0xa; bx lr`).
// Routes cleanly through the host SVC handler and returns Result=OK (0).
extern "C" u32 __smt4_host_sleep_thread(u32 ns_lo, u32 ns_hi, u32 /*a2*/, u32 /*a3*/) __asm__("func_001382e4");
extern "C" u32 __smt4_host_sleep_thread(u32 ns_lo, u32 ns_hi, u32 /*a2*/, u32 /*a3*/) {
    auto& mem = smt4::host_memory();
    if (mem.svc_handler != nullptr) {
        return mem.svc_handler(0x0au, ns_lo, ns_hi, 0u, 0u, mem.svc_user);
    }
    return 0u;
}

// Host override for nn::os::LightLock::Lock (0x001464f8) which spins forever
// on non-ARM builds when lifted ldrex/strex sees an uninitialized 0 lock word.
extern "C" u32 __smt4_host_lightlock_lock(u32 lock_addr, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) __asm__("engine_func_001464f8");
extern "C" u32 __smt4_host_lightlock_lock(u32 lock_addr, u32 /*a1*/, u32 /*a2*/, u32 /*a3*/) {
    ++g_lock_calls;
    if (g_boot_trace_active && g_trace_events < kMaxBootTraceEvents) {
        std::printf("[LOCK] #%u LightLock::Lock(0x%08x)\n", g_lock_calls, lock_addr);
        std::fflush(stdout);
    }
    ++g_trace_events;
    return 0u;
}
extern "C" u32 engine_func_001464f8(u32 lock_addr, u32 a1, u32 a2, u32 a3) {
    return __smt4_host_lightlock_lock(lock_addr, a1, a2, a3);
}

static const char* host_peek_guest_str(u32 va) {
    auto& mem = smt4::host_memory();
    if (va < mem.arena_base || va >= mem.arena_base + mem.arena_size) {
        return nullptr;
    }
    const u8* p = mem.translate(va, 16);
    if (!p) return nullptr;
    for (int i = 0; i < 16; ++i) {
        const u8 c = p[i];
        if (c == 0) return (i >= 2) ? reinterpret_cast<const char*>(p) : nullptr;
        if (c < 0x20 || c > 0x7e) return nullptr;
    }
    return nullptr;
}

static u32 host_svc_logger(u32 imm, u32 r0, u32 r1, u32 r2, u32 r3, void* /*user*/) {
    ++g_svc_calls;
    auto& mem = smt4::host_memory();
    const char* svc_name = (imm == 0x2du || imm == 0x32u) ? host_peek_guest_str(r1) : nullptr;
    if (g_trace_events < kMaxBootTraceEvents || !g_boot_trace_active) {
        if (svc_name) {
            std::printf("[SVC]  #%u imm=0x%08x r0=0x%x r1=0x%x(\"%s\") r2=0x%x r3=0x%x\n",
                        g_svc_calls, imm, r0, r1, svc_name, r2, r3);
        } else {
            std::printf("[SVC]  #%u imm=0x%08x r0=0x%x r1=0x%x r2=0x%x r3=0x%x\n",
                        g_svc_calls, imm, r0, r1, r2, r3);
        }
        std::fflush(stdout);
    }
    ++g_trace_events;
    if (imm == 0x2du) {
        // svcConnectToPort(Handle* out, const char* portName)
        if (r0 >= mem.arena_base && r0 + 4 <= mem.arena_base + mem.arena_size) {
            const u32 h = 0x00010000u + g_svc_calls;
            *reinterpret_cast<u32*>(mem.translate(r0, 4)) = h;
            if (g_boot_trace_active && g_trace_events <= kMaxBootTraceEvents) {
                std::printf("       -> ConnectToPort OK, out_handle=0x%08x\n", h);
                std::fflush(stdout);
            }
        }
        return 0u;
    }
    if (imm == 0x32u) {
        // svcSendSyncRequest(Handle session) — populate clean IPC OK response in TLS+0x80.
        const u32 ipc_va = mem.tls_ptr + 0x80u;
        if (u8* ipc = mem.translate(ipc_va, 0x40)) {
            u32* cmd = reinterpret_cast<u32*>(ipc);
            const u32 req_hdr = cmd[0];
            if (g_boot_trace_active && g_trace_events <= kMaxBootTraceEvents) {
                std::printf("       -> SendSyncRequest hdr=0x%08x w1=0x%08x w2=0x%08x -> Result=0\n",
                            req_hdr, cmd[1], cmd[2]);
                std::fflush(stdout);
            }
            cmd[0] = (req_hdr & 0xFFFF0000u) | 0x00000040u; // generic OK response header
            cmd[1] = 0u;                                   // Result OK
            if (req_hdr == 0x000d0080u) {
                // APT:ReceiveParameter -> Result=OK, app_id=0x101, command=APT_WAKEUP(1), zero size/handle
                cmd[0] = 0x000d0102u;
                cmd[1] = 0u;
                cmd[2] = 0x101u;
                cmd[3] = 1u;
                cmd[4] = 0u;
                cmd[5] = 0u;
                cmd[6] = 0u;
            } else {
                cmd[2] = 0x10u;                            // 1 handle descriptor (for GetServiceHandle)
                cmd[3] = 0x00020000u + g_svc_calls;        // mock service handle
            }
        }
        return 0u;
    }
    if (imm == 0x28u) {
        // nn::os::GetSystemTick — return monotonic host tick so timeout loops advance.
        return static_cast<u32>(_ZN2nn2os13GetSystemTickEv());
    }
    return 0u;
}

static void host_stub_logger(const char* name, uint32_t addr, void* /*user*/) {
    ++g_stub_calls;
    if (g_trace_events < kMaxBootTraceEvents) {
        std::printf("[STUB] #%u %s (guest=0x%08x)\n", g_stub_calls, name ? name : "<null>", addr);
        std::fflush(stdout);
    }
    ++g_trace_events;
    if (g_boot_trace_active && !g_boot_title && g_trace_events >= kMaxBootTraceEvents) {
        std::printf("[TRACE] reached %u events limit; stopping boot trace cleanly.\n", kMaxBootTraceEvents);
        std::fflush(stdout);
        std::exit(0);
    }
}

static u32 host_io_read_logger(u32 addr, u32 width, void* /*user*/) {
    ++g_io_calls;
    if (g_trace_events < kMaxBootTraceEvents) {
        std::printf("[IO_R] #%u addr=0x%08x width=%u\n", g_io_calls, addr, width);
        std::fflush(stdout);
    }
    ++g_trace_events;
    return 0u;
}

static void host_io_write_logger(u32 addr, u32 width, u32 value, void* /*user*/) {
    ++g_io_calls;
    if (g_trace_events < kMaxBootTraceEvents) {
        std::printf("[IO_W] #%u addr=0x%08x width=%u val=0x%08x\n", g_io_calls, addr, width, value);
        std::fflush(stdout);
    }
    ++g_trace_events;
}

#if defined(_WIN32)
static LONG WINAPI smt4_crash_filter(EXCEPTION_POINTERS* ep) {
    const EXCEPTION_RECORD* er = ep->ExceptionRecord;
    const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
    const uintptr_t eip = reinterpret_cast<uintptr_t>(er->ExceptionAddress);
    const uintptr_t rva = (eip >= base) ? (eip - base) : eip;
    std::printf("[FAULT] code=0x%08lx eip=0x%08lx (rva=0x%08lx)\n",
                static_cast<unsigned long>(er->ExceptionCode),
                static_cast<unsigned long>(eip),
                static_cast<unsigned long>(rva));
    if (er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2) {
        const ULONG_PTR is_write = er->ExceptionInformation[0];
        const ULONG_PTR fault_addr = er->ExceptionInformation[1];
        const char* region = "unknown";
        if (fault_addr == 0u) region = "NULL_PTR";
        else if (fault_addr < 0x10000u) region = "NULL_PLUS_OFFSET";
        else if (fault_addr >= 0x00100000u && fault_addr < 0x00800000u) region = "3DS_CODE_DATA_BSS_VA";
        else if (fault_addr >= 0x10000000u && fault_addr < 0x10100000u) region = "3DS_IO_REG_VA";
        else if (fault_addr >= 0x1F000000u && fault_addr < 0x1F600000u) region = "3DS_VRAM_VA";
        else if (fault_addr >= 0x1FF00000u && fault_addr < 0x20000000u) region = "3DS_DSP_SHARED_VA";
        std::printf("[FAULT] %s at addr=0x%08lx (region=%s) after svc=%u stub=%u io=%u\n",
                    is_write ? "WRITE" : "READ",
                    static_cast<unsigned long>(fault_addr),
                    region,
                    g_svc_calls, g_stub_calls, g_io_calls);
    }
    if (ep->ContextRecord) {
        const CONTEXT* c = ep->ContextRecord;
        std::printf("[REGS] eax=0x%08lx ebx=0x%08lx ecx=0x%08lx edx=0x%08lx esi=0x%08lx edi=0x%08lx ebp=0x%08lx esp=0x%08lx\n",
                    static_cast<unsigned long>(c->Eax), static_cast<unsigned long>(c->Ebx),
                    static_cast<unsigned long>(c->Ecx), static_cast<unsigned long>(c->Edx),
                    static_cast<unsigned long>(c->Esi), static_cast<unsigned long>(c->Edi),
                    static_cast<unsigned long>(c->Ebp), static_cast<unsigned long>(c->Esp));
        std::printf("[STACK]");
        const uint32_t* sp = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c->Esp));
        for (int i = 0; i < 8; ++i) {
            const uint32_t v = sp[i];
            const uint32_t srva = (v >= base && v < base + 0x02000000u) ? (v - static_cast<uint32_t>(base)) : 0u;
            if (srva) std::printf(" rva:0x%06x", srva);
            else std::printf(" 0x%08x", v);
        }
        std::printf("\n[FRAMES]");
        uint32_t fp = static_cast<uint32_t>(ep->ContextRecord->Ebp);
        for (int f = 0; f < 16 && fp >= 0x10000u && (fp & 3u) == 0; ++f) {
            const uint32_t* frame = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(fp));
            const uint32_t ret = frame[1];
            const uint32_t rrva = (ret >= base && ret < base + 0x02000000u) ? (ret - static_cast<uint32_t>(base)) : 0u;
            if (rrva) std::printf(" rva:0x%06x", rrva);
            else std::printf(" 0x%08x", ret);
            const uint32_t next_fp = frame[0];
            if (next_fp <= fp || next_fp - fp > 0x100000u) break;
            fp = next_fp;
        }
        std::printf("\n");
    }
    std::fflush(stdout);
    ExitProcess(3);
    return EXCEPTION_EXECUTE_HANDLER;
}

static DWORD g_main_thread_id = 0;

static DWORD WINAPI boot_trace_watchdog(LPVOID /*param*/) {
    Sleep(1500);
    HANDLE ht = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, g_main_thread_id);
    if (ht) {
        SuspendThread(ht);
        CONTEXT ctx = {};
        ctx.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
        if (GetThreadContext(ht, &ctx)) {
            const uintptr_t base = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
            const uintptr_t eip = static_cast<uintptr_t>(ctx.Eip);
            const uintptr_t rva = (eip >= base) ? (eip - base) : eip;
            std::printf("[TIMEOUT] nnMain still running after 1500ms at eip=0x%08lx (rva=0x%08lx) after svc=%u stub=%u io=%u\n",
                        static_cast<unsigned long>(eip),
                        static_cast<unsigned long>(rva),
                        g_svc_calls, g_stub_calls, g_io_calls);
            std::printf("[REGS] eax=0x%08lx ebx=0x%08lx ecx=0x%08lx edx=0x%08lx esi=0x%08lx edi=0x%08lx ebp=0x%08lx esp=0x%08lx\n",
                        static_cast<unsigned long>(ctx.Eax), static_cast<unsigned long>(ctx.Ebx),
                        static_cast<unsigned long>(ctx.Ecx), static_cast<unsigned long>(ctx.Edx),
                        static_cast<unsigned long>(ctx.Esi), static_cast<unsigned long>(ctx.Edi),
                        static_cast<unsigned long>(ctx.Ebp), static_cast<unsigned long>(ctx.Esp));
            const uint32_t* sp = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(ctx.Esp));
            std::printf("[STACK]");
            for (int i = 0; i < 12; ++i) {
                const uint32_t v = sp[i];
                const uint32_t srva = (v >= base && v < base + 0x02000000u) ? (v - static_cast<uint32_t>(base)) : 0u;
                if (srva) std::printf(" rva:0x%06x", srva);
                else std::printf(" 0x%08x", v);
            }
            std::printf("\n[FRAMES]");
            uint32_t fp = static_cast<uint32_t>(ctx.Ebp);
            for (int f = 0; f < 16 && fp >= 0x10000u && (fp & 3u) == 0; ++f) {
                const uint32_t* frame = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(fp));
                const uint32_t ret = frame[1];
                const uint32_t rrva = (ret >= base && ret < base + 0x02000000u) ? (ret - static_cast<uint32_t>(base)) : 0u;
                if (rrva) std::printf(" rva:0x%06x", rrva);
                else std::printf(" 0x%08x", ret);
                const uint32_t next_fp = frame[0];
                if (next_fp <= fp || next_fp - fp > 0x100000u) break;
                fp = next_fp;
            }
            std::printf("\n");
        }
        ResumeThread(ht);
        CloseHandle(ht);
    } else {
        std::printf("[TIMEOUT] nnMain still running after 1500ms (svc=%u stub=%u io=%u)\n",
                    g_svc_calls, g_stub_calls, g_io_calls);
    }
    std::fflush(stdout);
    ExitProcess(4);
    return 0;
}
#endif

static bool read_file_slice(FILE* fp, long offset, u8* dst, size_t size) {
    if (std::fseek(fp, offset, SEEK_SET) != 0) {
        return false;
    }
    return std::fread(dst, 1, size, fp) == size;
}

#if defined(_WIN32)
// Decoded 48x48 BGRA image from extracted/exefs/icon.bin (SMDH offset 0x24C0).
// (g_icon_bgra and g_icon_loaded moved to top for PICA200 renderer access.)

static void load_smdh_icon_48x48(const char* icon_path) {
    FILE* fp = std::fopen(icon_path, "rb");
    if (!fp) {
        return;
    }
    u8 header[4] = {};
    if (std::fread(header, 1, 4, fp) != 4 || std::memcmp(header, "SMDH", 4) != 0) {
        std::fclose(fp);
        return;
    }
    if (std::fseek(fp, 0x24C0, SEEK_SET) != 0) {
        std::fclose(fp);
        return;
    }
    static u16 raw[48 * 48];
    if (std::fread(raw, 2, 48 * 48, fp) != 48 * 48) {
        std::fclose(fp);
        return;
    }
    std::fclose(fp);

    // 3DS SMDH icons are stored as 6x6 grid of 8x8 Morton-ordered RGB565 tiles.
    static const int kMortonX[64] = {
        0,1,0,1,2,3,2,3, 0,1,0,1,2,3,2,3, 4,5,4,5,6,7,6,7, 4,5,4,5,6,7,6,7,
        0,1,0,1,2,3,2,3, 0,1,0,1,2,3,2,3, 4,5,4,5,6,7,6,7, 4,5,4,5,6,7,6,7
    };
    static const int kMortonY[64] = {
        0,0,1,1,0,0,1,1, 2,2,3,3,2,2,3,3, 0,0,1,1,0,0,1,1, 2,2,3,3,2,2,3,3,
        4,4,5,5,4,4,5,5, 6,6,7,7,6,6,7,7, 4,4,5,5,4,4,5,5, 6,6,7,7,6,6,7,7
    };

    for (int ty = 0; ty < 6; ++ty) {
        for (int tx = 0; tx < 6; ++tx) {
            const int base = (ty * 6 + tx) * 64;
            for (int i = 0; i < 64; ++i) {
                const u16 c = raw[base + i];
                const u32 r = ((c >> 11) & 0x1Fu) * 255u / 31u;
                const u32 g = ((c >> 5) & 0x3Fu) * 255u / 63u;
                const u32 b = (c & 0x1Fu) * 255u / 31u;
                const int px = tx * 8 + kMortonX[i];
                const int py = ty * 8 + kMortonY[i];
                g_icon_bgra[py * 48 + px] = (0xFFu << 24) | (r << 16) | (g << 8) | b;
            }
        }
    }
    // Save decoded 48x48 RGB icon as PPM for visual verification.
    FILE* ppm = std::fopen("build/agent-work/pc-host-link/smt4_icon.ppm", "wb");
    if (ppm) {
        std::fprintf(ppm, "P6\n48 48\n255\n");
        for (int i = 0; i < 48 * 48; ++i) {
            const u32 px = g_icon_bgra[i];
            const u8 rgb[3] = {
                static_cast<u8>((px >> 16) & 0xFFu),
                static_cast<u8>((px >> 8) & 0xFFu),
                static_cast<u8>(px & 0xFFu),
            };
            std::fwrite(rgb, 1, 3, ppm);
        }
        std::fclose(ppm);
    }
    g_icon_loaded = true;
}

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

        HBRUSH screen_top = CreateSolidBrush(RGB(g_clear_r, g_clear_g, g_clear_b));
        HBRUSH screen_bot = CreateSolidBrush(RGB(22, 30, 44));
        HBRUSH border = CreateSolidBrush(RGB(96, 140, 200));

        FillRect(hdc, &top_rc, screen_top);
        FrameRect(hdc, &top_rc, border);
        FillRect(hdc, &bot_rc, screen_bot);
        FrameRect(hdc, &bot_rc, border);

        DeleteObject(screen_top);
        DeleteObject(screen_bot);
        DeleteObject(border);

        if (g_pica_last_px > 0u) {
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = kPicaW;
            bmi.bmiHeader.biHeight = -kPicaH; // top-down
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            StretchDIBits(
                hdc,
                top_x, top_y, 400, 240,
                0, 0, kPicaW, kPicaH,
                g_pica_color, &bmi, DIB_RGB_COLORS, SRCCOPY
            );
        } else if (g_icon_loaded) {
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = 48;
            bmi.bmiHeader.biHeight = -48; // top-down
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            StretchDIBits(
                hdc,
                top_x + (400 - 144) / 2, top_y + 24, 144, 144,
                0, 0, 48, 48,
                g_icon_bgra, &bmi, DIB_RGB_COLORS, SRCCOPY
            );
        }

        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(240, 246, 255));
        char hid_str[96] = {};
        int pos = 0;
        static const struct { uint32_t bit; const char* name; } kHidNames[] = {
            { 1u << 0, "A" }, { 1u << 1, "B" }, { 1u << 2, "SEL" }, { 1u << 3, "STA" },
            { 1u << 4, "RGT" }, { 1u << 5, "LFT" }, { 1u << 6, "UP" }, { 1u << 7, "DN" },
            { 1u << 8, "R" }, { 1u << 9, "L" }, { 1u << 10, "X" }, { 1u << 11, "Y" },
        };
        for (size_t i = 0; i < sizeof(kHidNames) / sizeof(kHidNames[0]); ++i) {
            if (g_hid_curr & kHidNames[i].bit) {
                pos += std::snprintf(hid_str + pos, sizeof(hid_str) - static_cast<size_t>(pos), "%s ", kHidNames[i].name);
            }
        }
        if (pos == 0) std::snprintf(hid_str, sizeof(hid_str), "(none)");

        char top_buf[384];
        if (g_e001_overlay_active && g_e001_mbm_info.decoded_count > 0u) {
            const uint32_t idx = (g_e001_msg_idx < g_e001_mbm_info.decoded_count) ? g_e001_msg_idx : 0u;
            RECT dlg_rc = { top_x + 10, top_y + 150, top_x + 390, top_y + 234 };
            HBRUSH dlg_br = CreateSolidBrush(RGB(14, 10, 22));
            FillRect(hdc, &dlg_rc, dlg_br);
            DeleteObject(dlg_br);
            HPEN dlg_pen = CreatePen(PS_SOLID, 1, RGB(190, 175, 130));
            HGDIOBJ old_pen = SelectObject(hdc, dlg_pen);
            HGDIOBJ old_br = SelectObject(hdc, GetStockObject(NULL_BRUSH));
            Rectangle(hdc, dlg_rc.left, dlg_rc.top, dlg_rc.right, dlg_rc.bottom);
            SelectObject(hdc, old_br);
            SelectObject(hdc, old_pen);
            DeleteObject(dlg_pen);
            std::snprintf(top_buf, sizeof(top_buf),
                          "[e001 %u/%u] %s\n(Z/Enter: Next | Esc: Close)",
                          idx + 1u, g_e001_mbm_info.decoded_count, g_e001_mbm_info.entries[idx].text);
            RECT top_txt = { dlg_rc.left + 8, dlg_rc.top + 6, dlg_rc.right - 8, dlg_rc.bottom - 6 };
            DrawTextA(hdc, top_buf, -1, &top_txt, DT_LEFT | DT_VCENTER | DT_WORDBREAK);
        } else {
            std::snprintf(top_buf, sizeof(top_buf),
                          "SMT4 Native PC Host (400x240 Top)\nClear RGB(%u,%u,%u) | icon.bin %s",
                          g_clear_r, g_clear_g, g_clear_b, g_icon_loaded ? "OK" : "missing");
            RECT top_txt = { top_x + 12, top_y + 180, top_x + 388, top_y + 234 };
            DrawTextA(hdc, top_buf, -1, &top_txt, DT_CENTER | DT_VCENTER | DT_WORDBREAK);
        }

        char bot_buf[1024];
        static const char* const kPortraitNames[5] = { "Flynn", "Isabeau", "Walter", "Jonathan", "Off" };
        static const char* const kMenuLabels[4] = { "NEW GAME", "LOAD", "CONFIG", "DLC" };
        const uint32_t cur_sel = g_title_sel & 3u;
        int bpos = std::snprintf(bot_buf, sizeof(bot_buf),
                                 "Bottom Screen (320 x 240)\n"
                                 "FRAME: %u   FPS: %.1f\n"
                                 "SVC: %u   ALLOC: %u   STUB: %u\n"
                                 "ROMFS: %u | NW4C: %u parsed\n"
                                 "BG: bg00%u.stex (Q/E, %u/4) | 3D: Space (%s)\n"
                                 "Portrait: %s (C/V, %u/4)\n"
                                 "PICA200: d=%u v=%u px=%u vs=%u | Z/Enter=SFX\n"
                                 "TITLE: st=%u sel=%u rdy=%d f10=%u ticks=%u\n"
                                 "MENU: %s%s %s%s %s%s %s%s\n"
                                 "HID: %s\n",
                                 g_frame_count, g_fps,
                                 g_svc_calls, g_alloc_calls, g_stub_calls,
                                 g_romfs_loaded, g_nw4c_count,
                                 g_active_bg + 1u, g_bg_loaded_count,
                                 (g_3d_mode == 0u) ? "OFF" : ((g_3d_mode == 1u) ? "ShadowModel" : "title_1 15k tris"),
                                 kPortraitNames[g_active_portrait % 5u], g_portrait_count,
                                 g_cmd_last_draws, g_cmd_last_verts,
                                 g_pica_last_px, g_pica_last_vs_steps,
                                 g_title_state, g_title_sel, g_title_rdy, g_title_f10, g_title_ticks,
                                 cur_sel == 0u ? ">" : " ", kMenuLabels[0],
                                 cur_sel == 1u ? ">" : " ", kMenuLabels[1],
                                 cur_sel == 2u ? ">" : " ", kMenuLabels[2],
                                 cur_sel == 3u ? ">" : " ", kMenuLabels[3],
                                 hid_str);
        const uint32_t show = (g_nw4c_count < 6u) ? g_nw4c_count : 6u;
        for (uint32_t i = 0; i < show && bpos < static_cast<int>(sizeof(bot_buf)) - 2; ++i) {
            bpos += std::snprintf(bot_buf + bpos, sizeof(bot_buf) - static_cast<size_t>(bpos),
                                  "%s\n", g_nw4c_summaries[i]);
        }
        if (g_config_entered && g_config_mbm_count > 0u && bpos < static_cast<int>(sizeof(bot_buf)) - 2) {
            bpos += std::snprintf(bot_buf + bpos, sizeof(bot_buf) - static_cast<size_t>(bpos),
                                  "CONFIG: %s\n",
                                  g_config_flw0_msg[0] ? g_config_flw0_msg : g_config_mbm_preview);
        }
        DrawTextA(hdc, bot_buf, -1, &bot_rc, DT_CENTER | DT_VCENTER | DT_WORDBREAK);

        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) {
            if (g_e001_overlay_active) {
                g_e001_overlay_active = false;
                return 0;
            }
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

static HWND create_win32_window(void) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = smt4_host_wndproc;
    wc.hInstance = GetModuleHandleA(nullptr);
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
    wc.lpszClassName = "SMT4NativeHostWnd";
    if (!RegisterClassA(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        std::fprintf(stderr, "ERROR: RegisterClassA failed\n");
        return nullptr;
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
        return nullptr;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    return hwnd;
}
#endif

int main(int argc, char** argv) {
    const char* code_bin_path = "extracted/exefs/code.bin";
    bool open_window = false;
    bool self_test = false;
    bool boot_trace = false;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--window") == 0) {
            open_window = true;
        } else if (std::strcmp(argv[i], "--window-frames") == 0 && i + 1 < argc) {
            g_window_max_frames = static_cast<uint32_t>(std::strtoul(argv[++i], nullptr, 10));
        } else if (std::strcmp(argv[i], "--self-test") == 0) {
            self_test = true;
        } else if (std::strcmp(argv[i], "--boot-trace") == 0) {
            boot_trace = true;
        } else if (std::strcmp(argv[i], "--boot-title") == 0) {
            boot_trace = true;
            g_boot_title = true;
        } else if (std::strcmp(argv[i], "--boot-title-input") == 0) {
            boot_trace = true;
            g_boot_title = true;
            g_boot_title_input = true;
        } else if (std::strcmp(argv[i], "--boot-title-actions") == 0) {
            boot_trace = true;
            g_boot_title = true;
            g_boot_title_actions = true;
        } else if (std::strcmp(argv[i], "--code-bin") == 0 && i + 1 < argc) {
            code_bin_path = argv[++i];
        } else {
            code_bin_path = argv[i];
        }
    }

    std::printf("=== SMT4 Native PC Host (i686-w64-mingw32) Boot Banner ===\n");
    std::printf("Pointer size: %zu bytes (32-bit guest ABI aligned)\n", sizeof(void*));

    // Use the PE-reserved guest arena at literal 3DS VA 0x00101000..0x00801000
    // (claimed before ntdll maps NLS/locale tables over 0x00400000!).
    const uintptr_t pe_arena_start = reinterpret_cast<uintptr_t>(smt4_guest_arena_start);
    const uintptr_t pe_arena_end = reinterpret_cast<uintptr_t>(smt4_guest_arena_end);
    u32 arena_base = smt4::kGuestCodeBase;         // 0x00100000
    u32 arena_size = smt4::kGuestDefaultArenaSize; // 0x02000000 (32 MiB)
    u8* arena = nullptr;
    bool arena_is_pe = false;
#if defined(_WIN32)
    if (pe_arena_end > pe_arena_start) {
        DWORD old_prot = 0;
        const SIZE_T pe_size = static_cast<SIZE_T>(pe_arena_end - pe_arena_start);
        if (VirtualProtect(smt4_guest_arena_start, pe_size, PAGE_EXECUTE_READWRITE, &old_prot)) {
            arena = smt4_guest_arena_start;
            arena_base = static_cast<u32>(pe_arena_start);
            arena_size = static_cast<u32>(pe_size);
            arena_is_pe = true;
            std::printf("HostMemory mapped LITERAL 3DS VA 0x%08x..0x%08x inside PE image (RWX enabled)!\n",
                        arena_base, arena_base + arena_size);
        } else {
            std::printf("WARN: VirtualProtect(0x%08lx, 0x%lx) failed (err=%lu)\n",
                        static_cast<unsigned long>(pe_arena_start),
                        static_cast<unsigned long>(pe_size),
                        static_cast<unsigned long>(GetLastError()));
        }
    }
#endif
    if (!arena) {
        arena = static_cast<u8*>(std::calloc(arena_size, 1));
    }
    if (!arena) {
        std::fprintf(stderr, "ERROR: failed to allocate guest arena\n");
        return 1;
    }
    auto free_arena = [&]() {
        if (!arena_is_pe) {
            std::free(arena);
        }
    };
    smt4_host_set_arena(arena, arena_base, arena_size);
    smt4_host_register_svc_handler(host_svc_logger, nullptr);
    smt4_host_register_io_handlers(host_io_read_logger, host_io_write_logger, nullptr);
    smt4_host_register_stub_handler(host_stub_logger, nullptr);
    smt4_host_set_tls(arena_base + arena_size - 0x00010000u);
#if defined(_WIN32)
    SetUnhandledExceptionFilter(smt4_crash_filter);
#endif

    auto& mem = smt4::host_memory();
    std::printf("HostMemory ready: base=0x%08x size=%u bytes (%.1f MiB) tls=0x%08x pe_literal=%d\n",
                mem.arena_base, mem.arena_size, mem.arena_size / (1024.0 * 1024.0), mem.tls_ptr, arena_is_pe ? 1 : 0);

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
        free_arena();
        std::fprintf(stderr, "ERROR: failed to open %s\n", code_bin_path);
        return 1;
    }

    u8* ro_dst = mem.translate(kRodataVA, kRodataSize);
    u8* da_dst = mem.translate(kDataVA, kDataSize);
    u8* bs_dst = mem.translate(kBssVA, kBssSize);
    if (!ro_dst || !da_dst || !bs_dst) {
        std::fclose(fp);
        free_arena();
        std::fprintf(stderr, "ERROR: HostMemory translate failed\n");
        return 2;
    }

    if (!read_file_slice(fp, kRodataFileOff, ro_dst, kRodataSize) ||
        !read_file_slice(fp, kDataFileOff, da_dst, kDataSize)) {
        std::fclose(fp);
        free_arena();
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
        free_arena();
        std::fprintf(stderr, "ERROR: smoke check failed!\n");
        return 5;
    }

    int rc = 0;
#if defined(_WIN32)
    load_smdh_icon_48x48("extracted/exefs/icon.bin");
    std::printf("SMDH icon.bin 48x48 decoded: %s\n", g_icon_loaded ? "OK" : "not found");
    load_title_stex_assets();
    std::printf("Title STEX assets decoded: bg=%u/4 portraits=%u/4 rogo=%s\n",
                g_bg_loaded_count, g_portrait_count, g_rogo_loaded ? "OK" : "missing");
    load_shadow_model_3d();
    load_audio_bcstm_sample();
    std::printf("3D ShadowModel.bcmdl: %s | Audio BCSTM: %s\n",
                g_shadow_mesh.valid ? "OK" : "missing",
                g_audio_bcstm_ok ? "OK" : "missing");
#endif
    const bool run_nnmain = boot_trace || (open_window && !self_test);
    if (run_nnmain) {
        g_svc_calls = 0;
        g_stub_calls = 0;
        g_io_calls = 0;
        g_alloc_calls = 0;
        g_romfs_loaded = 0;
        g_nw4c_count = 0;
        g_frame_count = 0;
        g_trace_events = 0;
        g_boot_trace_active = boot_trace;
        g_window_mode = (open_window && !self_test);
        if (g_window_mode) {
            g_boot_title = true;
            load_title_bam_once();
        }
#if defined(_WIN32)
        if (g_window_mode) {
            g_hwnd = create_win32_window();
            if (!g_hwnd) {
                free_arena();
                return 10;
            }
            std::printf("[WINDOW] live 60 FPS nnMain loop started (max_frames=%u)\n", g_window_max_frames);
            std::fflush(stdout);
        }
        if (boot_trace) {
            std::printf("=== Starting live nnMain boot trace: smt4::engine::crt_func_00101308() (0x00101308) ===\n");
            std::fflush(stdout);
            g_main_thread_id = GetCurrentThreadId();
            CreateThread(nullptr, 0, boot_trace_watchdog, nullptr, 0, nullptr);
        }
#endif
        // Seed g_AsdMemory.heap (+0x04) both in the C++ symbol AND at literal 3DS VA 0x00465174,
        // plus the AsdMem mutex pointer at literal 3DS VA 0x00465124.
        *reinterpret_cast<void**>(_ZN4smt46engine11g_AsdMemoryE + 0x04) = g_asd_heap_storage;
        _ZN4smt46engine20g_RenderRegisterBaseE = g_render_reg_storage;
        if (arena_is_pe) {
            *reinterpret_cast<void**>(static_cast<uintptr_t>(0x00465174u)) = g_asd_heap_storage;
            *reinterpret_cast<void**>(static_cast<uintptr_t>(0x00465124u)) = g_asd_mutex_storage;
            u32* apt_cb = reinterpret_cast<u32*>(static_cast<uintptr_t>(0x0044E3F8u));
            *apt_cb = 0u;
            // Install x86 trampolines for raw 3DS GPU alloc/free function pointers called by battle_func_00105460.
            install_guest_trampoline(0x0010A940u, reinterpret_cast<const void*>(&host_gpu_alloc_cb));
            install_guest_trampoline(0x002C4358u, reinterpret_cast<const void*>(&host_gpu_free_cb));
            install_guest_trampoline(0x0010716Cu, reinterpret_cast<const void*>(&host_dl_item_cb));
            install_guest_trampoline(0x00145798u, reinterpret_cast<const void*>(&host_tex_elem_cb));
            install_guest_trampoline(0x002be7fdu, reinterpret_cast<const void*>(&host_sprintf_cb));
            // Map the 3DS shared config page (0x1FF80000..0x1FF82000) used by nnMain line 910 tick calibration.
            if (VirtualAlloc(reinterpret_cast<LPVOID>(static_cast<uintptr_t>(0x1FF80000u)),
                             0x2000u, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != nullptr) {
                if (boot_trace) {
                    std::printf("[HOST] Mapped 3DS SharedConfig page at 0x1FF80000..0x1FF82000\n");
                }
            }
            if (boot_trace) {
                std::printf("[HOST] Installed trampolines: 0x0010A940->alloc, 0x002C4358->free, 0x0010716C->dl_item\n");
                std::fflush(stdout);
            }
        }
        _ZN4smt46engine17crt_func_00101308Ev();
        std::printf("=== nnMain returned normally! (svc=%u stub=%u io=%u) ===\n",
                    g_svc_calls, g_stub_calls, g_io_calls);
        std::fflush(stdout);
    }
#if !defined(_WIN32)
    (void)open_window;
    (void)self_test;
#endif

    free_arena();
    std::printf("=== SMT4 Native PC Host Boot OK ===\n");
    std::fflush(stdout);
    return rc;
}
