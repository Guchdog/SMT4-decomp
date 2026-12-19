// Tier 1 Batch E: all 180 non_matching texture-conversion leaf functions
// from tex_conv_leaves_170.cpp (stride 0x400), tex_conv_leaves_177.cpp (0x100),
// and tex_conv_leaves_17d.cpp (0x200), reusing src/engine/tex_conv_templates.h.
#include "engine/tex_conv_templates.h"

using namespace smt4::engine;

// --- src/engine/tex_conv_leaves_170.cpp ---
// DECOMP_FUNC(0x00170e20, 28)
extern "C" void h18_00170e20_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170e20<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00170e3c, 144)
extern "C" void h18_00170e3c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170e3c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00170ecc, 88)
extern "C" void h18_00170ecc_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170ecc<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00170f24, 308)
extern "C" void h18_00170f24_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170f24<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171058, 68)
extern "C" void h18_00171058_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171058<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017109c, 252)
extern "C" void h18_0017109c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017109c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171198, 124)
extern "C" void h18_00171198_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171198<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171214, 408)
extern "C" void h18_00171214_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171214<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001713ac, 68)
extern "C" void h18_001713ac_candidate(const u8* src, u8* dst, u32 count) { TexConv_001713ac<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001713f0, 252)
extern "C" void h18_001713f0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001713f0<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001714ec, 120)
extern "C" void h18_001714ec_candidate(const u8* src, u8* dst, u32 count) { TexConv_001714ec<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171564, 396)
extern "C" void h18_00171564_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171564<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001716f0, 64)
extern "C" void h18_001716f0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001716f0<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171730, 240)
extern "C" void h18_00171730_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171730<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171820, 92)
extern "C" void h18_00171820_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171820<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017187c, 316)
extern "C" void h18_0017187c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017187c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001719b8, 28)
extern "C" void h18_001719b8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001719b8<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001719d4, 104)
extern "C" void h18_001719d4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001719d4<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171a3c, 64)
extern "C" void h18_00171a3c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171a3c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171a7c, 200)
extern "C" void h18_00171a7c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171a7c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171b44, 52)
extern "C" void h18_00171b44_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171b44<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171b78, 168)
extern "C" void h18_00171b78_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171b78<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171c20, 84)
extern "C" void h18_00171c20_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171c20<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171c74, 252)
extern "C" void h18_00171c74_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171c74<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171d70, 48)
extern "C" void h18_00171d70_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171d70<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171da0, 164)
extern "C" void h18_00171da0_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171da0<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171e44, 80)
extern "C" void h18_00171e44_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171e44<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171e94, 240)
extern "C" void h18_00171e94_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171e94<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171f84, 48)
extern "C" void h18_00171f84_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171f84<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00171fb4, 156)
extern "C" void h18_00171fb4_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171fb4<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172050, 68)
extern "C" void h18_00172050_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172050<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172094, 204)
extern "C" void h18_00172094_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172094<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172160, 20)
extern "C" void h18_00172160_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172160<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172174, 64)
extern "C" void h18_00172174_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172174<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001721b4, 48)
extern "C" void h18_001721b4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001721b4<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001721e4, 136)
extern "C" void h18_001721e4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001721e4<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017226c, 40)
extern "C" void h18_0017226c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017226c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172294, 116)
extern "C" void h18_00172294_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172294<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172308, 60)
extern "C" void h18_00172308_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172308<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172344, 164)
extern "C" void h18_00172344_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172344<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001723e8, 32)
extern "C" void h18_001723e8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001723e8<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172408, 100)
extern "C" void h18_00172408_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172408<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017246c, 52)
extern "C" void h18_0017246c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017246c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001724a0, 140)
extern "C" void h18_001724a0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001724a0<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017252c, 32)
extern "C" void h18_0017252c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017252c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017254c, 92)
extern "C" void h18_0017254c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017254c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001725a8, 48)
extern "C" void h18_001725a8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001725a8<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001725d8, 128)
extern "C" void h18_001725d8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001725d8<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172658, 28)
extern "C" void h18_00172658_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172658<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172674, 84)
extern "C" void h18_00172674_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172674<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001726c8, 52)
extern "C" void h18_001726c8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001726c8<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001726fc, 144)
extern "C" void h18_001726fc_candidate(const u8* src, u8* dst, u32 count) { TexConv_001726fc<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017278c, 36)
extern "C" void h18_0017278c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017278c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001727b0, 100)
extern "C" void h18_001727b0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001727b0<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172814, 56)
extern "C" void h18_00172814_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172814<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017284c, 156)
extern "C" void h18_0017284c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017284c<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001728e8, 20)
extern "C" void h18_001728e8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001728e8<0x400>(src, dst, count); }
// DECOMP_FUNC(0x001728fc, 60)
extern "C" void h18_001728fc_candidate(const u8* src, u8* dst, u32 count) { TexConv_001728fc<0x400>(src, dst, count); }
// DECOMP_FUNC(0x00172938, 36)
extern "C" void h18_00172938_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172938<0x400>(src, dst, count); }
// DECOMP_FUNC(0x0017295c, 96)
extern "C" void h18_0017295c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017295c<0x400>(src, dst, count); }

