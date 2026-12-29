#ifndef SMT4_PC_HOST_DSP_STREAM_H
#define SMT4_PC_HOST_DSP_STREAM_H

// Zero-heap, pure C++17 continuous audio mixer & streamer for 3DS dsp::DSP
// emulation wrapping smt4::audio::bcstm_decoder.h.

#include "bcstm_decoder.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#endif

namespace smt4::dsp {

struct DspStream {
    static constexpr size_t kMaxDecodedFrames = 32768u;

    bool     loaded = false;
    bool     playing = false;
    bool     muted = false;
    bool     loop_enabled = true;
    uint32_t sample_rate = 0;
    uint32_t channels = 0;
    uint32_t decoded_frames = 0;
    uint32_t loop_start = 0;
    uint32_t loop_end = 0;
    uint32_t cursor = 0;
    uint32_t loop_wraps = 0;
    float    volume = 1.0f;

    int16_t  pcm[kMaxDecodedFrames * smt4::audio::kMaxChannels]{};

    void reset() {
        loaded = false;
        playing = false;
        muted = false;
        loop_enabled = true;
        sample_rate = 0;
        channels = 0;
        decoded_frames = 0;
        loop_start = 0;
        loop_end = 0;
        cursor = 0;
        loop_wraps = 0;
        volume = 1.0f;
    }

    bool load_bcstm(const uint8_t* data, size_t size, bool force_loop = true) {
        reset();
        if (!data || size < 0x40u) {
            return false;
        }
        smt4::audio::BcstmInfo info{};
        if (!smt4::audio::parse_bcstm_info(data, size, info)) {
            return false;
        }
        const uint32_t total_frames = info.last_block_samples +
            (info.block_count > 1u ? (info.block_count - 1u) * info.block_samples : 0u);
        const uint32_t cap = static_cast<uint32_t>(kMaxDecodedFrames);
        const uint32_t to_decode = (total_frames > 0u && total_frames < cap) ? total_frames : cap;
        if (to_decode == 0u) {
            return false;
        }
        const uint32_t got = smt4::audio::decode_bcstm_dsp_adpcm(data, size, info, pcm, to_decode);
        if (got == 0u) {
            return false;
        }
        sample_rate = info.sample_rate;
        channels = info.channel_count;
        decoded_frames = got;
        loop_enabled = info.looped || force_loop;
        loop_start = (info.loop_start < got) ? info.loop_start : 0u;
        loop_end = (info.loop_end > loop_start && info.loop_end <= got) ? info.loop_end : got;
        cursor = 0u;
        loop_wraps = 0u;
        loaded = true;
        playing = true;
        return true;
    }

    void set_volume(float v) {
        if (v < 0.0f) v = 0.0f;
        if (v > 2.0f) v = 2.0f;
        volume = v;
    }

    void set_muted(bool m) { muted = m; }
    void rewind() { cursor = 0u; loop_wraps = 0u; }

    // Outputs `frames` interleaved stereo (L,R) int16_t samples.
    // Returns the number of frames rendered (equals `frames` on valid stream).
    size_t pump(int16_t* out_stereo, size_t frames) {
        if (!out_stereo || frames == 0u) {
            return 0u;
        }
        if (!loaded || !playing || decoded_frames == 0u) {
            std::memset(out_stereo, 0, frames * 2u * sizeof(int16_t));
            return 0u;
        }
        const float gain = muted ? 0.0f : volume;
        size_t written = 0u;
        while (written < frames) {
            if (cursor >= loop_end) {
                if (loop_enabled && loop_end > loop_start) {
                    cursor = loop_start;
                    ++loop_wraps;
                } else {
                    playing = false;
                    std::memset(out_stereo + written * 2u, 0, (frames - written) * 2u * sizeof(int16_t));
                    break;
                }
            }
            const int32_t raw_l = pcm[static_cast<size_t>(cursor) * channels];
            const int32_t raw_r = (channels >= 2u)
                ? pcm[static_cast<size_t>(cursor) * channels + 1u]
                : raw_l;
            const int16_t l = smt4::audio::clamp_i16(static_cast<int32_t>(static_cast<float>(raw_l) * gain));
            const int16_t r = smt4::audio::clamp_i16(static_cast<int32_t>(static_cast<float>(raw_r) * gain));
            out_stereo[written * 2u + 0u] = l;
            out_stereo[written * 2u + 1u] = r;
            ++cursor;
            ++written;
        }
        return written;
    }
};

#ifdef _WIN32
// Optional double-buffered WinMM waveOut wrapper (runtime-loaded via winmm.dll).
class WinmmDspStreamer {
public:
    static constexpr size_t kBufferFrames = 512u;
    static constexpr size_t kNumBuffers = 2u;

    WinmmDspStreamer() = default;
    ~WinmmDspStreamer() { shutdown(); }

    WinmmDspStreamer(const WinmmDspStreamer&) = delete;
    WinmmDspStreamer& operator=(const WinmmDspStreamer&) = delete;

