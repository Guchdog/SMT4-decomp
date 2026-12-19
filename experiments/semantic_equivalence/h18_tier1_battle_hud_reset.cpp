#include "types.h"
#include <cstddef>

namespace {

struct HudChannelState {
    u32 id0;    // +0x00 (reset to 0xFFFFFFFF)
    u32 id1;    // +0x04 (reset to 0xFFFFFFFF)
    u32 state0; // +0x08 (reset to 0)
    u32 state1; // +0x0C (reset to 0)
};
static_assert(offsetof(HudChannelState, id0) == 0x00);
static_assert(offsetof(HudChannelState, id1) == 0x04);
static_assert(offsetof(HudChannelState, state0) == 0x08);
static_assert(offsetof(HudChannelState, state1) == 0x0C);
static_assert(sizeof(HudChannelState) == 0x10);

inline void ResetHudChannel(u32 addr) {
    HudChannelState* const ch = reinterpret_cast<HudChannelState*>(addr);
    ch->id0 = 0xFFFFFFFFu;
    ch->id1 = 0xFFFFFFFFu;
    ch->state0 = 0u;
    ch->state1 = 0u;
}

inline void ClearHudFlag(u32 addr) {
    *reinterpret_cast<u32*>(addr) = 0u;
}

} // namespace

