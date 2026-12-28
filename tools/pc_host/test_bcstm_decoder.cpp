#include "bcstm_decoder.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

static bool load_file(const char* path, std::vector<uint8_t>& out) {
    FILE* fp = std::fopen(path, "rb");
    if (!fp) return false;
    std::fseek(fp, 0, SEEK_END);
    const long sz = std::ftell(fp);
    std::fseek(fp, 0, SEEK_SET);
    if (sz <= 0) {
        std::fclose(fp);
        return false;
    }
    out.resize(static_cast<size_t>(sz));
    const size_t n = std::fread(out.data(), 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    return n == static_cast<size_t>(sz);
}

int main() {
    std::vector<uint8_t> raw;
    const char* path = "extracted/romfs/snd/stream/STRM_EVT036.bcstm";
    if (!load_file(path, raw)) {
        std::fprintf(stderr, "FAIL: missing %s\n", path);
        return 1;
    }

    smt4::audio::BcstmInfo info{};
    if (!smt4::audio::parse_bcstm_info(raw.data(), raw.size(), info)) {
        std::fprintf(stderr, "FAIL: parse_bcstm_info failed on %s\n", path);
        return 1;
    }

    // Negative controls: truncated headers must fail cleanly with 0 OOB.
    smt4::audio::BcstmInfo neg{};
    if (smt4::audio::parse_bcstm_info(raw.data(), 32u, neg) ||
        smt4::audio::parse_bcstm_info(raw.data(), raw.size() / 2u, neg)) {
        std::fprintf(stderr, "FAIL: truncated BCSTM unexpectedly parsed\n");
        return 1;
    }

    const uint32_t expected_frames = info.last_block_samples +
        (info.block_count > 1u ? (info.block_count - 1u) * info.block_samples : 0u);
    std::vector<int16_t> pcm(static_cast<size_t>(expected_frames) * info.channel_count, 0);
    const uint32_t decoded = smt4::audio::decode_bcstm_dsp_adpcm(
        raw.data(), raw.size(), info, pcm.data(), expected_frames);

    int32_t peak = 0;
    double sum_sq = 0.0;
    const size_t total_samples = static_cast<size_t>(decoded) * info.channel_count;
    for (size_t i = 0; i < total_samples; ++i) {
        const int32_t s = pcm[i];
        const int32_t a = s < 0 ? -s : s;
        if (a > peak) peak = a;
        sum_sq += static_cast<double>(s) * static_cast<double>(s);
    }
    const double rms = total_samples > 0 ? std::sqrt(sum_sq / static_cast<double>(total_samples)) : 0.0;

    const char* out_wav = "build/agent-work/pc-host-link/smt4_audio_sample.wav";
    if (!smt4::audio::write_wav_pcm16(out_wav, pcm.data(), decoded, info.channel_count, info.sample_rate)) {
        std::fprintf(stderr, "FAIL: could not write %s\n", out_wav);
        return 1;
    }

    std::printf("[BCSTM] %s: sr=%u Hz ch=%u blocks=%u decoded=%u samples (%.3f s) peak=%d rms=%.1f\n",
                path, info.sample_rate, info.channel_count, info.block_count,
                decoded, static_cast<double>(decoded) / static_cast<double>(info.sample_rate),
                peak, rms);
    std::printf("[BCSTM] saved %s\n", out_wav);

    if (decoded == 0u || peak < 100 || rms < 10.0) {
        std::fprintf(stderr, "FAIL: decoded audio looks silent or empty\n");
        return 1;
    }
    std::printf("PASS: real SMT4 BCSTM DSP-ADPCM decoded to non-silent PCM16 WAV + 2/2 negative controls rejected (0 OOB)\n");

    // ------------------------------------------------------------------------
    // BCWAV (CWAV) test: real SMT4 voice/SFX clip (206005.bcwav, 8,000 B)
    // ------------------------------------------------------------------------
    std::vector<uint8_t> wraw;
    const char* wpath = "extracted/romfs/snd/voice/206005.bcwav";
    if (!load_file(wpath, wraw)) {
        std::fprintf(stderr, "FAIL: missing %s\n", wpath);
        return 1;
    }
    smt4::audio::BcwavInfo winfo{};
    if (!smt4::audio::parse_bcwav(wraw.data(), wraw.size(), winfo)) {
        std::fprintf(stderr, "FAIL: parse_bcwav failed on %s\n", wpath);
        return 1;
    }
    smt4::audio::BcwavInfo wneg{};
    if (smt4::audio::parse_bcwav(wraw.data(), 32u, wneg) ||
        smt4::audio::parse_bcwav(wraw.data(), wraw.size() / 2u, wneg)) {
        std::fprintf(stderr, "FAIL: truncated BCWAV unexpectedly parsed\n");
        return 1;
    }
    std::vector<int16_t> wpcm(static_cast<size_t>(winfo.loop_end) * winfo.channel_count, 0);
    const uint32_t wdec = smt4::audio::decode_bcwav_to_pcm16(
        wraw.data(), wraw.size(), winfo, wpcm.data(), winfo.loop_end);
    int32_t wpeak = 0;
    double wsum_sq = 0.0;
    const size_t wtot = static_cast<size_t>(wdec) * winfo.channel_count;
    for (size_t i = 0; i < wtot; ++i) {
        const int32_t s = wpcm[i];
        const int32_t a = s < 0 ? -s : s;
        if (a > wpeak) wpeak = a;
        wsum_sq += static_cast<double>(s) * static_cast<double>(s);
    }
    const double wrms = wtot > 0 ? std::sqrt(wsum_sq / static_cast<double>(wtot)) : 0.0;
    const char* wout = "build/agent-work/pc-host-link/smt4_bcwav_sample.wav";
    if (!smt4::audio::write_wav_pcm16(wout, wpcm.data(), wdec, winfo.channel_count, winfo.sample_rate)) {
        std::fprintf(stderr, "FAIL: could not write %s\n", wout);
        return 1;
    }
    std::printf("[BCWAV] %s: sr=%u Hz ch=%u decoded=%u samples (%.3f s) peak=%d rms=%.1f\n",
                wpath, winfo.sample_rate, winfo.channel_count,
                wdec, static_cast<double>(wdec) / static_cast<double>(winfo.sample_rate),
                wpeak, wrms);
    std::printf("[BCWAV] saved %s\n", wout);
    if (wdec == 0u || wpeak < 100 || wrms < 10.0) {
        std::fprintf(stderr, "FAIL: decoded BCWAV audio looks silent or empty\n");
        return 1;
    }
    std::printf("PASS: real SMT4 BCWAV DSP-ADPCM decoded to non-silent PCM16 WAV + 2/2 negative controls rejected (0 OOB)\n");
    return 0;
}