// --- src/engine/tex_conv_leaves_177.cpp ---
// DECOMP_FUNC(0x00177420, 28)
extern "C" void h18_00177420_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170e20<0x100>(src, dst, count); }
// DECOMP_FUNC(0x0017743c, 144)
extern "C" void h18_0017743c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170e3c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001774cc, 88)
extern "C" void h18_001774cc_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170ecc<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177524, 308)
extern "C" void h18_00177524_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170f24<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177658, 68)
extern "C" void h18_00177658_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171058<0x100>(src, dst, count); }
// DECOMP_FUNC(0x0017769c, 252)
extern "C" void h18_0017769c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017109c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177798, 124)
extern "C" void h18_00177798_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171198<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177814, 408)
extern "C" void h18_00177814_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171214<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001779ac, 68)
extern "C" void h18_001779ac_candidate(const u8* src, u8* dst, u32 count) { TexConv_001713ac<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001779f0, 252)
extern "C" void h18_001779f0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001713f0<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177aec, 120)
extern "C" void h18_00177aec_candidate(const u8* src, u8* dst, u32 count) { TexConv_001714ec<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177b64, 396)
extern "C" void h18_00177b64_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171564<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177cf0, 64)
extern "C" void h18_00177cf0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001716f0<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177d30, 240)
extern "C" void h18_00177d30_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171730<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177e20, 92)
extern "C" void h18_00177e20_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171820<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177e7c, 316)
extern "C" void h18_00177e7c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017187c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177fb8, 28)
extern "C" void h18_00177fb8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001719b8<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00177fd4, 104)
extern "C" void h18_00177fd4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001719d4<0x100>(src, dst, count); }
// DECOMP_FUNC(0x0017803c, 64)
extern "C" void h18_0017803c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171a3c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x0017807c, 200)
extern "C" void h18_0017807c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171a7c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178144, 52)
extern "C" void h18_00178144_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171b44<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178178, 168)
extern "C" void h18_00178178_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171b78<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178220, 84)
extern "C" void h18_00178220_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171c20<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178274, 252)
extern "C" void h18_00178274_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171c74<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178370, 48)
extern "C" void h18_00178370_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171d70<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001783a0, 164)
extern "C" void h18_001783a0_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171da0<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178444, 80)
extern "C" void h18_00178444_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171e44<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178494, 240)
extern "C" void h18_00178494_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171e94<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178584, 48)
extern "C" void h18_00178584_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171f84<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001785b4, 156)
extern "C" void h18_001785b4_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171fb4<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178650, 68)
extern "C" void h18_00178650_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172050<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178694, 204)
extern "C" void h18_00178694_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172094<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178760, 20)
extern "C" void h18_00178760_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172160<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178774, 64)
extern "C" void h18_00178774_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172174<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001787b4, 48)
extern "C" void h18_001787b4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001721b4<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001787e4, 136)
extern "C" void h18_001787e4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001721e4<0x100>(src, dst, count); }
// DECOMP_FUNC(0x0017886c, 40)
extern "C" void h18_0017886c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017226c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178894, 116)
extern "C" void h18_00178894_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172294<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178908, 60)
extern "C" void h18_00178908_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172308<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178944, 164)
extern "C" void h18_00178944_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172344<0x100>(src, dst, count); }
// DECOMP_FUNC(0x001789e8, 32)
extern "C" void h18_001789e8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001723e8<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178a08, 100)
extern "C" void h18_00178a08_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172408<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178a6c, 52)
extern "C" void h18_00178a6c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017246c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178aa0, 140)
extern "C" void h18_00178aa0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001724a0<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178b2c, 32)
extern "C" void h18_00178b2c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017252c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178b4c, 92)
extern "C" void h18_00178b4c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017254c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178ba8, 48)
extern "C" void h18_00178ba8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001725a8<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178bd8, 128)
extern "C" void h18_00178bd8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001725d8<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178c58, 28)
extern "C" void h18_00178c58_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172658<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178c74, 84)
extern "C" void h18_00178c74_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172674<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178cc8, 52)
extern "C" void h18_00178cc8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001726c8<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178cfc, 144)
extern "C" void h18_00178cfc_candidate(const u8* src, u8* dst, u32 count) { TexConv_001726fc<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178d8c, 36)
extern "C" void h18_00178d8c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017278c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178db0, 100)
extern "C" void h18_00178db0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001727b0<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178e14, 56)
extern "C" void h18_00178e14_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172814<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178e4c, 156)
extern "C" void h18_00178e4c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017284c<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178ee8, 20)
extern "C" void h18_00178ee8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001728e8<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178efc, 60)
extern "C" void h18_00178efc_candidate(const u8* src, u8* dst, u32 count) { TexConv_001728fc<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178f38, 36)
extern "C" void h18_00178f38_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172938<0x100>(src, dst, count); }
// DECOMP_FUNC(0x00178f5c, 96)
extern "C" void h18_00178f5c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017295c<0x100>(src, dst, count); }

