#include "dsp_stream.h"

#include <cmath>
#include <cstdio>
#include <vector>

static smt4::dsp::DspStream g_stream;

static bool read_file(const char* path, std::vector<uint8_t>& out) {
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
    const size_t got = std::fread(out.data(), 1, static_cast<size_t>(sz), fp);
    std::fclose(fp);
    return got == static_cast<size_t>(sz);
}

int main() {
    // 1. Negative controls: uninitialized pump & truncated BCSTM load.
    int16_t chunk[512 * 2]{};
    g_stream.reset();
    if (g_stream.pump(chunk, 512) != 0u) {
        std::fprintf(stderr, "FAIL: uninitialized stream pumped non-zero frames\n");
        return 1;
    }
    const uint8_t bad[32] = {'C', 'S', 'T', 'M'};
    if (g_stream.load_bcstm(bad, sizeof(bad))) {
        std::fprintf(stderr, "FAIL: truncated BCSTM unexpectedly loaded\n");
        return 1;
    }

    // 2. Load real SMT4 stream.
    const char* path = "extracted/romfs/snd/stream/STRM_EVT036.bcstm";
    std::vector<uint8_t> raw;
    if (!read_file(path, raw)) {
        std::fprintf(stderr, "FAIL: missing %s\n", path);
        return 1;
    }
    if (!g_stream.load_bcstm(raw.data(), raw.size(), /*force_loop=*/true)) {
        std::fprintf(stderr, "FAIL: load_bcstm failed on %s\n", path);
        return 1;
    }

    // 3. Pump 32 x 512 = 16,384 continuous stereo frames (> 1 full loop of 8,973 frames).
    static constexpr size_t kChunks = 32u;
    static constexpr size_t kChunkFrames = 512u;
    size_t total_frames = 0u;
    int32_t peak_full = 0;
    double sum_sq = 0.0;
    for (size_t i = 0; i < kChunks; ++i) {
        const size_t n = g_stream.pump(chunk, kChunkFrames);
        if (n != kChunkFrames) {
            std::fprintf(stderr, "FAIL: short pump at chunk %zu (%zu)\n", i, n);
            return 1;
        }
        total_frames += n;
        for (size_t s = 0; s < kChunkFrames * 2u; ++s) {
            const int32_t v = chunk[s];
            const int32_t a = v < 0 ? -v : v;
            if (a > peak_full) peak_full = a;
            sum_sq += static_cast<double>(v) * static_cast<double>(v);
        }
    }
    const double rms = std::sqrt(sum_sq / static_cast<double>(total_frames * 2u));
    const uint32_t observed_wraps = g_stream.loop_wraps;
    if (observed_wraps < 1u || peak_full < 1000 || rms < 500.0) {
        std::fprintf(stderr, "FAIL: unexpected stream stats wraps=%u peak=%d rms=%.1f\n",
                     observed_wraps, peak_full, rms);
        return 1;
    }

    // 4. Continuity check: first sample after wrap equals sample at loop_start.
    g_stream.rewind();
    int16_t ref_buf[512 * 2]{};
    g_stream.pump(ref_buf, 512);
    const uint32_t want_cursor = g_stream.decoded_frames - 1u;
    g_stream.cursor = want_cursor;
    int16_t wrap_buf[4]{};
    g_stream.pump(wrap_buf, 2);
    if (wrap_buf[2] != ref_buf[0] || wrap_buf[3] != ref_buf[1]) {
        std::fprintf(stderr, "FAIL: loop wraparound discontinuity\n");
        return 1;
    }

    // 5. Volume scaling (0.5f halves peak, 0.0f silences) & mute control.
    g_stream.rewind();
    g_stream.set_volume(0.5f);
    int32_t peak_half = 0;
    for (size_t i = 0; i < kChunks; ++i) {
        g_stream.pump(chunk, kChunkFrames);
        for (size_t s = 0; s < kChunkFrames * 2u; ++s) {
            const int32_t a = chunk[s] < 0 ? -chunk[s] : chunk[s];
            if (a > peak_half) peak_half = a;
        }
    }
    const int32_t expected_half = peak_full / 2;
    if (std::abs(peak_half - expected_half) > 1) {
        std::fprintf(stderr, "FAIL: 0.5x volume peak=%d expected~%d\n", peak_half, expected_half);
        return 1;
    }

    g_stream.rewind();
    g_stream.set_volume(0.0f);
    g_stream.pump(chunk, kChunkFrames);
    for (size_t s = 0; s < kChunkFrames * 2u; ++s) {
        if (chunk[s] != 0) {
            std::fprintf(stderr, "FAIL: 0.0x volume non-zero sample\n");
            return 1;
        }
    }

    g_stream.rewind();
    g_stream.set_volume(1.0f);
    g_stream.set_muted(true);
    g_stream.pump(chunk, kChunkFrames);
    for (size_t s = 0; s < kChunkFrames * 2u; ++s) {
        if (chunk[s] != 0) {
            std::fprintf(stderr, "FAIL: muted stream non-zero sample\n");
            return 1;
        }
    }

    std::printf(
        "PASS: dsp_stream sr=%u ch=%u decoded=%u pumped=%zu wraps=%u peak=%d rms=%.1f "
        "half_peak=%d mute=OK neg=2/2\n",
        g_stream.sample_rate, g_stream.channels, g_stream.decoded_frames,
        total_frames, observed_wraps, peak_full, rms, peak_half);
    return 0;
}