// DECOMP_FUNC(0x003efb38, 44)
extern "C" void h18_003efb38_candidate() { ResetHudChannel(0x004723A0u); }
// DECOMP_FUNC(0x003efb64, 44)
extern "C" void h18_003efb64_candidate() { ResetHudChannel(0x00473580u); }
// DECOMP_FUNC(0x003efb90, 44)
extern "C" void h18_003efb90_candidate() { ResetHudChannel(0x004737F8u); }
// DECOMP_FUNC(0x003efbbc, 44)
extern "C" void h18_003efbbc_candidate() { ResetHudChannel(0x00472580u); }
// DECOMP_FUNC(0x003efbe8, 44)
extern "C" void h18_003efbe8_candidate() { ResetHudChannel(0x0044E620u); }
// DECOMP_FUNC(0x003efc14, 44)
extern "C" void h18_003efc14_candidate() { ResetHudChannel(0x004734F0u); }
// DECOMP_FUNC(0x003efc40, 44)
extern "C" void h18_003efc40_candidate() { ResetHudChannel(0x00472328u); }
// DECOMP_FUNC(0x003efc6c, 20)
extern "C" void h18_003efc6c_candidate() { ClearHudFlag(0x0047352Cu); }
// DECOMP_FUNC(0x003efcdc, 44)
extern "C" void h18_003efcdc_candidate() { ResetHudChannel(0x00447040u); }
// DECOMP_FUNC(0x003efd80, 44)
extern "C" void h18_003efd80_candidate() { ResetHudChannel(0x0044DF60u); }
// DECOMP_FUNC(0x003efdac, 44)
extern "C" void h18_003efdac_candidate() { ResetHudChannel(0x0044D000u); }
// DECOMP_FUNC(0x003efdd8, 44)
extern "C" void h18_003efdd8_candidate() { ResetHudChannel(0x0044CDE0u); }
// DECOMP_FUNC(0x003efe04, 44)
extern "C" void h18_003efe04_candidate() { ResetHudChannel(0x0044CF68u); }
// DECOMP_FUNC(0x003efe30, 44)
extern "C" void h18_003efe30_candidate() { ResetHudChannel(0x0044D1E0u); }
// DECOMP_FUNC(0x003efe5c, 44)
extern "C" void h18_003efe5c_candidate() { ResetHudChannel(0x0044DF70u); }
// DECOMP_FUNC(0x003efe88, 44)
extern "C" void h18_003efe88_candidate() { ResetHudChannel(0x0044E088u); }
// DECOMP_FUNC(0x003effac, 20)
extern "C" void h18_003effac_candidate() { ClearHudFlag(0x00473284u); }
// DECOMP_FUNC(0x003effc0, 20)
extern "C" void h18_003effc0_candidate() { ClearHudFlag(0x00471BA4u); }
// DECOMP_FUNC(0x003effd4, 44)
extern "C" void h18_003effd4_candidate() { ResetHudChannel(0x0044E2D8u); }
// DECOMP_FUNC(0x003f005c, 44)
extern "C" void h18_003f005c_candidate() { ResetHudChannel(0x00465110u); }
// DECOMP_FUNC(0x003f0088, 44)
extern "C" void h18_003f0088_candidate() { ResetHudChannel(0x0043E058u); }
// DECOMP_FUNC(0x003f00b4, 44)
extern "C" void h18_003f00b4_candidate() { ResetHudChannel(0x0043DAE8u); }
// DECOMP_FUNC(0x003f00e0, 44)
extern "C" void h18_003f00e0_candidate() { ResetHudChannel(0x0043DB28u); }
// DECOMP_FUNC(0x003f010c, 44)
extern "C" void h18_003f010c_candidate() { ResetHudChannel(0x004463E0u); }
// DECOMP_FUNC(0x003f04d0, 44)
extern "C" void h18_003f04d0_candidate() { ResetHudChannel(0x00446410u); }
// DECOMP_FUNC(0x003f04fc, 44)
extern "C" void h18_003f04fc_candidate() { ResetHudChannel(0x0044D1B8u); }
// DECOMP_FUNC(0x003f0528, 44)
extern "C" void h18_003f0528_candidate() { ResetHudChannel(0x0043DCE0u); }
// DECOMP_FUNC(0x003f0554, 44)
extern "C" void h18_003f0554_candidate() { ResetHudChannel(0x0043E0E8u); }
// DECOMP_FUNC(0x003f1248, 44)
extern "C" void h18_003f1248_candidate() { ResetHudChannel(0x0044E168u); }
// DECOMP_FUNC(0x003f1274, 44)
extern "C" void h18_003f1274_candidate() { ResetHudChannel(0x0044E180u); }
// DECOMP_FUNC(0x003f12a0, 44)
extern "C" void h18_003f12a0_candidate() { ResetHudChannel(0x00471BB0u); }
// DECOMP_FUNC(0x003f12cc, 44)
extern "C" void h18_003f12cc_candidate() { ResetHudChannel(0x00433110u); }
// DECOMP_FUNC(0x003f12f8, 44)
extern "C" void h18_003f12f8_candidate() { ResetHudChannel(0x0043D9A0u); }
// DECOMP_FUNC(0x003f1324, 44)
extern "C" void h18_003f1324_candidate() { ResetHudChannel(0x004331E8u); }
// DECOMP_FUNC(0x003f1350, 44)
extern "C" void h18_003f1350_candidate() { ResetHudChannel(0x00434368u); }
// DECOMP_FUNC(0x003f137c, 44)
extern "C" void h18_003f137c_candidate() { ResetHudChannel(0x00435E38u); }
// DECOMP_FUNC(0x003f13a8, 44)
extern "C" void h18_003f13a8_candidate() { ResetHudChannel(0x0044E4A8u); }
// DECOMP_FUNC(0x003f13d4, 44)
extern "C" void h18_003f13d4_candidate() { ResetHudChannel(0x0043E098u); }
// DECOMP_FUNC(0x003f1400, 44)
extern "C" void h18_003f1400_candidate() { ResetHudChannel(0x00446368u); }
// DECOMP_FUNC(0x003f14d4, 44)
extern "C" void h18_003f14d4_candidate() { ResetHudChannel(0x004734B0u); }
// DECOMP_FUNC(0x003f1500, 44)
extern "C" void h18_003f1500_candidate() { ResetHudChannel(0x004722F8u); }
// DECOMP_FUNC(0x003f152c, 44)
extern "C" void h18_003f152c_candidate() { ResetHudChannel(0x00472318u); }
// DECOMP_FUNC(0x003f15fc, 44)
extern "C" void h18_003f15fc_candidate() { ResetHudChannel(0x0044E690u); }
// DECOMP_FUNC(0x003f1628, 44)
extern "C" void h18_003f1628_candidate() { ResetHudChannel(0x0044E268u); }
// DECOMP_FUNC(0x003f1654, 44)
extern "C" void h18_003f1654_candidate() { ResetHudChannel(0x0044CF20u); }
// DECOMP_FUNC(0x003f1680, 44)
extern "C" void h18_003f1680_candidate() { ResetHudChannel(0x004463C0u); }
// DECOMP_FUNC(0x003f16ac, 44)
extern "C" void h18_003f16ac_candidate() { ResetHudChannel(0x0044DEC0u); }
// DECOMP_FUNC(0x003f16d8, 44)
extern "C" void h18_003f16d8_candidate() { ResetHudChannel(0x00446DF0u); }
// DECOMP_FUNC(0x003f1704, 44)
extern "C" void h18_003f1704_candidate() { ResetHudChannel(0x00439D10u); }
// DECOMP_FUNC(0x003f1794, 44)
extern "C" void h18_003f1794_candidate() { ResetHudChannel(0x0043DF60u); }
// DECOMP_FUNC(0x003f17c0, 44)
extern "C" void h18_003f17c0_candidate() { ResetHudChannel(0x004640D8u); }
// DECOMP_FUNC(0x003f17ec, 44)
extern "C" void h18_003f17ec_candidate() { ResetHudChannel(0x00464AE0u); }
// DECOMP_FUNC(0x003f1850, 44)
extern "C" void h18_003f1850_candidate() { ResetHudChannel(0x00465248u); }
// DECOMP_FUNC(0x003f187c, 44)
extern "C" void h18_003f187c_candidate() { ResetHudChannel(0x00464CF0u); }
// DECOMP_FUNC(0x003f18a8, 44)
extern "C" void h18_003f18a8_candidate() { ResetHudChannel(0x0044EA30u); }
// DECOMP_FUNC(0x003f18d4, 44)
extern "C" void h18_003f18d4_candidate() { ResetHudChannel(0x0043DFC8u); }
// DECOMP_FUNC(0x003f1900, 44)
extern "C" void h18_003f1900_candidate() { ResetHudChannel(0x00433268u); }
// DECOMP_FUNC(0x003f192c, 44)
extern "C" void h18_003f192c_candidate() { ResetHudChannel(0x0043E3B8u); }
// DECOMP_FUNC(0x003f1958, 44)
extern "C" void h18_003f1958_candidate() { ResetHudChannel(0x00433E60u); }
// DECOMP_FUNC(0x003f1984, 44)
extern "C" void h18_003f1984_candidate() { ResetHudChannel(0x00446D20u); }
// DECOMP_FUNC(0x003f19b0, 44)
extern "C" void h18_003f19b0_candidate() { ResetHudChannel(0x00432CD0u); }
// DECOMP_FUNC(0x003f19dc, 44)
extern "C" void h18_003f19dc_candidate() { ResetHudChannel(0x0044DC58u); }
// DECOMP_FUNC(0x003f1a08, 44)
extern "C" void h18_003f1a08_candidate() { ResetHudChannel(0x00433160u); }
// DECOMP_FUNC(0x003f1ae8, 44)
extern "C" void h18_003f1ae8_candidate() { ResetHudChannel(0x00435E80u); }
// DECOMP_FUNC(0x003f1b14, 44)
extern "C" void h18_003f1b14_candidate() { ResetHudChannel(0x00434200u); }
// DECOMP_FUNC(0x003f1b40, 44)
extern "C" void h18_003f1b40_candidate() { ResetHudChannel(0x00434218u); }
// DECOMP_FUNC(0x003f1b6c, 44)
extern "C" void h18_003f1b6c_candidate() { ResetHudChannel(0x00439C78u); }
// DECOMP_FUNC(0x003f1bac, 44)
extern "C" void h18_003f1bac_candidate() { ResetHudChannel(0x004723B0u); }
// DECOMP_FUNC(0x003f1bd8, 44)
extern "C" void h18_003f1bd8_candidate() { ResetHudChannel(0x004736E0u); }
// DECOMP_FUNC(0x003f1c04, 44)
extern "C" void h18_003f1c04_candidate() { ResetHudChannel(0x00472778u); }
// DECOMP_FUNC(0x003f1c30, 44)
extern "C" void h18_003f1c30_candidate() { ResetHudChannel(0x00471FD0u); }
// DECOMP_FUNC(0x003f1c5c, 44)
extern "C" void h18_003f1c5c_candidate() { ResetHudChannel(0x00473508u); }
// DECOMP_FUNC(0x003f1c88, 44)
extern "C" void h18_003f1c88_candidate() { ResetHudChannel(0x00473518u); }
// DECOMP_FUNC(0x003f1d04, 44)
extern "C" void h18_003f1d04_candidate() { ResetHudChannel(0x00471AE0u); }
// DECOMP_FUNC(0x003f1d48, 44)
extern "C" void h18_003f1d48_candidate() { ResetHudChannel(0x00447050u); }
// DECOMP_FUNC(0x003f1d74, 44)
extern "C" void h18_003f1d74_candidate() { ResetHudChannel(0x0044CFA8u); }
// DECOMP_FUNC(0x003f1da0, 44)
extern "C" void h18_003f1da0_candidate() { ResetHudChannel(0x0044CEC0u); }
// DECOMP_FUNC(0x003f1dcc, 44)
extern "C" void h18_003f1dcc_candidate() { ResetHudChannel(0x0044CF40u); }
// DECOMP_FUNC(0x003f1e0c, 44)
extern "C" void h18_003f1e0c_candidate() { ResetHudChannel(0x00471B38u); }
// DECOMP_FUNC(0x003f1e50, 44)
extern "C" void h18_003f1e50_candidate() { ResetHudChannel(0x0043DFA0u); }
// DECOMP_FUNC(0x003f2000, 44)
extern "C" void h18_003f2000_candidate() { ResetHudChannel(0x0044EA48u); }
// DECOMP_FUNC(0x003f202c, 44)
extern "C" void h18_003f202c_candidate() { ResetHudChannel(0x0043DB00u); }
// DECOMP_FUNC(0x003f2058, 44)
extern "C" void h18_003f2058_candidate() { ResetHudChannel(0x00433DD8u); }
// DECOMP_FUNC(0x003f2084, 44)
extern "C" void h18_003f2084_candidate() { ResetHudChannel(0x0044D010u); }
// DECOMP_FUNC(0x003f20b0, 44)
extern "C" void h18_003f20b0_candidate() { ResetHudChannel(0x00432CB8u); }
// DECOMP_FUNC(0x003f20dc, 44)
extern "C" void h18_003f20dc_candidate() { ResetHudChannel(0x0044E1E8u); }
// DECOMP_FUNC(0x003f2108, 44)
extern "C" void h18_003f2108_candidate() { ResetHudChannel(0x00446D68u); }
// DECOMP_FUNC(0x003f2134, 44)
extern "C" void h18_003f2134_candidate() { ResetHudChannel(0x00465608u); }
// DECOMP_FUNC(0x003f2160, 44)
extern "C" void h18_003f2160_candidate() { ResetHudChannel(0x00432FD0u); }
// DECOMP_FUNC(0x003f218c, 44)
extern "C" void h18_003f218c_candidate() { ResetHudChannel(0x00432FE8u); }
// DECOMP_FUNC(0x003f21b8, 44)
extern "C" void h18_003f21b8_candidate() { ResetHudChannel(0x00433080u); }
// DECOMP_FUNC(0x003f21e4, 44)
extern "C" void h18_003f21e4_candidate() { ResetHudChannel(0x00433120u); }
// DECOMP_FUNC(0x003f22b0, 44)
extern "C" void h18_003f22b0_candidate() { ResetHudChannel(0x00434230u); }
// DECOMP_FUNC(0x003f23e0, 44)
extern "C" void h18_003f23e0_candidate() { ResetHudChannel(0x00465700u); }
// DECOMP_FUNC(0x003f240c, 44)
extern "C" void h18_003f240c_candidate() { ResetHudChannel(0x00465758u); }
// DECOMP_FUNC(0x003f2438, 44)
extern "C" void h18_003f2438_candidate() { ResetHudChannel(0x0044E488u); }
// DECOMP_FUNC(0x003f2464, 44)
extern "C" void h18_003f2464_candidate() { ResetHudChannel(0x0044E5C0u); }
// DECOMP_FUNC(0x003f2490, 44)
extern "C" void h18_003f2490_candidate() { ResetHudChannel(0x00472708u); }
// DECOMP_FUNC(0x003f24bc, 44)
extern "C" void h18_003f24bc_candidate() { ResetHudChannel(0x00472830u); }
// DECOMP_FUNC(0x003f251c, 44)
extern "C" void h18_003f251c_candidate() { ResetHudChannel(0x00472170u); }
// DECOMP_FUNC(0x003f2548, 44)
extern "C" void h18_003f2548_candidate() { ResetHudChannel(0x0044E8A0u); }
// DECOMP_FUNC(0x003f2574, 44)
extern "C" void h18_003f2574_candidate() { ResetHudChannel(0x00472B20u); }
// DECOMP_FUNC(0x003f25b4, 44)
extern "C" void h18_003f25b4_candidate() { ResetHudChannel(0x0043DF88u); }
// DECOMP_FUNC(0x003f25e0, 44)
extern "C" void h18_003f25e0_candidate() { ResetHudChannel(0x00472A00u); }
// DECOMP_FUNC(0x003f260c, 44)
extern "C" void h18_003f260c_candidate() { ResetHudChannel(0x00464BF0u); }
// DECOMP_FUNC(0x003f2638, 44)
extern "C" void h18_003f2638_candidate() { ResetHudChannel(0x0043DA80u); }
// DECOMP_FUNC(0x003f2664, 44)
extern "C" void h18_003f2664_candidate() { ResetHudChannel(0x00433208u); }
// DECOMP_FUNC(0x003f2738, 44)
extern "C" void h18_003f2738_candidate() { ResetHudChannel(0x0043DC90u); }
// DECOMP_FUNC(0x003f2764, 44)
extern "C" void h18_003f2764_candidate() { ResetHudChannel(0x0043E300u); }
// DECOMP_FUNC(0x003f2790, 44)
extern "C" void h18_003f2790_candidate() { ResetHudChannel(0x0043E320u); }
// DECOMP_FUNC(0x003f27bc, 44)
extern "C" void h18_003f27bc_candidate() { ResetHudChannel(0x0043D9E8u); }
// DECOMP_FUNC(0x003f27e8, 44)
extern "C" void h18_003f27e8_candidate() { ResetHudChannel(0x00433DE8u); }
// DECOMP_FUNC(0x003f2814, 44)
extern "C" void h18_003f2814_candidate() { ResetHudChannel(0x00439C68u); }
// DECOMP_FUNC(0x003f2840, 44)
extern "C" void h18_003f2840_candidate() { ResetHudChannel(0x0044E4B8u); }
// DECOMP_FUNC(0x003f286c, 44)
extern "C" void h18_003f286c_candidate() { ResetHudChannel(0x00472590u); }
// DECOMP_FUNC(0x003f2898, 44)
extern "C" void h18_003f2898_candidate() { ResetHudChannel(0x00472820u); }
// DECOMP_FUNC(0x003f28c4, 44)
extern "C" void h18_003f28c4_candidate() { ResetHudChannel(0x00476528u); }
// DECOMP_FUNC(0x003f292c, 44)
extern "C" void h18_003f292c_candidate() { ResetHudChannel(0x00472020u); }
// DECOMP_FUNC(0x003f2958, 44)
extern "C" void h18_003f2958_candidate() { ResetHudChannel(0x00472060u); }
// DECOMP_FUNC(0x003f29f8, 44)
extern "C" void h18_003f29f8_candidate() { ResetHudChannel(0x004734E0u); }
// DECOMP_FUNC(0x003f2a24, 44)
extern "C" void h18_003f2a24_candidate() { ResetHudChannel(0x00472250u); }
// DECOMP_FUNC(0x003f2ac0, 44)
extern "C" void h18_003f2ac0_candidate() { ResetHudChannel(0x00472A90u); }
// DECOMP_FUNC(0x003f2aec, 44)
extern "C" void h18_003f2aec_candidate() { ResetHudChannel(0x00471AB0u); }
// DECOMP_FUNC(0x003f2b18, 44)
extern "C" void h18_003f2b18_candidate() { ResetHudChannel(0x0044D160u); }
// DECOMP_FUNC(0x003f2b88, 44)
extern "C" void h18_003f2b88_candidate() { ResetHudChannel(0x00446D90u); }
