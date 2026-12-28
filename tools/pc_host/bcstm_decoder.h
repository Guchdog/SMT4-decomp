#ifndef SMT4_PC_HOST_BCSTM_DECODER_H
#define SMT4_PC_HOST_BCSTM_DECODER_H

// Standalone, zero-heap, bounds-checked Nintendo 3DS BCSTM (CSTM) DSP-ADPCM decoder
// for SMT4's native PC port (covers SMT4's 368 .bcstm stream audio files).

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace smt4::audio {

static constexpr uint32_t kMaxChannels = 2u;

struct DspAdpcmChannel {
    int16_t coefs[16]{};
    int16_t yn1 = 0;
    int16_t yn2 = 0;
};

struct BcstmInfo {
    bool     valid = false;
    uint32_t encoding = 0; // 0=PCM8, 1=PCM16, 2=DSP-ADPCM
    bool     looped = false;
    uint32_t channel_count = 0;
    uint32_t sample_rate = 0;
    uint32_t loop_start = 0;
    uint32_t loop_end = 0;
    uint32_t block_count = 0;
    uint32_t block_size = 0;
    uint32_t block_samples = 0;
    uint32_t last_block_size = 0;
    uint32_t last_block_samples = 0;
    uint32_t last_block_padded_size = 0;
    uint32_t data_offset = 0; // offset to PCM/ADPCM payload (DATA + 0x20)
    uint32_t data_size = 0;
    DspAdpcmChannel ch[kMaxChannels]{};
};

inline uint16_t rd_u16_le(const uint8_t* p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

inline int16_t rd_i16_le(const uint8_t* p) {
    const uint16_t u = rd_u16_le(p);
    int16_t s = 0;
    std::memcpy(&s, &u, sizeof(s));
    return s;
}

inline uint32_t rd_u32_le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

inline int16_t clamp_i16(int32_t v) {
    if (v < -32768) return -32768;
    if (v >  32767) return  32767;
    return static_cast<int16_t>(v);
}

inline bool parse_bcstm_info(const uint8_t* data, size_t size, BcstmInfo& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x40u || std::memcmp(data, "CSTM", 4u) != 0) {
        return false;
    }
    const uint16_t bom = rd_u16_le(data + 0x04u);
    const uint16_t hdr_sz = rd_u16_le(data + 0x06u);
    const uint32_t file_sz = rd_u32_le(data + 0x0Cu);
    const uint16_t blk_cnt = rd_u16_le(data + 0x10u);
    if (bom != 0xFEFFu || hdr_sz < 0x40u || file_sz > size || blk_cnt == 0u || blk_cnt > 4u) {
        return false;
    }

    uint32_t info_off = 0, info_sz = 0;
    uint32_t data_blk_off = 0, data_blk_sz = 0;
    for (uint16_t i = 0; i < blk_cnt; ++i) {
        const size_t e = 0x14u + static_cast<size_t>(i) * 12u;
        if (e + 12u > hdr_sz) return false;
        const uint16_t id = rd_u16_le(data + e);
        const uint32_t off = rd_u32_le(data + e + 4u);
        const uint32_t sz = rd_u32_le(data + e + 8u);
        if (off > size || sz > size - off) return false;
        if (id == 0x4000u) { info_off = off; info_sz = sz; }
        else if (id == 0x4002u) { data_blk_off = off; data_blk_sz = sz; }
    }
    if (info_off == 0u || info_sz < 0x20u || data_blk_off == 0u || data_blk_sz < 0x20u) {
        return false;
    }
    if (std::memcmp(data + info_off, "INFO", 4u) != 0 ||
        std::memcmp(data + data_blk_off, "DATA", 4u) != 0) {
        return false;
    }

    const size_t si_base = static_cast<size_t>(info_off) + 8u;
    if (si_base > size || size - si_base < 0x18u) return false;
    const uint32_t si_rel = rd_u32_le(data + si_base + 4u);
    const uint32_t ch_rel = rd_u32_le(data + si_base + 0x14u);
    if (si_rel > size - si_base || ch_rel > size - si_base) return false;
    const size_t si = si_base + static_cast<size_t>(si_rel);
    if (size - si < 0x28u) return false;

    out.encoding = data[si + 0u];
    out.looped = (data[si + 1u] != 0u);
    out.channel_count = data[si + 2u];
    if (out.encoding != 2u || out.channel_count == 0u || out.channel_count > kMaxChannels) {
        return false;
    }

    out.sample_rate            = rd_u32_le(data + si + 0x04u);
    out.loop_start             = rd_u32_le(data + si + 0x08u);
    out.loop_end               = rd_u32_le(data + si + 0x0Cu);
    out.block_count            = rd_u32_le(data + si + 0x10u);
    out.block_size             = rd_u32_le(data + si + 0x14u);
    out.block_samples          = rd_u32_le(data + si + 0x18u);
    out.last_block_size        = rd_u32_le(data + si + 0x1Cu);
    out.last_block_samples     = rd_u32_le(data + si + 0x20u);
    out.last_block_padded_size = rd_u32_le(data + si + 0x24u);
    if (out.sample_rate == 0u || out.block_count == 0u) return false;

    // ChannelInfoTable -> DSP-ADPCM coefficients per channel.
    const size_t ci_tab = si_base + static_cast<size_t>(ch_rel);
    if (ci_tab + 4u > size) return false;
    const uint32_t ch_tab_cnt = rd_u32_le(data + ci_tab);
    if (ch_tab_cnt < out.channel_count) return false;

    for (uint32_t c = 0; c < out.channel_count; ++c) {
        const size_t cref = ci_tab + 4u + static_cast<size_t>(c) * 8u;
        if (cref < ci_tab || cref > size || size - cref < 8u) return false;
        const uint32_t c_rel = rd_u32_le(data + cref + 4u);
        if (c_rel > size - ci_tab) return false;
        const size_t co = ci_tab + static_cast<size_t>(c_rel);
        if (size - co < 8u) return false;
        const uint32_t d_rel = rd_u32_le(data + co + 4u);
        if (d_rel > size - co) return false;
        const size_t dsp = co + static_cast<size_t>(d_rel);
        if (size - dsp < 0x28u) return false;
        for (int k = 0; k < 16; ++k) {
            out.ch[c].coefs[k] = rd_i16_le(data + dsp + static_cast<size_t>(k) * 2u);
        }
        out.ch[c].yn1 = rd_i16_le(data + dsp + 0x22u);
        out.ch[c].yn2 = rd_i16_le(data + dsp + 0x24u);
    }

    out.data_offset = data_blk_off + 0x20u;
    out.data_size = data_blk_sz - 0x20u;
    out.valid = true;
    return true;
}

// Decode up to max_frames_per_ch interleaved signed 16-bit PCM samples from DSP-ADPCM BCSTM.
// Returns the number of decoded frames per channel.
inline uint32_t decode_bcstm_dsp_adpcm(const uint8_t* data, size_t size,
                                       const BcstmInfo& info,
                                       int16_t* out_pcm, uint32_t max_frames_per_ch) {
    if (!data || !info.valid || !out_pcm || max_frames_per_ch == 0u) return 0u;
    if (info.data_offset > size || info.data_size > size - info.data_offset) return 0u;

    int16_t yn1[kMaxChannels]{};
    int16_t yn2[kMaxChannels]{};
    for (uint32_t c = 0; c < info.channel_count; ++c) {
        yn1[c] = info.ch[c].yn1;
        yn2[c] = info.ch[c].yn2;
    }

    uint32_t out_frame = 0u;
    size_t blk_off = info.data_offset;
    for (uint32_t b = 0; b < info.block_count && out_frame < max_frames_per_ch; ++b) {
        const bool is_last = (b + 1u == info.block_count);
        const uint32_t blk_ch_bytes = is_last ? info.last_block_size : info.block_size;
        const uint32_t blk_ch_pad   = is_last ? info.last_block_padded_size : info.block_size;
        const uint32_t blk_samples  = is_last ? info.last_block_samples : info.block_samples;
        if (blk_ch_pad == 0u) break;

        uint32_t sample_in_blk = 0u;
        size_t adpcm_off = 0u;
        while (sample_in_blk < blk_samples && out_frame < max_frames_per_ch && adpcm_off + 8u <= blk_ch_bytes) {
            const uint32_t take = (blk_samples - sample_in_blk < 14u)
                ? (blk_samples - sample_in_blk) : 14u;
            const uint32_t frame_take = (max_frames_per_ch - out_frame < take)
                ? (max_frames_per_ch - out_frame) : take;

            for (uint32_t c = 0; c < info.channel_count; ++c) {
                const size_t fpos = blk_off + static_cast<size_t>(c) * blk_ch_pad + adpcm_off;
                if (fpos + 8u > size) return out_frame;

                const uint8_t hdr = data[fpos];
                const int32_t scale = 1 << (hdr & 0x0Fu);
                const uint32_t pred = (hdr >> 4) & 0x07u;
                const int32_t coef1 = info.ch[c].coefs[pred * 2u + 0u];
                const int32_t coef2 = info.ch[c].coefs[pred * 2u + 1u];

                for (uint32_t s = 0; s < frame_take; ++s) {
                    const uint8_t byte = data[fpos + 1u + (s >> 1)];
                    int32_t nib = ((s & 1u) == 0u) ? ((byte >> 4) & 0x0F) : (byte & 0x0F);
                    if (nib >= 8) nib -= 16;
                    const int32_t sample = clamp_i16(
                        (((nib * scale) << 11) + 1024 + coef1 * yn1[c] + coef2 * yn2[c]) >> 11);
                    yn2[c] = yn1[c];
                    yn1[c] = static_cast<int16_t>(sample);
                    out_pcm[static_cast<size_t>(out_frame + s) * info.channel_count + c] =
                        static_cast<int16_t>(sample);
                }
            }
            sample_in_blk += take;
            out_frame += frame_take;
            adpcm_off += 8u;
        }
        blk_off += static_cast<size_t>(info.channel_count) * blk_ch_pad;
    }
    return out_frame;
}

// ============================================================================
// Nintendo 3DS BCWAV (CWAV) DSP-ADPCM parser & decoder (8,038 SFX/voice clips)
// ============================================================================

struct BcwavInfo {
    bool     valid = false;
    uint32_t encoding = 0; // 2 = DSP-ADPCM
    bool     looped = false;
    uint32_t sample_rate = 0;
    uint32_t loop_start = 0;
    uint32_t loop_end = 0;
    uint32_t channel_count = 0;
    uint32_t data_base = 0; // DATA + 8
    uint32_t data_end = 0;  // DATA + data_blk_sz
    uint32_t ch_sample_off[kMaxChannels]{}; // relative to data_base
    DspAdpcmChannel ch[kMaxChannels]{};
};

inline bool parse_bcwav(const uint8_t* data, size_t size, BcwavInfo& out) {
    std::memset(&out, 0, sizeof(out));
    if (!data || size < 0x40u || std::memcmp(data, "CWAV", 4u) != 0) return false;

    const uint16_t bom = rd_u16_le(data + 0x04u);
    const uint16_t hdr_sz = rd_u16_le(data + 0x06u);
    const uint32_t file_sz = rd_u32_le(data + 0x0Cu);
    const uint16_t blk_cnt = rd_u16_le(data + 0x10u);
    if (bom != 0xFEFFu || hdr_sz < 0x40u || file_sz > size || blk_cnt == 0u || blk_cnt > 4u) {
        return false;
    }

    uint32_t info_off = 0, info_sz = 0;
    uint32_t data_off = 0, data_sz = 0;
    for (uint16_t i = 0; i < blk_cnt; ++i) {
        const size_t e = 0x14u + static_cast<size_t>(i) * 12u;
        if (e + 12u > hdr_sz) return false;
        const uint16_t id = rd_u16_le(data + e);
        const uint32_t off = rd_u32_le(data + e + 4u);
        const uint32_t sz = rd_u32_le(data + e + 8u);
        if (off > size || sz > size - off) return false;
        if (id == 0x7000u) { info_off = off; info_sz = sz; }
        else if (id == 0x7001u) { data_off = off; data_sz = sz; }
    }
    if (info_off == 0u || info_sz < 0x20u || data_off == 0u || data_sz < 0x0Cu) return false;
    if (std::memcmp(data + info_off, "INFO", 4u) != 0 ||
        std::memcmp(data + data_off, "DATA", 4u) != 0) {
        return false;
    }

    out.encoding = data[info_off + 0x08u];
    out.looped = (data[info_off + 0x09u] != 0u);
    out.sample_rate = rd_u32_le(data + info_off + 0x0Cu);
    out.loop_start = rd_u32_le(data + info_off + 0x10u);
    out.loop_end = rd_u32_le(data + info_off + 0x14u);
    out.channel_count = rd_u32_le(data + info_off + 0x1Cu);
    if (out.encoding != 2u || out.sample_rate == 0u ||
        out.channel_count == 0u || out.channel_count > kMaxChannels) {
        return false;
    }

    const size_t ch_base = static_cast<size_t>(info_off) + 0x1Cu;
    out.data_base = data_off + 8u;
    out.data_end = data_off + data_sz;

    for (uint32_t c = 0; c < out.channel_count; ++c) {
        const size_t ref = ch_base + 4u + static_cast<size_t>(c) * 8u;
        if (ref > size || size - ref < 8u) return false;
        const uint32_t c_rel = rd_u32_le(data + ref + 4u);
        if (c_rel > size - ch_base) return false;
        const size_t co = ch_base + static_cast<size_t>(c_rel);
        if (size - co < 16u) return false;

        const uint32_t samp_rel = rd_u32_le(data + co + 4u);
        const uint32_t dsp_rel  = rd_u32_le(data + co + 12u);
        if (samp_rel > out.data_end - out.data_base) return false;
        if (dsp_rel > size - co) return false;
        const size_t dsp = co + static_cast<size_t>(dsp_rel);
        if (size - dsp < 0x28u) return false;

        out.ch_sample_off[c] = samp_rel;
        for (int k = 0; k < 16; ++k) {
            out.ch[c].coefs[k] = rd_i16_le(data + dsp + static_cast<size_t>(k) * 2u);
        }
        out.ch[c].yn1 = rd_i16_le(data + dsp + 0x22u);
        out.ch[c].yn2 = rd_i16_le(data + dsp + 0x24u);
    }

    out.valid = true;
    return true;
}

inline uint32_t decode_bcwav_to_pcm16(const uint8_t* data, size_t size,
                                      const BcwavInfo& info,
                                      int16_t* out_pcm, uint32_t max_frames_per_ch) {
    if (!data || !info.valid || !out_pcm || max_frames_per_ch == 0u) return 0u;
    if (info.data_end > size || info.data_base > info.data_end) return 0u;

    const uint32_t target = (info.loop_end > 0u && info.loop_end < max_frames_per_ch)
        ? info.loop_end : max_frames_per_ch;

    uint32_t min_decoded = target;
    for (uint32_t c = 0; c < info.channel_count; ++c) {
        int16_t yn1 = info.ch[c].yn1;
        int16_t yn2 = info.ch[c].yn2;
        size_t fpos = static_cast<size_t>(info.data_base) + info.ch_sample_off[c];
        uint32_t out_frame = 0u;

        while (out_frame < target && fpos + 8u <= info.data_end) {
            const uint8_t hdr = data[fpos];
            const int32_t scale = 1 << (hdr & 0x0Fu);
            const uint32_t pred = (hdr >> 4) & 0x07u;
            const int32_t coef1 = info.ch[c].coefs[pred * 2u + 0u];
            const int32_t coef2 = info.ch[c].coefs[pred * 2u + 1u];

            const uint32_t take = (target - out_frame < 14u) ? (target - out_frame) : 14u;
            for (uint32_t s = 0; s < take; ++s) {
                const uint8_t byte = data[fpos + 1u + (s >> 1)];
                int32_t nib = ((s & 1u) == 0u) ? ((byte >> 4) & 0x0F) : (byte & 0x0F);
                if (nib >= 8) nib -= 16;
                const int32_t sample = clamp_i16(
                    (((nib * scale) << 11) + 1024 + coef1 * yn1 + coef2 * yn2) >> 11);
                yn2 = yn1;
                yn1 = static_cast<int16_t>(sample);
                out_pcm[static_cast<size_t>(out_frame + s) * info.channel_count + c] =
                    static_cast<int16_t>(sample);
            }
            out_frame += take;
            fpos += 8u;
        }
        if (out_frame < min_decoded) min_decoded = out_frame;
    }
    return min_decoded;
}

inline bool write_wav_pcm16(const char* path, const int16_t* pcm,
                            uint32_t frames_per_ch, uint32_t channels,
                            uint32_t sample_rate) {
    if (!path || !pcm || frames_per_ch == 0u || channels == 0u || sample_rate == 0u) return false;
    FILE* fp = std::fopen(path, "wb");
    if (!fp) return false;
    const uint32_t data_bytes = frames_per_ch * channels * 2u;
    const uint32_t riff_size = 36u + data_bytes;
    const uint32_t byte_rate = sample_rate * channels * 2u;
    const uint16_t block_align = static_cast<uint16_t>(channels * 2u);
    const uint16_t audio_fmt = 1u, bits = 16u, ch16 = static_cast<uint16_t>(channels);
    const uint32_t fmt_sz = 16u;
    std::fwrite("RIFF", 1, 4, fp);
    std::fwrite(&riff_size, 4, 1, fp);
    std::fwrite("WAVEfmt ", 1, 8, fp);
    std::fwrite(&fmt_sz, 4, 1, fp);
    std::fwrite(&audio_fmt, 2, 1, fp);
    std::fwrite(&ch16, 2, 1, fp);
    std::fwrite(&sample_rate, 4, 1, fp);
    std::fwrite(&byte_rate, 4, 1, fp);
    std::fwrite(&block_align, 2, 1, fp);
    std::fwrite(&bits, 2, 1, fp);
    std::fwrite("data", 1, 4, fp);
    std::fwrite(&data_bytes, 4, 1, fp);
    std::fwrite(pcm, 2, static_cast<size_t>(frames_per_ch) * channels, fp);
    std::fclose(fp);
    return true;
}

} // namespace smt4::audio

#endif // SMT4_PC_HOST_BCSTM_DECODER_H