// --- src/engine/tex_conv_leaves_17d.cpp ---
// DECOMP_FUNC(0x0017da20, 28)
extern "C" void h18_0017da20_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170e20<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017da3c, 144)
extern "C" void h18_0017da3c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170e3c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017dacc, 88)
extern "C" void h18_0017dacc_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170ecc<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017db24, 308)
extern "C" void h18_0017db24_candidate(const u8* src, u8* dst, u32 count) { TexConv_00170f24<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017dc58, 68)
extern "C" void h18_0017dc58_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171058<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017dc9c, 252)
extern "C" void h18_0017dc9c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017109c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017dd98, 124)
extern "C" void h18_0017dd98_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171198<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017de14, 408)
extern "C" void h18_0017de14_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171214<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017dfac, 68)
extern "C" void h18_0017dfac_candidate(const u8* src, u8* dst, u32 count) { TexConv_001713ac<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017dff0, 252)
extern "C" void h18_0017dff0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001713f0<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e0ec, 120)
extern "C" void h18_0017e0ec_candidate(const u8* src, u8* dst, u32 count) { TexConv_001714ec<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e164, 396)
extern "C" void h18_0017e164_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171564<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e2f0, 64)
extern "C" void h18_0017e2f0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001716f0<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e330, 240)
extern "C" void h18_0017e330_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171730<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e420, 92)
extern "C" void h18_0017e420_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171820<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e47c, 316)
extern "C" void h18_0017e47c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017187c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e5b8, 28)
extern "C" void h18_0017e5b8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001719b8<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e5d4, 104)
extern "C" void h18_0017e5d4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001719d4<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e63c, 64)
extern "C" void h18_0017e63c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171a3c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e67c, 200)
extern "C" void h18_0017e67c_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171a7c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e744, 52)
extern "C" void h18_0017e744_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171b44<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e778, 168)
extern "C" void h18_0017e778_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171b78<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e820, 84)
extern "C" void h18_0017e820_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171c20<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e874, 252)
extern "C" void h18_0017e874_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171c74<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e970, 48)
extern "C" void h18_0017e970_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171d70<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017e9a0, 164)
extern "C" void h18_0017e9a0_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171da0<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ea44, 80)
extern "C" void h18_0017ea44_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171e44<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ea94, 240)
extern "C" void h18_0017ea94_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171e94<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017eb84, 48)
extern "C" void h18_0017eb84_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171f84<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ebb4, 156)
extern "C" void h18_0017ebb4_candidate(const u8* src, u8* dst, u32 count) { TexConv_00171fb4<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ec50, 68)
extern "C" void h18_0017ec50_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172050<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ec94, 204)
extern "C" void h18_0017ec94_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172094<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ed60, 20)
extern "C" void h18_0017ed60_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172160<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ed74, 64)
extern "C" void h18_0017ed74_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172174<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017edb4, 48)
extern "C" void h18_0017edb4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001721b4<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ede4, 136)
extern "C" void h18_0017ede4_candidate(const u8* src, u8* dst, u32 count) { TexConv_001721e4<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ee6c, 40)
extern "C" void h18_0017ee6c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017226c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ee94, 116)
extern "C" void h18_0017ee94_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172294<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ef08, 60)
extern "C" void h18_0017ef08_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172308<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017ef44, 164)
extern "C" void h18_0017ef44_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172344<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017efe8, 32)
extern "C" void h18_0017efe8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001723e8<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f008, 100)
extern "C" void h18_0017f008_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172408<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f06c, 52)
extern "C" void h18_0017f06c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017246c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f0a0, 140)
extern "C" void h18_0017f0a0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001724a0<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f12c, 32)
extern "C" void h18_0017f12c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017252c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f14c, 92)
extern "C" void h18_0017f14c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017254c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f1a8, 48)
extern "C" void h18_0017f1a8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001725a8<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f1d8, 128)
extern "C" void h18_0017f1d8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001725d8<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f258, 28)
extern "C" void h18_0017f258_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172658<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f274, 84)
extern "C" void h18_0017f274_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172674<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f2c8, 52)
extern "C" void h18_0017f2c8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001726c8<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f2fc, 144)
extern "C" void h18_0017f2fc_candidate(const u8* src, u8* dst, u32 count) { TexConv_001726fc<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f38c, 36)
extern "C" void h18_0017f38c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017278c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f3b0, 100)
extern "C" void h18_0017f3b0_candidate(const u8* src, u8* dst, u32 count) { TexConv_001727b0<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f414, 56)
extern "C" void h18_0017f414_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172814<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f44c, 156)
extern "C" void h18_0017f44c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017284c<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f4e8, 20)
extern "C" void h18_0017f4e8_candidate(const u8* src, u8* dst, u32 count) { TexConv_001728e8<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f4fc, 60)
extern "C" void h18_0017f4fc_candidate(const u8* src, u8* dst, u32 count) { TexConv_001728fc<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f538, 36)
extern "C" void h18_0017f538_candidate(const u8* src, u8* dst, u32 count) { TexConv_00172938<0x200>(src, dst, count); }
// DECOMP_FUNC(0x0017f55c, 96)
extern "C" void h18_0017f55c_candidate(const u8* src, u8* dst, u32 count) { TexConv_0017295c<0x200>(src, dst, count); }