    bool init(uint32_t sample_rate) {
        shutdown();
        if (sample_rate == 0u) return false;
        hmod_ = LoadLibraryA("winmm.dll");
        if (!hmod_) return false;
        p_open_    = reinterpret_cast<FnOpen>(reinterpret_cast<void*>(GetProcAddress(hmod_, "waveOutOpen")));
        p_close_   = reinterpret_cast<FnClose>(reinterpret_cast<void*>(GetProcAddress(hmod_, "waveOutClose")));
        p_prep_    = reinterpret_cast<FnPrep>(reinterpret_cast<void*>(GetProcAddress(hmod_, "waveOutPrepareHeader")));
        p_unprep_  = reinterpret_cast<FnUnprep>(reinterpret_cast<void*>(GetProcAddress(hmod_, "waveOutUnprepareHeader")));
        p_write_   = reinterpret_cast<FnWrite>(reinterpret_cast<void*>(GetProcAddress(hmod_, "waveOutWrite")));
        p_reset_   = reinterpret_cast<FnReset>(reinterpret_cast<void*>(GetProcAddress(hmod_, "waveOutReset")));
        if (!p_open_ || !p_close_ || !p_prep_ || !p_unprep_ || !p_write_ || !p_reset_) {
            shutdown();
            return false;
        }
        WAVEFORMATEX wf{};
        wf.wFormatTag = WAVE_FORMAT_PCM;
        wf.nChannels = 2;
        wf.nSamplesPerSec = sample_rate;
        wf.wBitsPerSample = 16;
        wf.nBlockAlign = 4;
        wf.nAvgBytesPerSec = sample_rate * 4u;
        if (p_open_(&hwo_, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
            shutdown();
            return false;
        }
        for (size_t i = 0; i < kNumBuffers; ++i) {
            std::memset(&hdr_[i], 0, sizeof(WAVEHDR));
            hdr_[i].lpData = reinterpret_cast<LPSTR>(buf_[i]);
            hdr_[i].dwBufferLength = static_cast<DWORD>(kBufferFrames * 2u * sizeof(int16_t));
            if (p_prep_(hwo_, &hdr_[i], sizeof(WAVEHDR)) != MMSYSERR_NOERROR) {
                shutdown();
                return false;
            }
            hdr_[i].dwFlags |= WHDR_DONE;
        }
        active_ = true;
        return true;
    }

    size_t service(DspStream& stream) {
        if (!active_ || !hwo_) return 0u;
        size_t submitted = 0u;
        for (size_t i = 0; i < kNumBuffers; ++i) {
            if ((hdr_[i].dwFlags & WHDR_DONE) != 0u) {
                stream.pump(buf_[i], kBufferFrames);
                hdr_[i].dwFlags &= ~WHDR_DONE;
                if (p_write_(hwo_, &hdr_[i], sizeof(WAVEHDR)) == MMSYSERR_NOERROR) {
                    submitted += kBufferFrames;
                }
            }
        }
        return submitted;
    }

    void shutdown() {
        if (hwo_ && p_reset_ && p_unprep_ && p_close_) {
            p_reset_(hwo_);
            for (size_t i = 0; i < kNumBuffers; ++i) {
                if ((hdr_[i].dwFlags & WHDR_PREPARED) != 0u) {
                    p_unprep_(hwo_, &hdr_[i], sizeof(WAVEHDR));
                }
            }
            p_close_(hwo_);
        }
        hwo_ = nullptr;
        active_ = false;
        if (hmod_) {
            FreeLibrary(hmod_);
            hmod_ = nullptr;
        }
        p_open_ = nullptr;
        p_close_ = nullptr;
        p_prep_ = nullptr;
        p_unprep_ = nullptr;
        p_write_ = nullptr;
        p_reset_ = nullptr;
    }

    bool is_active() const { return active_; }

private:
    using FnOpen   = MMRESULT(WINAPI*)(LPHWAVEOUT, UINT, LPCWAVEFORMATEX, DWORD_PTR, DWORD_PTR, DWORD);
    using FnClose  = MMRESULT(WINAPI*)(HWAVEOUT);
    using FnPrep   = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
    using FnUnprep = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
    using FnWrite  = MMRESULT(WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
    using FnReset  = MMRESULT(WINAPI*)(HWAVEOUT);

    HMODULE  hmod_ = nullptr;
    HWAVEOUT hwo_ = nullptr;
    bool     active_ = false;
    FnOpen   p_open_ = nullptr;
    FnClose  p_close_ = nullptr;
    FnPrep   p_prep_ = nullptr;
    FnUnprep p_unprep_ = nullptr;
    FnWrite  p_write_ = nullptr;
    FnReset  p_reset_ = nullptr;
    WAVEHDR  hdr_[kNumBuffers]{};
    int16_t  buf_[kNumBuffers][kBufferFrames * 2u]{};
};
#endif

} // namespace smt4::dsp

#endif // SMT4_PC_HOST_DSP_STREAM_H
