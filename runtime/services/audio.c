// audren:u (audio renderer) and audout:u.
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#include <SDL3/SDL.h>

#include "../hle.h"
#include "../settings.h"
#include "../ipc.h"

// ------------------------------------------------------------------ audren: a CPU mixer modelled on
// Ryujinx's AudioRenderer (VoiceState / DataSourceHelper / StateUpdater, copies in notes/ryujinx_audio).
// Voices decode PCM16 / ADPCM wave buffers, resample to 48 kHz, and mix into their destination mix's
// buffers (or a splitter's destinations); sub mixes route into their destination; the final mix feeds the
// device sink (5.1), which goes to an SDL audio stream as the Speakers setting has it - folded to stereo, as it is, or
// spread over 7.1 (speaker_layout). Effects: aux, reverb, I3DL2 reverb, delay and biquad filter.
#define WB_COUNT 4
#define MIXBUF_MAX 24
#define HIST 4

typedef struct {
    uint64_t addr, size, ctx;
    uint32_t start, end, loop_start, loop_end;
    int32_t loop_count;
    uint8_t loop, eos, sent;  // sent = IsSendToAudioProcessor
} WaveBuf;

typedef struct {  // per channel resource, "VoiceUpdateState"
    uint8_t valid[WB_COUNT];
    uint32_t wb_index, consumed;
    uint64_t played;
    int32_t offset, loop_count;
    float fraction;
    int16_t hist[HIST];
    int16_t pred_scale, h0, h1;
    double bq[2][4];  // each voice filter's last two inputs and outputs (biquad_run)
    // depop: the last sample this channel left in each buffer of up to 4 mixes (a splitter's destinations)
    float last[4][MIXBUF_MAX];
    uint8_t last_mix[4], nlast;
} ChanState;

typedef struct {
    float mix[MIXBUF_MAX], prev[MIXBUF_MAX];
    uint8_t used;
} ChanRes;

typedef struct {
    uint8_t in_use, is_new, play_state;  // play_state: 0 started, 1 stopped, 2 stopping, 3 paused
    uint8_t fmt, chans, drop, played;    // played: mixed last frame (depop when it stops)
    uint32_t rate, wb_count, flush;
    float pitch, volume, prev_volume;
    int32_t mix_id;
    uint32_t splitter_id;
    uint32_t chan_ids[6];
    uint64_t ds_addr;
    uint16_t behaviour;
    uint8_t bq_on[2], bq_reset[2];
    uint8_t bq_was[2];  // the filter was applied last frame (switched on or off: faded over a frame, mix_voices)
    int16_t bq_q[2][5];  // the game's coefficients (Q14) and as they run (biquad_coefs) - the last enabled ones: a
    double bq[2][5];     // filter switched off fades out with them
    WaveBuf wb[WB_COUNT];
    uint32_t parts;  // buffers so far that weren't its last: from the 2nd on it's streamed (stream_watch)
} Voice;

typedef struct {
    uint8_t used;
    float volume;
    uint32_t bufs;
    int32_t dest;
    uint32_t dest_splitter;
    float vol[MIXBUF_MAX * MIXBUF_MAX];
    float *buf;  // bufs * sample_count
    float depop[MIXBUF_MAX];  // what stopped voices left in each buffer, decaying away
} Mix;

// Splitters: a voice or sub mix whose mix is unused (0x7FFFFFFF) and that names a splitter sends to each of the
// splitter's destinations instead, each a mix with 24 volumes of its own. A voice's channel c feeds destinations
// c, c + channels, c + 2 * channels...; a sub mix feeds destination k from its buffer k % buffers.
typedef struct {
    int32_t mix;
    uint8_t used, ramped;  // ramped: a voice mixed with these volumes this frame (prev catches up afterwards)
    float vol[MIXBUF_MAX], prev[MIXBUF_MAX];
} SplitDest;

typedef struct {
    uint32_t n, cap;
    uint32_t *dest;  // destination ids, in order
} Splitter;

typedef struct Effect Effect;

typedef struct {
    uint32_t sample_rate, sample_count, mix_buffers, submixes, voices, sinks, effects, perf_frames;
    uint32_t splitters, split_dests, revision;
    Splitter *spl;
    SplitDest *sdst;
    uint64_t elapsed_frames;
    uint32_t event_r, event_w;
    KEvent *event;
    uint32_t state;  // 0 started, 1 stopped
    pthread_mutex_t lock;
    Voice *voice;
    ChanRes *chres;
    ChanState *chst;
    Mix *mix;
    uint32_t nmix;
    uint8_t sink_used, sink_inputs, sink_input[6];
    Effect *fx;
    SDL_AudioStream *stream;
    int out_ch;  // the stream's channels: 2, 6 or 8 (out_channels)
    FILE *wav;
    int wav_ch;  // (the recording keeps the channels it started with)
    uint32_t wav_bytes;
    pthread_t thread;
    volatile bool quit;  // reboot (audio_reset)
} Renderer;

static float clampf(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

// Biquad filters (a voice's two and the biquad effect). The game's coefficients are Q14: numerator b0 b1 b2, then
// a1 a2 of y[n] = b0 x[n] + b1 x[n-1] + b2 x[n-2] + a1 y[n-1] + a2 y[n-2]. A root at z = -1 or +1 that the numerator
// and denominator share is divided out first: the game's "no filter" setting (16382 32764 16382 / -32764 -16380, a
// low-pass opened up to the Nyquist frequency) has a pole exactly at -1 that its zero cancels, and left in, that pole
// rings on undamped at 24 kHz once a change of coefficients has started it.
static void biquad_coefs(double *k, const int16_t *q) {
    double b0 = q[0] / 16384.0, b1 = q[1] / 16384.0, b2 = q[2] / 16384.0, a1 = q[3] / 16384.0, a2 = q[4] / 16384.0;
    for (int r = -1; r <= 1 && (q[2] || q[4]); r += 2)
        if (q[0] + r * q[1] + q[2] == 0 && 16384 - r * q[3] - q[4] == 0) {
            // numerator (z - r)(b0 z + b1 + r b0), denominator (z - r)(z - (a1 - r))
            k[0] = b0, k[1] = b1 + r * b0, k[2] = 0, k[3] = a1 - r, k[4] = 0;
            return;
        }
    k[0] = b0, k[1] = b1, k[2] = b2, k[3] = a1, k[4] = a2;
}

// One sample in direct form I: the state is the last two inputs and outputs (x1 x2 y1 y2), so new coefficients
// carry on from the sound itself. The game moves a voice's filters every few milliseconds and, coming out of water,
// swaps them outright; in transposed direct form II (before) the state belongs to the coefficients that made it, and
// swapped under it, it came out as a swing to several times full scale - the "sonic boom" on surfacing (issue #107).
static inline double biquad_run(const double *k, double *st, double in) {
    double o = in * k[0] + st[0] * k[1] + st[1] * k[2] + st[2] * k[3] + st[3] * k[4];
    st[1] = st[0], st[0] = in, st[3] = st[2], st[2] = o;
    return o;
}
static void biquad_flush(double *st) {  // (a filter left with silence: no denormals)
    for (int i = 0; i < 4; i++) if (fabs(st[i]) < 1e-20) st[i] = 0;
}

// One sample of DSP ADPCM at absolute sample index s (frames of 8 bytes: header + 14 nibbles).
static int16_t adpcm_next(const uint8_t *data, uint64_t size, uint32_t s, const int16_t *coefs, ChanState *cs) {
    uint32_t frame = s / 14, n = s % 14;
    uint64_t hdr = (uint64_t)frame * 8;
    if (hdr + 1 + n / 2 >= size) return 0;
    uint8_t ps = data[hdr];
    int scale = ps & 15, ci = (ps >> 4) & 7;
    uint8_t b = data[hdr + 1 + n / 2];
    int nib = (n & 1) ? (int8_t)(b << 4) >> 4 : (int8_t)b >> 4;
    int pred = coefs[ci * 2] * cs->h0 + coefs[ci * 2 + 1] * cs->h1;
    int v = ((nib * (2048 << scale)) + pred + 1024) >> 11;
    if (v > 32767) v = 32767;
    if (v < -32768) v = -32768;
    cs->h1 = cs->h0;
    cs->h0 = (int16_t)v;
    return (int16_t)v;
}

static void mark_end(ChanState *cs, WaveBuf *wb, uint32_t *idx) {
    cs->valid[*idx] = 0;
    *idx = (*idx + 1) % WB_COUNT;
    cs->loop_count = 0;
    cs->consumed++;
    if (wb->eos) cs->played = 0;
}

// Decode up to `need` samples of channel `ch` into out; returns how many were produced.
static int decode_voice(Voice *v, int ch, ChanState *cs, int16_t *out, int need) {
    int y = 0;
    uint32_t idx = cs->wb_index;
    const int16_t *coefs = (const int16_t *)(uintptr_t)v->ds_addr;
    while (y < need) {
        if (!cs->valid[idx]) break;  // starving
        WaveBuf *wb = &v->wb[idx];
        if (cs->offset == 0 && v->fmt == 6 && wb->ctx) {
            const int16_t *c = (const int16_t *)(uintptr_t)wb->ctx;
            cs->pred_scale = c[0]; cs->h0 = c[1]; cs->h1 = c[2];
        }
        uint32_t start = wb->start, end = wb->end;
        if (cs->loop_count > 0 && wb->loop_start && wb->loop_end && wb->loop_start <= wb->loop_end) {
            start = wb->loop_start;
            end = wb->loop_end;
        }
        int total = (int)end - (int)start, n = 0;
        int avail = total - cs->offset;
        if (avail < 0) avail = 0;
        int want = need - y < avail ? need - y : avail;
        const uint8_t *data = (const uint8_t *)(uintptr_t)wb->addr;
        if (data && wb->size) {
            if (v->fmt == 2) {  // PCM16 interleaved
                const int16_t *pcm = (const int16_t *)data;
                uint64_t nsamp = wb->size / 2 / v->chans;
                for (; n < want; n++) {
                    uint64_t s = (uint64_t)start + cs->offset + n;
                    if (s >= nsamp) break;
                    out[y + n] = pcm[s * v->chans + ch];
                }
            } else if (v->fmt == 6 && coefs) {
                for (; n < want; n++) out[y + n] = adpcm_next(data, wb->size, start + cs->offset + n, coefs, cs);
            } else if (v->fmt == 3) {  // PCM float
                const float *pcm = (const float *)data;
                uint64_t nsamp = wb->size / 4 / v->chans;
                for (; n < want; n++) {
                    uint64_t s = (uint64_t)start + cs->offset + n;
                    if (s >= nsamp) break;
                    out[y + n] = (int16_t)clampf(pcm[s * v->chans + ch] * 32767.f, -32768.f, 32767.f);
                }
            }
        }
        y += n;
        cs->offset += n;
        cs->played += n;
        if (cs->offset >= total || n == 0) {
            cs->offset = 0;
            if (wb->loop) {
                cs->loop_count++;
                if (wb->loop_count >= 0 && (n == 0 || cs->loop_count > wb->loop_count)) mark_end(cs, wb, &idx);
                if (n == 0) break;
                if (v->behaviour & 1) cs->played = 0;  // PlayedSampleCountResetWhenLooping
            } else {
                mark_end(cs, wb, &idx);
            }
        }
    }
    cs->wb_index = idx;
    return y;
}

// UpdateParametersForCommandGeneration: returns whether the voice should be played this frame.
static int voice_prepare(Renderer *r, Voice *v) {
    int nch = v->chans > 6 ? 6 : v->chans;
    if (v->is_new) {
        for (int c = 0; c < nch; c++) memset(&r->chst[v->chan_ids[c] % r->voices], 0, sizeof(ChanState));
        v->prev_volume = v->volume;
        v->bq_was[0] = v->bq_on[0], v->bq_was[1] = v->bq_on[1];  // (a voice starting filtered: no fade in)
        v->is_new = 0;
    }
    if (v->flush) {
        uint32_t wi = 0;
        for (uint32_t i = 0; i < v->flush; i++) {
            for (int c = 0; c < nch; c++) {
                ChanState *cs = &r->chst[v->chan_ids[c] % r->voices];
                if (i == 0) wi = cs->wb_index;
                cs->valid[(wi + i) % WB_COUNT] = 0;
                cs->wb_index = (cs->wb_index + 1) % WB_COUNT;
                cs->consumed++;
            }
            v->wb[(wi + i) % WB_COUNT].sent = 1;
        }
        v->flush = 0;
    }
    if (v->play_state == 0) {
        for (int i = 0; i < WB_COUNT; i++) {
            if (v->wb[i].sent) continue;
            for (int c = 0; c < nch; c++) r->chst[v->chan_ids[c] % r->voices].valid[i] = 1;
            v->wb[i].sent = 1;
        }
        ChanState *p = &r->chst[v->chan_ids[0] % r->voices];
        for (int i = 0; i < WB_COUNT; i++) if (p->valid[i]) return 1;
        return 0;
    }
    if (v->play_state == 2) {  // stopping: drop everything queued
        for (int i = 0; i < WB_COUNT; i++) {
            v->wb[i].sent = 1;
            for (int c = 0; c < nch; c++) {
                ChanState *cs = &r->chst[v->chan_ids[c] % r->voices];
                if (cs->valid[i]) { cs->wb_index = (cs->wb_index + 1) % WB_COUNT; cs->consumed++; }
                cs->valid[i] = 0;
            }
        }
        for (int c = 0; c < nch; c++) {
            ChanState *cs = &r->chst[v->chan_ids[c] % r->voices];
            cs->offset = 0; cs->played = 0; cs->fraction = 0; cs->loop_count = 0;
            memset(cs->hist, 0, sizeof cs->hist);
            cs->pred_scale = cs->h0 = cs->h1 = 0;
        }
        v->play_state = 1;
    }
    return 0;
}

static Mix *find_mix(Renderer *r, int32_t id) { return id >= 0 && (uint32_t)id < r->nmix && r->mix[id].used ? &r->mix[id] : NULL; }

// Destination k of splitter id (NULL past its end, or when unused / without a mix).
static SplitDest *split_dest(Renderer *r, uint32_t id, uint32_t k, Mix **m) {
    if (id >= r->splitters || k >= r->spl[id].n || r->spl[id].dest[k] >= r->split_dests) return NULL;
    SplitDest *d = &r->sdst[r->spl[id].dest[k]];
    *m = d->used && d->mix != 0x7FFFFFFF ? find_mix(r, d->mix) : NULL;
    return *m ? d : NULL;
}

// (debug) LARECOMP_AUDIO_PULSE=<level, 0..1 of full scale>: a frame whose output jumps past the level (and 6x the
// recent frames' peaks) logs what made it: the voices and mixes behind it, their filters, gains and depop (#107).
static float g_pulse = -1, pulse_ramp, pulse_ema, pulse_v[1024], pulse_dp[256], pulse_mp[256];
static int pulse_vmix[1024];

// Adds a voice channel's samples to a mix's buffers, ramping from last frame's gains to this frame's; notes the last
// sample left in each buffer (depop) in the channel's state.
static void mix_ramp(Renderer *r, ChanState *cs, Mix *dst, const float *smp, uint32_t N, float pv, float v,
                     const float *prev, const float *cur) {
    float *last = cs->nlast < 4 ? cs->last[cs->nlast] : NULL;
    if (last) cs->last_mix[cs->nlast++] = (uint8_t)(dst - r->mix);
    for (uint32_t b = 0; b < dst->bufs && b < MIXBUF_MAX; b++) {
        float g0 = pv * prev[b], g1 = v * cur[b];
        if (last) last[b] = 0;
        if (g0 == 0 && g1 == 0) continue;
        float *o = dst->buf + b * N, dg = (g1 - g0) / N;
        for (uint32_t i = 0; i < N; i++) o[i] += smp[i] * (g0 + dg * i);
        if (last) last[b] = smp[N - 1] * (g0 + dg * (N - 1));
        if (g_pulse > 0)
            for (uint32_t i = 0; i < N; i++) pulse_ramp = fmaxf(pulse_ramp, fabsf(smp[i] * (g0 + dg * i)));
    }
}

// Depop (as the DSP's DepopPrepare / DepopForMixBuffers): a voice that stops leaves its last samples in the mixes it
// fed, which decay away over about a millisecond instead of dropping to zero (a click).
static void voice_depop(Renderer *r, Voice *v) {
    static int off = -1;  // (A/B: LARECOMP_NO_DEPOP=1)
    if (off < 0) off = getenv("LARECOMP_NO_DEPOP") ? atoi(getenv("LARECOMP_NO_DEPOP")) : 0;
    if (!v->played) return;
    v->played = 0;
    if (off) return;
    for (int c = 0; c < (v->chans > 6 ? 6 : v->chans); c++) {
        ChanState *cs = &r->chst[v->chan_ids[c] % r->voices];
        for (int k = 0; k < cs->nlast; k++)
            if (cs->last_mix[k] < r->nmix)
                for (int b = 0; b < MIXBUF_MAX; b++) {
                    if (g_pulse > 0 && fabsf(cs->last[k][b]) > 8192)
                        LOG("[pulse] f%llu v%ld stopped: depop %.0f into mix %u buffer %d (%u buffers, used %u)\n",
                            (unsigned long long)r->elapsed_frames, (long)(v - r->voice), cs->last[k][b], cs->last_mix[k],
                            b, r->mix[cs->last_mix[k]].bufs, r->mix[cs->last_mix[k]].used);
                    r->mix[cs->last_mix[k]].depop[b] += cs->last[k][b];
                }
        cs->nlast = 0;
    }
}
static void depop_apply(Renderer *r, Mix *m) {
    float decay = r->sample_rate == 48000 ? 0.962189f : 0.943695f;
    uint32_t N = r->sample_count;
    for (uint32_t b = 0; b < m->bufs && b < MIXBUF_MAX; b++) {
        float d = m->depop[b], *o = m->buf + b * N;
        if (d == 0) continue;
        for (uint32_t i = 0; i < N; i++) { d = roundf(d * decay); o[i] += d; }  // (rounded: it reaches 0)
        m->depop[b] = d;
    }
}

// ------------------------------------------------------------------ reverb (port of Ryujinx ReverbState/Command)
typedef struct { float *buf; uint32_t sr, cur, last, count, max; } DelayLine;

static void dl_set(DelayLine *d, float ms) {
    uint32_t n = (uint32_t)roundf(d->sr * ms);
    d->count = n < d->max ? n : d->max;
    d->cur = 0;
    d->last = d->count ? d->count - 1 : 0;
}
static void dl_init(DelayLine *d, uint32_t sr, float ms_max) {
    d->sr = sr;
    d->max = (uint32_t)roundf(sr * ms_max);
    free(d->buf);
    d->buf = calloc(d->max + 1, sizeof(float));
    dl_set(d, ms_max);
}
static float dl_read(DelayLine *d) { return d->buf[d->cur]; }
static float dl_update(DelayLine *d, float v) {
    float o = d->buf[d->cur];
    d->buf[d->cur++] = v;
    if (d->cur >= d->last) d->cur = 0;
    return o;
}
static float dl_tap_unsafe(DelayLine *d, uint32_t idx, int off) {
    int t = (int)d->cur - ((int)idx + off);
    if (t < 0) t += (int)d->count;
    if (t < 0 || (uint32_t)t > d->max) return 0;
    return d->buf[t];
}
static float dl_tap(DelayLine *d, uint32_t idx) {
    if (idx >= d->count) idx = d->count ? d->count - 1 : 0;
    return dl_tap_unsafe(d, idx, -1);
}

typedef struct { DelayLine dl; float rate; } DecayDelay;
static float dd_update(DecayDelay *d, float v) {
    float p = v - d->rate * dl_read(&d->dl);
    return dl_update(&d->dl, p) + p * d->rate;
}

typedef struct {
    uint8_t input[6], output[6];
    uint16_t ch_max, ch;
    int32_t sample_rate, early_mode, early_gain, pre_delay, late_mode, late_gain, decay_time, hf_decay_ratio,
        coloration, reverb_gain, out_gain, dry_gain;
} ReverbParam;

typedef struct {
    int ready;
    uint8_t raw[0x44];  // last parameter bytes seen
    ReverbParam p;
    DelayLine fdn[4], pre, fc;
    DecayDelay decay[4];
    uint32_t early_time[10], pre_time;
    float early_gain[10], hf_direct[4], hf_prev[4], prev_fb[4];
} Reverb;

static const float rv_fdn_times[20] = {53.953247f, 79.192566f, 116.238770f, 130.615295f, 53.953247f, 79.192566f,
    116.238770f, 170.615295f, 5, 10, 5, 10, 47.03f, 71, 103, 170, 53.953247f, 79.192566f, 116.238770f, 170.615295f};
static const float rv_decay_times[20] = {7, 9, 13, 17, 7, 9, 13, 17, 1, 1, 1, 1, 7, 7, 13, 9, 7, 9, 13, 17};
static const float rv_early_times[50] = {0.0f, 3.5f, 2.8f, 3.9f, 2.7f, 13.4f, 7.9f, 8.4f, 9.9f, 12.0f,
    0.0f, 11.8f, 5.5f, 11.2f, 10.4f, 38.1f, 22.2f, 29.6f, 21.2f, 24.8f,
    0.0f, 41.5f, 20.5f, 41.3f, 0.0f, 29.5f, 33.8f, 45.2f, 46.8f, 0.0f,
    33.1f, 43.3f, 22.8f, 37.9f, 14.9f, 35.3f, 17.9f, 34.2f, 0.0f, 43.3f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static const float rv_early_gain[50] = {0.70f, 0.68f, 0.70f, 0.68f, 0.70f, 0.68f, 0.70f, 0.68f, 0.68f, 0.68f,
    0.70f, 0.68f, 0.70f, 0.68f, 0.70f, 0.68f, 0.68f, 0.68f, 0.68f, 0.68f,
    0.50f, 0.70f, 0.70f, 0.68f, 0.50f, 0.68f, 0.68f, 0.70f, 0.68f, 0.00f,
    0.93f, 0.92f, 0.87f, 0.86f, 0.94f, 0.81f, 0.80f, 0.77f, 0.76f, 0.65f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static const float rv_pre_times[5] = {12.5f, 40.0f, 50.0f, 50.0f, 0.0f};

static float q14(int32_t v) { return v / 16384.0f; }
static uint32_t rv_rate(const ReverbParam *p) {
    uint32_t sr = (uint32_t)q14(p->sample_rate);  // samples per millisecond
    return sr && sr <= 192 ? sr : 48;
}

static void reverb_update(Reverb *rv) {
    ReverbParam *p = &rv->p;
    uint32_t sr = rv_rate(p);
    float pre_ms = q14(p->pre_delay), early_gain = q14(p->early_gain), coloration = q14(p->coloration);
    float decay_time = q14(p->decay_time);
    int em = p->early_mode >= 0 && p->early_mode < 5 ? p->early_mode : 4;
    int lm = p->late_mode >= 0 && p->late_mode < 5 ? p->late_mode : 0;
    for (int i = 0; i < 10; i++) {
        uint32_t t = (uint32_t)roundf(sr * (rv_early_times[i] + pre_ms));
        rv->early_time[i] = (t < rv->pre.max ? t : rv->pre.max) + 1;
        rv->early_gain[i] = rv_early_gain[i] * early_gain;
    }
    if (p->ch == 2) { rv->early_gain[4] *= 0.5f; rv->early_gain[5] *= 0.5f; }
    uint32_t pt = (uint32_t)roundf(sr * (rv_pre_times[em] + pre_ms));
    rv->pre_time = pt < rv->pre.max ? pt : rv->pre.max;
    float hf_ratio = q14(p->hf_decay_ratio), hf_cos = cosf(1280.0f / sr);
    for (int i = 0; i < 4; i++) {
        dl_set(&rv->fdn[i], rv_fdn_times[lm * 4 + i]);
        dl_set(&rv->decay[i].dl, rv_decay_times[lm * 4 + i]);
        float a = -3.0f * (rv->decay[i].dl.count + rv->fdn[i].count);
        float b = decay_time > 0 ? a / (decay_time * sr) : -1000.0f;
        float c, d;
        if (hf_ratio < 0.995f && hf_ratio > 0) {
            float e = powf(10.0f, (((1.0f / hf_ratio) - 1.0f) * 2) / 100 * (b / 10));
            float f = 1.0f - e, g = 2.0f - (e * 2 * hf_cos);
            float h = sqrtf(fmaxf(0, g * g - f * f * 4));
            c = f != 0 ? (g - h) / (f * 2) : 0;
            d = 1.0f - c;
        } else {
            c = 0;
            d = 1;
        }
        rv->hf_direct[i] = powf(10.0f, b / 1000) * d * 0.7071f;
        rv->hf_prev[i] = c;
        rv->prev_fb[i] = 0;
        rv->decay[i].rate = 0.6f * (1.0f - coloration);
    }
}

static void reverb_init(Reverb *rv) {
    uint32_t sr = rv_rate(&rv->p);
    for (int i = 0; i < 4; i++) {
        dl_init(&rv->fdn[i], sr, rv_fdn_times[16 + i]);
        dl_init(&rv->decay[i].dl, sr, rv_decay_times[16 + i]);
    }
    dl_init(&rv->pre, sr, 150.0f);  // long pre-delay needs REV3+... 350 ms
    dl_init(&rv->fc, sr, 5.0f);
    reverb_update(rv);
    rv->ready = 1;
}

static void reverb_process(Reverb *rv, float *const *in, float *const *out, uint32_t n) {
    static const int8_t oe1[10] = {0}, te[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    static const int8_t o1[4] = {0}, tf1[4] = {0, 1, 2, 3};
    static const int8_t oe2[10] = {0, 0, 1, 1, 0, 1, 0, 0, 1, 1}, o2[4] = {0, 0, 1, 1}, tf2[4] = {2, 0, 3, 1};
    static const int8_t oe4[10] = {0, 0, 1, 1, 0, 1, 2, 2, 3, 3}, o4[4] = {0, 1, 2, 3}, tf4[4] = {0, 1, 2, 3};
    static const int8_t oe6[20] = {0, 5, 0, 5, 1, 5, 1, 5, 4, 5, 4, 5, 2, 5, 2, 5, 3, 5, 3, 5};
    static const int8_t te6[20] = {0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9};
    static const int8_t o6[6] = {0, 1, 2, 3, 4, 5}, tf6[6] = {0, 1, 2, 3, -1, 3};
    int ch = rv->p.ch;
    const int8_t *oe, *tel, *o, *tf;
    int ne, nf;
    switch (ch) {
    case 1: oe = oe1; tel = te; o = o1; tf = tf1; ne = 10; nf = 4; break;
    case 2: oe = oe2; tel = te; o = o2; tf = tf2; ne = 10; nf = 4; break;
    case 4: oe = oe4; tel = te; o = o4; tf = tf4; ne = 10; nf = 4; break;
    case 6: oe = oe6; tel = te6; o = o6; tf = tf6; ne = 20; nf = 6; break;
    default: return;
    }
    float reverb_gain = q14(rv->p.reverb_gain), late_gain = q14(rv->p.late_gain);
    float out_gain = q14(rv->p.out_gain), dry_gain = q14(rv->p.dry_gain);
    for (uint32_t s = 0; s < n; s++) {
        float ov[6] = {0}, fb[4], fo[4], cin[6];
        for (int i = 0; i < ne; i++) ov[oe[i]] += dl_tap_unsafe(&rv->pre, rv->early_time[tel[i]], 0) * rv->early_gain[tel[i]];
        if (ch == 6) ov[5] *= 0.2f;
        float pre = 0;
        for (int c = 0; c < ch; c++) { cin[c] = in[c][s] * 64; pre += cin[c] * reverb_gain; }
        dl_update(&rv->pre, pre);
        float late = dl_tap(&rv->pre, rv->pre_time) * late_gain;
        for (int i = 0; i < 4; i++) {
            fo[i] = dl_read(&rv->fdn[i]) * rv->hf_direct[i] + rv->prev_fb[i] * rv->hf_prev[i];
            rv->prev_fb[i] = fo[i];
        }
        fb[0] = fo[2] + fo[1];
        fb[1] = -fo[0] - fo[3];
        fb[2] = fo[0] - fo[3];
        fb[3] = fo[1] - fo[2];
        for (int i = 0; i < 4; i++) {
            fo[i] = dd_update(&rv->decay[i], fb[i] + late);
            dl_update(&rv->fdn[i], fo[i]);
        }
        for (int i = 0; i < nf; i++) if (tf[i] >= 0) ov[o[i]] += fo[tf[i]];
        if (ch == 6) ov[4] += dl_update(&rv->fc, (fo[2] - fo[3]) * 0.5f);
        for (int c = 0; c < ch; c++) out[c][s] = (ov[c] * out_gain + cin[c] * dry_gain) / 64;
    }
}

// ------------------------------------------------------------------ I3DL2 reverb (port of Ryujinx Reverb3dState /
// Reverb3dCommand). Its delay lines write ahead of the read position (DelayLine3d).
typedef struct { float *buf; uint32_t sr, cur, last, count, max; } DelayLine3d;

static void d3_set(DelayLine3d *d, float ms) {
    uint32_t n = (uint32_t)roundf(d->sr * ms);
    if (d->max >= n) {
        d->count = n;
        d->last = (d->cur + n) % (d->max + 1);
    }
}
static void d3_init(DelayLine3d *d, uint32_t sr, float ms_max) {
    d->sr = sr;
    d->max = (uint32_t)roundf(sr * ms_max);
    free(d->buf);
    d->buf = calloc(d->max + 1, sizeof(float));
    d->cur = d->last = 0;
    d3_set(d, ms_max);
}
static float d3_read(DelayLine3d *d) { return d->buf[d->cur]; }
static float d3_update(DelayLine3d *d, float v) {
    d->buf[d->last++] = v;
    float o = d->buf[d->cur++];
    if (d->cur >= d->max) d->cur = 0;
    if (d->last >= d->max) d->last = 0;
    return o;
}
static float d3_tap(DelayLine3d *d, uint32_t idx, int off) {
    int t = (int)d->last - ((int)idx + off);
    if (t < 0) t += (int)d->max + 1;
    return t >= 0 && (uint32_t)t <= d->max ? d->buf[t] : 0;
}

typedef struct { DelayLine3d dl; float rate; } DecayDelay3d;
static float dd3_update(DecayDelay3d *d, float v) {
    float p = v - d->rate * d3_read(&d->dl);
    return d3_update(&d->dl, p) + p * d->rate;
}

typedef struct {  // I3dl2ReverbParameter
    uint8_t input[6], output[6];
    uint16_t ch_max, ch;
    uint32_t reserved, sample_rate;
    float room_hf, hf_reference, decay_time, hf_decay_ratio, room_gain, reflections_gain, reverb_gain, diffusion,
        reflection_delay, reverb_delay, density, dry_gain;
} Reverb3dParam;

typedef struct {
    int ready;
    uint8_t raw[0x48];
    Reverb3dParam p;
    DelayLine3d fdn[4], pre, fc;
    DecayDelay3d d1[4], d2[4];
    uint32_t refl_time, early_time[20];
    float prev_pre_value, prev_pre_gain, target_pre_gain, early_refl_gain, late_gain;
    float direct[4], cur_fdn[4], cur_out[4], prev_fb[4];
} Reverb3d;

static const float r3_fdn_min[4] = {5.0f, 6.0f, 13.0f, 14.0f};
static const float r3_fdn_max[4] = {45.704f, 82.782f, 149.94f, 271.58f};
static const float r3_decay_max1[4] = {17.0f, 13.0f, 9.0f, 7.0f};
static const float r3_decay_max2[4] = {19.0f, 11.0f, 10.0f, 6.0f};
static const float r3_early_times[20] = {0.017136f, 0.059154f, 0.16173f, 0.39019f, 0.42526f, 0.45541f, 0.68974f,
    0.74591f, 0.83384f, 0.8595f, 0.0f, 0.075024f, 0.16879f, 0.2999f, 0.33744f, 0.3719f, 0.59901f, 0.71674f, 0.81786f,
    0.85166f};
static const float r3_early_gain[20] = {0.67096f, 0.61027f, 1.0f, 0.35680f, 0.68361f, 0.65978f, 0.51939f, 0.24712f,
    0.45945f, 0.45021f, 0.64196f, 0.54879f, 0.92925f, 0.38270f, 0.72867f, 0.69794f, 0.5464f, 0.24563f, 0.45214f,
    0.44042f};

static float pow10c(float x) { return x >= 0 ? 1.0f : x <= -5.3f ? 0.0f : powf(10, x); }  // (capped at 1)
static float cos_deg(float d) { return cosf(d * (float)M_PI / 180); }
static float sin_deg(float d) { return sinf(d * (float)M_PI / 180); }
static uint32_t r3_rate(const Reverb3dParam *p) { return p->sample_rate >= 1000 && p->sample_rate <= 192000 ? p->sample_rate : 48000; }

static void reverb3d_update(Reverb3d *rv) {
    Reverb3dParam *p = &rv->p;
    float SR = (float)r3_rate(p);
    uint32_t sr = r3_rate(p) / 1000;  // samples per millisecond
    float decay = fmaxf(p->decay_time, 0.1f), ratio = fmaxf(p->hf_decay_ratio, 0.1f);
    float hf_ref = fminf(fmaxf(p->hf_reference, 20.0f), SR / 2);
    memset(rv->prev_fb, 0, sizeof rv->prev_fb);
    rv->prev_pre_value = 0;
    rv->early_refl_gain = pow10c(fminf(p->room_gain + p->reflections_gain, 5000.0f) / 2000.0f);
    rv->late_gain = pow10c(fminf(p->room_gain + p->reverb_gain, 5000.0f) / 2000.0f);
    float hf_gain = pow10c(p->room_hf / 2000.0f);
    if (hf_gain < 1.0f) {
        float a = 1.0f - hf_gain, b = 2.0f - 2.0f * hf_gain * cos_deg(256.0f * hf_ref / SR);
        float c = sqrtf(fmaxf(0, b * b - 4.0f * a * a));
        rv->prev_pre_gain = (b - c) / (2.0f * a);
        rv->target_pre_gain = 1.0f - rv->prev_pre_gain;
    } else {
        rv->prev_pre_gain = 0;
        rv->target_pre_gain = 1;
    }
    float refl_delay = fmaxf(p->reflection_delay, 0), reverb_delay = fmaxf(p->reverb_delay, 0);
    rv->refl_time = (uint32_t)roundf(sr * 1000.0f * (refl_delay + reverb_delay));
    float echo = 0.6f * p->diffusion * 0.01f;
    for (int i = 0; i < 4; i++) {
        d3_set(&rv->fdn[i], r3_fdn_min[i] + p->density / 100 * (r3_fdn_max[i] - r3_fdn_min[i]));
        uint32_t n = rv->fdn[i].count + rv->d1[i].dl.count + rv->d2[i].dl.count;
        float A = (-60.0f * n) / (decay * SR), B = A / ratio;  // dB per pass through the loop, low / high frequencies
        float C = cos_deg(64.0f * hf_ref / SR) / sin_deg(64.0f * hf_ref / SR);
        float D = pow10c((B - A) / 40.0f), E = pow10c((B + A) / 40.0f) * 0.7071f;
        rv->direct[i] = E * (D * C + 1.0f) / (C + D);
        rv->cur_fdn[i] = E * (1.0f - D * C) / (C + D);
        rv->cur_out[i] = (C - D) / (C + D);
        rv->d1[i].rate = echo;
        rv->d2[i].rate = echo * -0.9f;
    }
    for (int i = 0; i < 20; i++) {
        uint32_t n = (uint32_t)roundf(sr * (refl_delay * 1000.0f +
                                            r3_early_times[i] * 1000.0f * (reverb_delay * 0.9998f + 0.02f)));
        rv->early_time[i] = n < rv->pre.max ? n : rv->pre.max;
    }
}

static void reverb3d_init(Reverb3d *rv) {
    uint32_t sr = r3_rate(&rv->p) / 1000;
    for (int i = 0; i < 4; i++) {
        d3_init(&rv->fdn[i], sr, r3_fdn_max[i]);
        d3_init(&rv->d1[i].dl, sr, r3_decay_max1[i]);
        d3_init(&rv->d2[i].dl, sr, r3_decay_max2[i]);
    }
    d3_init(&rv->pre, sr, 400);
    d3_init(&rv->fc, sr, 5);
    reverb3d_update(rv);
    rv->ready = 1;
}

// in / out: the effect's channels (in place is fine). wet = 0 leaves only the dry part (the reverb switched off).
static void reverb3d_process(Reverb3d *rv, float *const *in, float *const *out, uint32_t n, float wet) {
    // early reflections: tap i goes to output channel oe[i] (surround: two taps per reflection, one to channel 5)
    static const int8_t oe1[20] = {0}, oe2[20] = {0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1};
    static const int8_t oe4[20] = {0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 0, 0, 0, 0, 3, 3, 3};
    static const int8_t oe6[40] = {4, 5, 0, 5, 0, 5, 1, 5, 1, 5, 1, 5, 1, 5, 2, 5, 2, 5, 2, 5, 1, 5, 1, 5, 1, 5, 0, 5,
                                   0, 5, 0, 5, 0, 5, 3, 5, 3, 5, 3, 5};
    static const int8_t tf6[6] = {0, 1, 2, 3, -1, 3};  // FDN line per output channel (front centre: its own delay)
    int ch = rv->p.ch, ne = ch == 6 ? 40 : 20;
    const int8_t *oe = ch == 1 ? oe1 : ch == 2 ? oe2 : ch == 4 ? oe4 : oe6;
    float dry = rv->p.dry_gain;
    for (uint32_t s = 0; s < n; s++) {
        float ov[6] = {0}, cin[6], fb[4], fo[4], v[4], pre = 0;
        float tap = d3_tap(&rv->pre, rv->refl_time, 1);
        for (int i = 0; i < ne; i++) {
            int k = ch == 6 ? i / 2 : i;
            ov[oe[i]] += d3_tap(&rv->pre, rv->early_time[k], 1) * r3_early_gain[k];
        }
        for (int c = 0; c < ch; c++) { cin[c] = in[c][s]; pre += cin[c]; ov[c] *= rv->early_refl_gain; }
        rv->prev_pre_value = pre * rv->target_pre_gain + rv->prev_pre_value * rv->prev_pre_gain;
        d3_update(&rv->pre, rv->prev_pre_value);
        for (int i = 0; i < 4; i++) {
            float x = d3_read(&rv->fdn[i]);
            fo[i] = x * rv->direct[i] + rv->prev_fb[i];
            rv->prev_fb[i] = x * rv->cur_fdn[i] + fo[i] * rv->cur_out[i];
        }
        fb[0] = fo[2] + fo[1];
        fb[1] = -fo[0] - fo[3];
        fb[2] = fo[0] - fo[3];
        fb[3] = fo[1] - fo[2];
        for (int i = 0; i < 4; i++) {
            v[i] = dd3_update(&rv->d2[i], dd3_update(&rv->d1[i], tap * rv->late_gain + fb[i]));
            d3_update(&rv->fdn[i], v[i]);
        }
        if (ch == 1) {
            out[0][s] = (ov[0] + v[0] + v[1]) * wet + cin[0] * dry;
        } else {
            for (int c = 0; c < ch; c++)
                if (ch != 6 || tf6[c] >= 0) out[c][s] = (ov[c] + v[ch == 6 ? tf6[c] : c]) * wet + cin[c] * dry;
            if (ch == 6) out[4][s] = (ov[4] + d3_update(&rv->fc, (v[2] - v[3]) * 0.5f)) * wet + cin[4] * dry;
        }
    }
}

// ------------------------------------------------------------------ delay (port of Ryujinx DelayState / DelayCommand)
typedef struct {  // DelayParameter (gains Q14)
    uint8_t input[6], output[6];
    uint16_t ch_max, ch;
    uint32_t delay_max, delay, sample_rate, in_gain, feedback, out_gain, dry_gain, spread, lowpass;
} DelayParam;

typedef struct {
    int ready;
    uint8_t raw[0x34];
    DelayParam p;
    DelayLine dl[6];
    float lpz[6], feedback, base, cross, lp_fb, lp_base;
} Delay;

static void delay_update(Delay *d) {
    d->feedback = q14((int32_t)d->p.feedback) * 0.98f;
    float spread = q14((int32_t)d->p.spread);
    d->base = (1.0f - spread) * d->feedback;
    d->cross = spread * (d->p.ch == 4 || d->p.ch == 6 ? 0.5f : 1.0f) * d->feedback;
    d->lp_fb = 0.95f * q14((int32_t)d->p.lowpass);
    d->lp_base = 1.0f - d->lp_fb;
}

static void delay_init(Delay *d) {
    uint32_t sr = (uint32_t)(d->p.sample_rate >> 14) / 1000;
    if (!sr || sr > 192) sr = 48;
    float max_ms = d->p.delay_max <= 10000 ? (float)d->p.delay_max : 10000.0f;
    for (int c = 0; c < d->p.ch; c++) {
        dl_init(&d->dl[c], sr, max_ms);
        dl_set(&d->dl[c], (float)d->p.delay);
    }
    memset(d->lpz, 0, sizeof d->lpz);
    delay_update(d);
    d->ready = 1;
}

static void delay_process(Delay *d, float *const *in, float *const *out, uint32_t n) {
    int ch = d->p.ch;
    float fb = q14((int32_t)d->p.feedback), b = d->base, x = d->cross;
    float in_gain = q14((int32_t)d->p.in_gain), dry = q14((int32_t)d->p.dry_gain), out_gain = q14((int32_t)d->p.out_gain);
    float m[6][6] = {{0}};  // feedback between the channels' delay lines (symmetric)
    if (ch == 1) m[0][0] = fb;
    else if (ch == 2) { float t[2][2] = {{b, x}, {x, b}}; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) m[i][j] = t[i][j]; }
    else if (ch == 4) {
        float t[4][4] = {{b, x, x, 0}, {x, b, 0, x}, {x, 0, b, x}, {0, x, x, b}};
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) m[i][j] = t[i][j];
    } else {
        float t[6][6] = {{b, 0, x, 0, x, 0}, {0, b, x, 0, 0, x}, {x, x, b, 0, 0, 0},
                         {0, 0, 0, fb, 0, 0}, {x, 0, 0, 0, b, x}, {0, x, 0, 0, x, b}};
        memcpy(m, t, sizeof m);
    }
    for (uint32_t s = 0; s < n; s++) {
        float cin[6], dv[6];
        for (int c = 0; c < ch; c++) { cin[c] = in[c][s]; dv[c] = dl_read(&d->dl[c]); }
        for (int c = 0; c < ch; c++) {
            float t = cin[c] * in_gain;
            for (int k = 0; k < ch; k++) t += dv[k] * m[k][c];
            d->lpz[c] = d->lp_fb * d->lpz[c] + t * d->lp_base;
            dl_update(&d->dl[c], d->lpz[c]);
        }
        for (int c = 0; c < ch; c++) out[c][s] = cin[c] * dry + dv[c] * out_gain;
    }
}

struct Effect {
    uint8_t type, enabled;
    int32_t mix_id;
    uint32_t order;
    uint8_t input[6], output[6], ch;  // (from the parameters: the same place for every effect type used)
    Reverb rv;      // type 4
    Reverb3d r3;    // type 5
    Delay dly;      // type 3
    double bq_k[5], bq_st[6][4];  // type 6: one biquad per channel
    // type 2, aux: up to 24 channels; the send / return buffers' headers (the DSP's offsets at +0x40, samples at +0x80)
    uint8_t aux_in[24], aux_out[24], aux_ch;
    uint32_t aux_count;
    uint64_t aux_send, aux_ret;
};

// Aux (port of Ryujinx AuxiliaryBufferCommand): each channel's samples go to the send ring as s32 and the output
// comes back from the return ring; the last channel moves the DSP's write (send) and read (return) offsets on by all
// the channels' samples. MPR's aux on the final mix: the game reads the send ring every frame (its rumble follows
// the sound) and writes it back delayed by 144 samples (a lookahead limiter, no change at normal levels) - measured.
// The output passes the input through instead: reading the return adds 23 ms and repeats stale samples whenever the
// game's audio thread misses its 5 ms frame (LARECOMP_AUX_RETURN=1 uses the return).
static void aux_process(Effect *fx, Mix *m, uint32_t N) {
    static int use_return = -1;
    if (use_return < 0) use_return = getenv("LARECOMP_AUX_RETURN") ? atoi(getenv("LARECOMP_AUX_RETURN")) : 0;
    uint32_t cmax = fx->aux_count, ch = fx->aux_ch;
    uint8_t *send = (uint8_t *)(uintptr_t)fx->aux_send, *ret = (uint8_t *)(uintptr_t)fx->aux_ret;
    int pass = !fx->enabled || !cmax || !send || !ret || !use_return;
    if (!fx->enabled) {
        if (send) memset(send + 0x40, 0, 8), memset(send + 0x4C, 0, 4);  // read / write offsets, total count
        if (ret) memset(ret + 0x40, 0, 8), memset(ret + 0x4C, 0, 4);
    } else if (cmax && send && ret) {
        uint32_t *sinfo = (uint32_t *)(send + 0x40), *rinfo = (uint32_t *)(ret + 0x40);
        int32_t *sbuf = (int32_t *)(send + 0x80), *rbuf = (int32_t *)(ret + 0x80), tmp[4096];
        for (uint32_t c = 0; c < ch && N <= 4096; c++) {
            float *in = m->buf + (fx->aux_in[c] % MIXBUF_MAX) * N, *out = m->buf + (fx->aux_out[c] % MIXBUF_MAX) * N;
            uint32_t t = c * N + __atomic_load_n(&sinfo[1], __ATOMIC_RELAXED);
            if (t <= cmax) {
                for (uint32_t i = 0; i < N; i++) tmp[i] = (int32_t)lrintf(in[i]);
                for (uint32_t i = 0; i < N; i++, t = (t + 1) % cmax) sbuf[t % cmax] = tmp[i];
            }
            if (c == ch - 1) __atomic_store_n(&sinfo[1], (sinfo[1] + ch * N) % cmax, __ATOMIC_RELEASE);
            if (!use_return) continue;
            t = c * N + __atomic_load_n(&rinfo[0], __ATOMIC_ACQUIRE);
            if (t <= cmax) {
                for (uint32_t i = 0; i < N; i++, t = (t + 1) % cmax) tmp[i] = rbuf[t % cmax];
                for (uint32_t i = 0; i < N; i++) out[i] = (float)tmp[i];
            } else {
                memset(out, 0, N * sizeof(float));
            }
            if (c == ch - 1) __atomic_store_n(&rinfo[0], (rinfo[0] + ch * N) % cmax, __ATOMIC_RELEASE);
        }
    }
    if (pass)
        for (uint32_t c = 0; c < ch; c++)
            if (fx->aux_in[c] != fx->aux_out[c] && fx->aux_in[c] < m->bufs && fx->aux_out[c] < m->bufs)
                memcpy(m->buf + fx->aux_out[c] * N, m->buf + fx->aux_in[c] * N, N * sizeof(float));
}

static int ch_valid(unsigned ch) { return ch == 1 || ch == 2 || ch == 4 || ch == 6; }

// Effect slot update from EffectInParameterVersion1 (0xC0 bytes: type, is_new, enabled, mix, buffers, order, data).
static void effect_update(Effect *fx, const uint8_t *e) {
    if (fx->type != e[0]) {
        memset(&fx->rv.p, 0, sizeof fx->rv.p), fx->rv.ready = 0;
        fx->r3.ready = fx->dly.ready = 0;
    }
    fx->type = e[0];
    fx->enabled = e[2];
    memcpy(&fx->mix_id, e + 4, 4);
    memcpy(&fx->order, e + 0x18, 4);
    const uint8_t *d = e + 0x20;
    memcpy(fx->input, d, 6);
    memcpy(fx->output, d + 6, 6);
    if (fx->type == 2) {  // AuxiliaryBufferParameter: input[24], output[24], channels, rate, ring size, max, buffers
        uint32_t ch, count;
        uint64_t send, ret;
        memcpy(&ch, d + 0x30, 4);
        memcpy(&count, d + 0x38, 4);
        memcpy(&send, d + 0x40, 8);
        memcpy(&ret, d + 0x50, 8);
        if (send != fx->aux_send || ret != fx->aux_ret || count != fx->aux_count)
            LOG("[audren] aux on mix %d: %u channels, ring %u, send %llx return %llx%s\n", fx->mix_id, ch, count,
                (unsigned long long)send, (unsigned long long)ret, send == ret ? " (the same buffer: a tap)" : "");
        memcpy(fx->aux_in, d, 24);
        memcpy(fx->aux_out, d + 24, 24);
        fx->aux_ch = ch <= 24 ? (uint8_t)ch : 0;
        fx->aux_count = count <= (1u << 24) ? count : 0;
        fx->aux_send = send;
        fx->aux_ret = ret;
        fx->ch = fx->aux_ch ? 1 : 0;  // (apply_effects: the aux keeps its own channel lists)
        return;
    }
    if (fx->type == 6) {  // BiquadFilterEffectParameter: input, output, s16 numerator[3], denominator[2] (Q14), channels
        int16_t k[5];
        memcpy(k, d + 12, 10);
        biquad_coefs(fx->bq_k, k);
        fx->ch = d[0x16] <= 6 ? d[0x16] : 0;
        if (e[1]) memset(fx->bq_st, 0, sizeof fx->bq_st);
        return;
    }
    uint16_t ch_max, ch;
    memcpy(&ch_max, d + 12, 2);
    memcpy(&ch, d + 14, 2);
    fx->ch = ch_valid(ch) && ch_valid(ch_max) ? (uint8_t)ch : 0;
    if (fx->type == 5 && fx->ch) {
        Reverb3d *rv = &fx->r3;
        if (e[1] || !rv->ready || rv->p.ch != ch) {
            memcpy(rv->raw, d, sizeof rv->raw);
            memcpy(&rv->p, d, sizeof rv->p);
            if (getenv("LARECOMP_AUDIO_LOG"))
                LOG("[audren] i3dl2 reverb init: ch %u room %.0f/%.0f hf ref %.0f decay %.2f hf ratio %.2f reflections "
                    "%.0f %.3f reverb %.0f %.3f diffusion %.0f density %.0f dry %.2f\n", ch, rv->p.room_gain,
                    rv->p.room_hf, rv->p.hf_reference, rv->p.decay_time, rv->p.hf_decay_ratio, rv->p.reflections_gain,
                    rv->p.reflection_delay, rv->p.reverb_gain, rv->p.reverb_delay, rv->p.diffusion, rv->p.density,
                    rv->p.dry_gain);
            reverb3d_init(rv);
        } else if (memcmp(rv->raw, d, sizeof rv->raw)) {  // parameters changed (the status byte at 0x48 ignored)
            memcpy(rv->raw, d, sizeof rv->raw);
            memcpy(&rv->p, d, sizeof rv->p);
            reverb3d_update(rv);
        }
        return;
    }
    if (fx->type == 3 && fx->ch) {
        Delay *dl = &fx->dly;
        DelayParam np;
        memcpy(&np, d, sizeof np);
        if (e[1] || !dl->ready || np.ch != dl->p.ch || np.delay_max != dl->p.delay_max || np.sample_rate != dl->p.sample_rate ||
            np.delay != dl->p.delay) {
            memcpy(dl->raw, d, sizeof dl->raw);
            dl->p = np;
            if (getenv("LARECOMP_AUDIO_LOG"))
                LOG("[audren] delay init: ch %u %u ms (max %u) in %.2f feedback %.2f out %.2f dry %.2f spread %.2f lowpass "
                    "%.2f\n", ch, np.delay, np.delay_max, q14((int32_t)np.in_gain), q14((int32_t)np.feedback),
                    q14((int32_t)np.out_gain), q14((int32_t)np.dry_gain), q14((int32_t)np.spread), q14((int32_t)np.lowpass));
            delay_init(dl);
        } else if (memcmp(dl->raw, d, sizeof dl->raw)) {
            memcpy(dl->raw, d, sizeof dl->raw);
            dl->p = np;
            delay_update(dl);
        }
        return;
    }
    if (fx->type != 4 || !fx->ch) return;
    if (e[1] || !fx->rv.ready) {
        memcpy(fx->rv.raw, d, sizeof fx->rv.raw);
        memcpy(&fx->rv.p, d, sizeof fx->rv.p);
        if (getenv("LARECOMP_AUDIO_LOG"))
            LOG("[audren] reverb init: ch %u rate %d early %d/%d pre %d late %d/%d decay %d hf %d col %d gains %d/%d/%d\n",
                ch, fx->rv.p.sample_rate, fx->rv.p.early_mode, fx->rv.p.early_gain, fx->rv.p.pre_delay,
                fx->rv.p.late_mode, fx->rv.p.late_gain, fx->rv.p.decay_time, fx->rv.p.hf_decay_ratio,
                fx->rv.p.coloration, fx->rv.p.reverb_gain, fx->rv.p.out_gain, fx->rv.p.dry_gain);
        reverb_init(&fx->rv);
    } else if (memcmp(fx->rv.raw, d, 0x40)) {  // parameters changed (status byte at 0x40 ignored)
        memcpy(fx->rv.raw, d, sizeof fx->rv.raw);
        memcpy(&fx->rv.p, d, sizeof fx->rv.p);
        reverb_update(&fx->rv);
    }
}

// A mix's effects in their processing order. Disabled ones copy input to output.
static void apply_effects(Renderer *r, int32_t mix_id, Mix *m) {
    uint32_t N = r->sample_count;
    static int no_reverb = -1, toggle = -1, no_fx = -1;
    if (no_reverb < 0) no_reverb = getenv("LARECOMP_NO_REVERB") ? 1 : 0;
    if (toggle < 0) toggle = getenv("LARECOMP_REVERB_TOGGLE") ? atoi(getenv("LARECOMP_REVERB_TOGGLE")) : 0;
    if (no_fx < 0) no_fx = getenv("LARECOMP_NO_EFFECTS") ? atoi(getenv("LARECOMP_NO_EFFECTS")) : 0;  // (A/B: as before)
    for (uint32_t order = 0; order < r->effects; order++) {
        for (uint32_t i = 0; i < r->effects; i++) {
            Effect *fx = &r->fx[i];
            if (!fx->type || fx->mix_id != mix_id || fx->order != order || !fx->ch) continue;
            if (no_fx && fx->type != 4) continue;
            if (fx->type == 2) {
                aux_process(fx, m, N);
                continue;
            }
            int ch = fx->ch;
            float *in[6], *out[6];
            int ok = 1;
            for (int c = 0; c < ch; c++) {
                if (fx->input[c] >= m->bufs || fx->output[c] >= m->bufs) ok = 0;
                in[c] = m->buf + (fx->input[c] % MIXBUF_MAX) * N;
                out[c] = m->buf + (fx->output[c] % MIXBUF_MAX) * N;
            }
            if (!ok) continue;
            int reverb_off = no_reverb || !g_settings.reverb || (toggle && (r->elapsed_frames / toggle) % 2);
            if (fx->enabled && fx->type == 4 && fx->rv.ready && !reverb_off) {
                reverb_process(&fx->rv, in, out, N);
            } else if (fx->enabled && fx->type == 5 && fx->r3.ready) {
                reverb3d_process(&fx->r3, in, out, N, reverb_off ? 0.0f : 1.0f);  // (a send bus: off keeps the dry part)
            } else if (fx->enabled && fx->type == 3 && fx->dly.ready) {
                delay_process(&fx->dly, in, out, N);
            } else if (fx->enabled && fx->type == 6) {
                for (int c = 0; c < ch; c++) {
                    for (uint32_t s = 0; s < N; s++) out[c][s] = (float)biquad_run(fx->bq_k, fx->bq_st[c], in[c][s]);
                    biquad_flush(fx->bq_st[c]);
                }
            } else {
                for (int c = 0; c < ch; c++) if (in[c] != out[c]) memcpy(out[c], in[c], N * sizeof(float));
            }
        }
    }
}

static int hf_log = -1;
static double hf[1024];

// One frame of the device sink: sample_count frames of FL FR FC LFE BL BR, scaled to [-1, 1] (not clamped).
static void render_frame(Renderer *r, float *sink) {
    if (hf_log < 0) hf_log = getenv("LARECOMP_AUDIO_HF") ? 1 : 0;
    static int no_splitters = -1;  // (A/B: LARECOMP_NO_SPLITTERS=1 drops what goes through splitters, as before)
    if (no_splitters < 0) no_splitters = getenv("LARECOMP_NO_SPLITTERS") ? atoi(getenv("LARECOMP_NO_SPLITTERS")) : 0;
    uint32_t N = r->sample_count;
    for (uint32_t m = 0; m < r->nmix; m++)
        if (r->mix[m].buf) memset(r->mix[m].buf, 0, sizeof(float) * MIXBUF_MAX * N);
    if (g_pulse < 0) g_pulse = getenv("LARECOMP_AUDIO_PULSE") ? (float)atof(getenv("LARECOMP_AUDIO_PULSE")) : 0;
    if (g_pulse > 0) memset(pulse_v, 0, sizeof pulse_v), memset(pulse_dp, 0, sizeof pulse_dp), memset(pulse_mp, 0, sizeof pulse_mp);
    int16_t tmp[HIST + 4096];
    float smp[4096];
    for (uint32_t vi = 0; vi < r->voices; vi++) {
        Voice *v = &r->voice[vi];
        if (!v->in_use) {
            voice_depop(r, v);  // (freed while it played)
            continue;
        }
        int play = voice_prepare(r, v);
        if (!play || v->wb_count == 0 || v->drop) {
            voice_depop(r, v);
            continue;
        }
        v->played = 1;
        pulse_ramp = 0;
        if (g_pulse > 0 && vi < 1024)
            for (int fi = 0; fi < 2; fi++)
                if (v->bq_on[fi] != v->bq_was[fi]) {
                    const int16_t *q = v->bq_q[fi];
                    LOG("[pulse] f%llu v%u filter %d switched %s: %d %d %d / %d %d, mix %d vol %.3f\n",
                        (unsigned long long)r->elapsed_frames, vi, fi, v->bq_on[fi] ? "on" : "off", q[0], q[1], q[2], q[3],
                        q[4], v->mix_id, v->volume);
                }
        Mix *dst = find_mix(r, v->mix_id);
        float ratio = (float)v->rate / r->sample_rate * v->pitch;
        if (!(ratio > 0) || ratio > 8) ratio = 1;
        int nch = v->chans > 6 ? 6 : v->chans;
        for (int c = 0; c < nch; c++) {
            uint32_t rid = v->chan_ids[c] % r->voices;
            ChanState *cs = &r->chst[rid];
            ChanRes *cr = &r->chres[rid];
            cs->nlast = 0;
            int need = (int)(cs->fraction + ratio * N);
            if (need > 4096) need = 4096;
            memcpy(tmp, cs->hist, sizeof cs->hist);
            int got = decode_voice(v, c, cs, tmp + HIST, need);
            if (got < need) memset(tmp + HIST + got, 0, (need - got) * 2);
            float pos = cs->fraction;
            for (uint32_t i = 0; i < N; i++, pos += ratio) {
                int k = (int)pos;
                float f = pos - k;
                if (k + 3 > need + HIST - 1) k = need + HIST - 4;
                float y0 = tmp[k], y1 = tmp[k + 1], y2 = tmp[k + 2], y3 = tmp[k + 3];
                if (ratio == 1.0f && f == 0) { smp[i] = y1; continue; }
                // 4-point Hermite between y1 and y2
                float c1 = 0.5f * (y2 - y0), c2 = y0 - 2.5f * y1 + 2 * y2 - 0.5f * y3;
                float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
                smp[i] = ((c3 * f + c2) * f + c1) * f + y1;
            }
            // The voice's biquad filters. One switched on or off (the game's underwater muffle as Samus goes in or out
            // of water, issue #55) is faded in or out over this frame: switched outright, the sound jumped from the
            // filtered signal to the unfiltered one (or from the filter's empty state) - a pop on a loud sound.
            for (int fi = 0; fi < 2; fi++) {
                bool on = v->bq_on[fi], was = v->bq_was[fi];
                if (!on && !was) continue;
                double *st = cs->bq[fi];
                if (v->bq_reset[fi]) memset(st, 0, sizeof cs->bq[fi]);
                float fade = on != was && N ? 1.0f / N : 0, dev = 0;
                for (uint32_t i = 0; i < N; i++) {
                    float in = smp[i], o = (float)biquad_run(v->bq[fi], st, in);
                    if (fade) {
                        float t = (float)(i + 1) * fade;
                        smp[i] = in + (o - in) * (on ? t : 1 - t);
                    } else {
                        smp[i] = o;
                    }
                    if (g_pulse > 0) dev = fmaxf(dev, fabsf(o - in));
                }
                biquad_flush(st);
                static uint64_t dev_logged[1024];  // (a filter's output far from its input: logged once a second)
                if (g_pulse > 0 && vi < 1024 && dev > 65536 && r->elapsed_frames >= dev_logged[vi] + 200) {
                    dev_logged[vi] = r->elapsed_frames;
                    LOG("[pulse] f%llu v%u ch%d filter %d: filtered - dry up to %.0f\n", (unsigned long long)r->elapsed_frames,
                        vi, c, fi, dev);
                }
            }
            cs->fraction = cs->fraction + ratio * N - need;
            if (cs->fraction < 0 || cs->fraction >= 1) cs->fraction = 0;
            memcpy(cs->hist, tmp + need, sizeof cs->hist);
            if (hf_log) {
                // Goertzel power around 19.6 kHz (scaled by volume)
                double w = 2 * M_PI * 19582.0 / r->sample_rate, cw = 2 * cos(w), q1 = 0, q2 = 0;
                for (uint32_t i = 0; i < N; i++) { double q0 = cw * q1 - q2 + smp[i]; q2 = q1; q1 = q0; }
                double e = (q1 * q1 + q2 * q2 - q1 * q2 * cw) * v->volume * v->volume / N;
                hf[vi] += e;
            }
            static int solo = -2;
            if (solo == -2) solo = getenv("LARECOMP_AUDIO_SOLO") ? atoi(getenv("LARECOMP_AUDIO_SOLO")) : -1;
            if (solo >= 0 && (int)vi != solo) continue;
            if (dst) {
                mix_ramp(r, cs, dst, smp, N, v->prev_volume, v->volume, cr->prev, cr->mix);
            } else if (v->splitter_id < r->splitters && !no_splitters) {
                for (uint32_t k = c; k < r->spl[v->splitter_id].n; k += v->chans) {
                    Mix *m;
                    SplitDest *d = split_dest(r, v->splitter_id, k, &m);
                    if (!d) continue;
                    mix_ramp(r, cs, m, smp, N, v->prev_volume, v->volume, d->prev, d->vol);
                    d->ramped = 1;
                }
            }
        }
        if (g_pulse > 0 && vi < 1024) pulse_v[vi] = pulse_ramp, pulse_vmix[vi] = v->mix_id;
        for (int c = 0; c < nch; c++) {
            ChanRes *cr = &r->chres[v->chan_ids[c] % r->voices];
            memcpy(cr->prev, cr->mix, sizeof cr->prev);
        }
        v->bq_reset[0] = v->bq_reset[1] = 0;
        v->bq_was[0] = v->bq_on[0], v->bq_was[1] = v->bq_on[1];
        v->prev_volume = v->volume;
    }
    for (uint32_t i = 0; i < r->split_dests; i++) {
        SplitDest *d = &r->sdst[i];
        if (d->ramped) memcpy(d->prev, d->vol, sizeof d->prev), d->ramped = 0;
    }
    if (hf_log && r->elapsed_frames % 200 == 0) {
        LOG("[audren] hf f%llu:", (unsigned long long)r->elapsed_frames);
        for (uint32_t k = 0; k < r->voices; k++)
            if (hf[k] > 1e6)
                LOG(" v%u=%.0f(%llx bq %d%d %.3f/%.3f fmt %u rate %u pitch %.3f)", k, hf[k] / 1e6,
                    (unsigned long long)r->voice[k].wb[0].addr, r->voice[k].bq_on[0], r->voice[k].bq_on[1],
                    r->voice[k].bq[1][0], r->voice[k].bq[1][3], r->voice[k].fmt, r->voice[k].rate, r->voice[k].pitch);
        LOG("\n");
        memset(hf, 0, sizeof hf);
    }
    // sub mixes, longest route to the final mix first (so a mix is processed once everything feeding it has been)
    int depth[256] = {0};
    int maxd = 0;
    uint32_t nm = r->nmix < 256 ? r->nmix : 256;
    for (int pass = 0, changed = 1; changed && pass < 64; pass++) {
        changed = 0;
        for (uint32_t m = 1; m < nm; m++) {
            Mix *s = &r->mix[m], *t;
            if (!s->used) continue;
            int d = 1;
            if ((t = find_mix(r, s->dest)) && t != s && (uint32_t)(t - r->mix) < nm) d = depth[t - r->mix] + 1;
            else if (!t && !no_splitters)
                for (uint32_t k = 0; s->dest_splitter < r->splitters && k < r->spl[s->dest_splitter].n; k++)
                    if (split_dest(r, s->dest_splitter, k, &t) && t != s && (uint32_t)(t - r->mix) < nm && depth[t - r->mix] + 1 > d)
                        d = depth[t - r->mix] + 1;
            if (d > 64) d = 64;
            if (d != depth[m]) depth[m] = d, changed = 1;
        }
    }
    for (uint32_t m = 1; m < nm; m++) if (depth[m] > maxd) maxd = depth[m];
    for (int d = maxd; d >= 1; d--) {
        for (uint32_t m = 1; m < nm; m++) {
            Mix *s = &r->mix[m];
            if (!s->used || depth[m] != d) continue;
            if (g_pulse > 0) for (uint32_t b = 0; b < s->bufs; b++) pulse_dp[m] = fmaxf(pulse_dp[m], fabsf(s->depop[b]));
            depop_apply(r, s);
            apply_effects(r, (int32_t)m, s);
            if (g_pulse > 0) for (uint32_t i = 0; i < s->bufs * N; i++) pulse_mp[m] = fmaxf(pulse_mp[m], fabsf(s->buf[i]));
            Mix *t = find_mix(r, s->dest);
            if (t && t != s) {
                for (uint32_t i = 0; i < s->bufs; i++)
                    for (uint32_t j = 0; j < t->bufs; j++) {
                        float g = s->volume * s->vol[i * MIXBUF_MAX + j];
                        if (g == 0) continue;
                        float *src = s->buf + i * N, *o = t->buf + j * N;
                        for (uint32_t k = 0; k < N; k++) o[k] += src[k] * g;
                    }
            } else if (!t && s->bufs && !no_splitters) {
                for (uint32_t k = 0; s->dest_splitter < r->splitters && k < r->spl[s->dest_splitter].n; k++) {
                    SplitDest *sd = split_dest(r, s->dest_splitter, k, &t);
                    if (!sd || t == s) continue;
                    float *src = s->buf + (k % s->bufs) * N;
                    for (uint32_t j = 0; j < t->bufs; j++) {
                        float g = s->volume * sd->vol[j];
                        if (g == 0) continue;
                        float *o = t->buf + j * N;
                        for (uint32_t i = 0; i < N; i++) o[i] += src[i] * g;
                    }
                }
            }
        }
    }
    // final mix -> device sink (FL FR FC LFE BL BR)
    Mix *f = find_mix(r, 0);
    if (f && g_pulse > 0) for (uint32_t b = 0; b < f->bufs; b++) pulse_dp[0] = fmaxf(pulse_dp[0], fabsf(f->depop[b]));
    if (f) depop_apply(r, f), apply_effects(r, 0, f);
    float out_peak = 0;
    uint32_t peak_at = 0;
    for (uint32_t i = 0; i < N; i++)
        for (int c = 0; c < 6; c++) {
            float s = 0;
            if (f && r->sink_used && c < r->sink_inputs && r->sink_input[c] < f->bufs)
                s = f->buf[r->sink_input[c] * N + i] * f->volume;
            sink[i * 6 + c] = s / 32768.f;
        }
    if (g_pulse > 0)  // (on the stereo fold: speaker_layout's left / right)
        for (uint32_t i = 0; i < N; i++) {
            const float *s = sink + i * 6;
            float lr[2] = {s[0] + 0.707f * s[2] + 0.251f * s[3] + 0.707f * s[4], s[1] + 0.707f * s[2] + 0.251f * s[3] + 0.707f * s[5]};
            for (int c = 0; c < 2; c++)
                if (fabsf(lr[c]) * 32768.f > out_peak) out_peak = fabsf(lr[c]) * 32768.f, peak_at = i;
        }
    if (g_pulse > 0) {
        out_peak /= 32768.f;
        if (out_peak > g_pulse && out_peak > 6 * pulse_ema) {
            LOG("[pulse] f%llu: output peak %.2f at sample %u (recent frames %.3f)\n", (unsigned long long)r->elapsed_frames,
                out_peak, peak_at, pulse_ema);
            for (uint32_t vi = 0; vi < r->voices && vi < 1024; vi++) {
                Voice *v = &r->voice[vi];
                if (pulse_v[vi] < 0.1f * out_peak * 32768) continue;
                ChanState *cs = &r->chst[v->chan_ids[0] % r->voices];
                LOG("[pulse]   v%u: %.0f into mix %d (splitter %d) vol %.3f, filters %d%d (was %d%d) last outputs %.0f / %.0f, "
                    "rate %u pitch %.3f fmt %u\n", vi, pulse_v[vi], pulse_vmix[vi], (int)v->splitter_id, v->volume,
                    v->bq_on[0], v->bq_on[1], v->bq_was[0], v->bq_was[1], cs->bq[0][2], cs->bq[1][2], v->rate, v->pitch,
                    v->fmt);
            }
            for (uint32_t m = 0; m < r->nmix && m < 256; m++)
                if (pulse_dp[m] != 0 || pulse_mp[m] > 0.1f * out_peak * 32768)
                    LOG("[pulse]   mix %u: peak %.0f, depop %.0f, used %u vol %.3f bufs %u dest %d\n", m, pulse_mp[m],
                        pulse_dp[m], r->mix[m].used, r->mix[m].volume, r->mix[m].bufs, r->mix[m].dest);
        }
        pulse_ema = 0.95f * pulse_ema + 0.05f * out_peak;
    }
}

// The sink's 5.1 (FL FR FC LFE BL BR, SDL's order for 6 channels too) as n interleaved output channels. 2: folded to
// stereo, the center and surrounds at -3 dB and the LFE at -12 dB in both sides. 6: as it is. 8 (SDL's 7.1: FL FR FC
// LFE BL BR SL SR): each surround spread over its back and side speakers at -3 dB, heard between them - about where
// a 5.1 surround speaker stands (the game has no 7.1 mix: the Switch's sink takes 6 channels at most).
// Returns the largest sample before the clamp (over 1: clipped).
static float speaker_layout(const float *s, float *o, int n, uint32_t N) {
    float peak = 0;
    for (uint32_t i = 0; i < N; i++, s += 6, o += n) {
        if (n == 2) {
            o[0] = s[0] + 0.707f * s[2] + 0.251f * s[3] + 0.707f * s[4];
            o[1] = s[1] + 0.707f * s[2] + 0.251f * s[3] + 0.707f * s[5];
        } else {
            for (int c = 0; c < 6; c++) o[c] = s[c];
            if (n == 8) o[4] = o[6] = 0.707f * s[4], o[5] = o[7] = 0.707f * s[5];
        }
        for (int c = 0; c < n; c++) peak = fmaxf(peak, fabsf(o[c])), o[c] = clampf(o[c], -1, 1);
    }
    return peak;
}

// The log: the sound going out over full scale (clipped), at most a line every 10 s with what came since the last -
// a loud burst a player hears ("a sonic boom", issue #107) shows in the log they attach.
static void clip_note(Renderer *r, float peak) {
    static uint64_t last;
    static uint32_t frames;
    static float worst;
    frames++;
    if (peak > worst) worst = peak;
    if (last && r->elapsed_frames < last + 2000) return;
    LOG("[audren] the sound went over full scale (clipped): peak %.2f, %u frame%s of 5 ms over%s\n", worst, frames,
        frames == 1 ? "" : "s", last ? " since the last report" : "");
    last = r->elapsed_frames, frames = 0, worst = 0;
}

// The output's channels for the Speakers setting. Auto: the device's own format - on Windows its speaker setup
// (Sound settings), on PipeWire / PulseAudio the default sink's channels. Asked before the stream opens: those two then
// take the stream's channel count as the device's. 3 to 7 channels (2.1, quad, 6.1...) get the 5.1, which SDL folds
// to the device's layout.
static int out_channels(SDL_AudioDeviceID dev, int *device_ch) {
    SDL_AudioSpec spec;
    int dc = dev && SDL_GetAudioDeviceFormat(dev, &spec, NULL) ? spec.channels : 0;
    if (device_ch) *device_ch = dc;
    switch (g_settings.speakers) {
    case SPEAKERS_STEREO: return 2;
    case SPEAKERS_51: return 6;
    case SPEAKERS_71: return 8;
    }
    return dc >= 8 ? 8 : dc >= 3 ? 6 : 2;
}

static const char *layout_name(int ch) { return ch == 8 ? "7.1" : ch == 6 ? "5.1" : ch == 2 ? "stereo" : "?"; }

// For the Audio tab: the channels the game's sound goes out on now and the output device's (0: no sound output).
static int g_out_ch, g_device_ch;
int audio_output_channels(int *device_ch) {
    if (device_ch) *device_ch = g_device_ch;
    return g_out_ch;
}

// Output gain: menu volume times LARECOMP_AUDIO_GAIN (applied live).
static void apply_gain(SDL_AudioStream *st) {
    static double env = -1;
    if (env < 0) env = getenv("LARECOMP_AUDIO_GAIN") ? atof(getenv("LARECOMP_AUDIO_GAIN")) : 1.0;
    float g = (float)(env * g_settings.volume);
    if (st && SDL_GetAudioStreamGain(st) != g) SDL_SetAudioStreamGain(st, g);
}

// The Audio tab's level meter: each output channel's peak and loudness (RMS) as heard, after the volume, since the last
// time it was asked for (at most the last 100 ms). Returns the channels; 0: no sound went out since.
static pthread_mutex_t g_lv_lock = PTHREAD_MUTEX_INITIALIZER;
static float g_lv_peak[8];
static double g_lv_sum[8];
static uint32_t g_lv_n;
static int g_lv_ch;
static void levels_note(const float *o, int ch, uint32_t N, float gain) {
    if (ch < 1 || ch > 8) return;
    pthread_mutex_lock(&g_lv_lock);
    if (ch != g_lv_ch || g_lv_n >= 4800) memset(g_lv_peak, 0, sizeof g_lv_peak), memset(g_lv_sum, 0, sizeof g_lv_sum), g_lv_n = 0;
    g_lv_ch = ch;
    for (uint32_t i = 0; i < N; i++)
        for (int c = 0; c < ch; c++) {
            float v = fminf(fabsf(o[i * ch + c]) * gain, 1);  // (over full scale: the device clips it)
            g_lv_sum[c] += (double)v * v, g_lv_peak[c] = fmaxf(g_lv_peak[c], v);
        }
    g_lv_n += N;
    pthread_mutex_unlock(&g_lv_lock);
}
int audio_levels(float peak[8], float rms[8]) {
    pthread_mutex_lock(&g_lv_lock);
    int ch = g_lv_n ? g_lv_ch : 0;
    for (int c = 0; c < ch; c++) peak[c] = g_lv_peak[c], rms[c] = (float)sqrt(g_lv_sum[c] / g_lv_n);
    memset(g_lv_peak, 0, sizeof g_lv_peak), memset(g_lv_sum, 0, sizeof g_lv_sum), g_lv_n = 0;
    pthread_mutex_unlock(&g_lv_lock);
    return ch;
}

// (32-bit float at 48 kHz; more than 2 channels in SDL's order - FL FR FC LFE BL BR [SL SR] - which players assume)
static void wav_header(FILE *f, int ch, uint32_t bytes) {
    uint32_t h[11] = {0x46464952, 36 + bytes, 0x45564157, 0x20746d66, 16, 0x0003 | (uint32_t)ch << 16, 48000,
                      48000 * 4 * (uint32_t)ch, (uint32_t)(4 * ch) | 32u << 16, 0x61746164, bytes};
    fseek(f, 0, SEEK_SET);
    fwrite(h, 4, 11, f);
    fseek(f, 0, SEEK_END);
}

// The stream's channels for the Speakers setting, when it has changed or (Auto) the device has: the default device
// changed - headphones plugged in - or its speaker setup did. Data already queued plays out in its own format.
static void renderer_speakers(Renderer *r) {
    int dc, ch = out_channels(SDL_GetAudioStreamDevice(r->stream), &dc);
    g_device_ch = dc;
    if (ch == r->out_ch) return;
    SDL_AudioSpec spec = {SDL_AUDIO_F32, ch, (int)r->sample_rate};
    if (!SDL_SetAudioStreamFormat(r->stream, &spec, NULL)) {
        LOG("[audren] speakers %s: %s\n", layout_name(ch), SDL_GetError());
        return;
    }
    LOG("[audren] speakers now %s (device: %d channels)\n", layout_name(ch), dc);
    r->out_ch = g_out_ch = ch;
}

// The log's account of the music (issue #210, "music went fully off": the log couldn't say whether the game had stopped
// it, turned it down or left it without data). Streamed sounds - voices fed 64 KB at a time: the music and long ambient
// tracks - are named as they start, pause, run out of data and end, and every 30 s come with their volumes, the other
// sounds playing and the output's level.
enum { SW_OFF, SW_ON, SW_PAUSED, SW_DRY };
static const char *stream_volume(const Renderer *r, const Voice *v, char b[32]) {  // (into its loudest channel)
    if (v->mix_id < 0 || v->mix_id >= (int32_t)r->nmix) return "volume set by a splitter";
    float most = 0;
    for (int k = 0; k < MIXBUF_MAX; k++) most = fmaxf(most, fabsf(r->chres[v->chan_ids[0] % r->voices].mix[k]));
    snprintf(b, 32, "volume %.3f", most * v->volume);
    return b;
}

static void stream_watch(Renderer *r, const float *sink) {  // (after each frame, r->lock held)
    static uint8_t was[1024];
    static uint16_t dry[1024];
    static double sum;
    static float peak;
    static uint64_t last;
    static int lines;
    static const char *const says[4] = {"ended", "playing", "paused", "out of data"};
    for (uint32_t i = 0; i < r->sample_count * 6; i++) sum += (double)sink[i] * sink[i], peak = fmaxf(peak, fabsf(sink[i]));
    char b[4][160] = {"", "", "", ""}, vol[32];
    int others = 0;
    for (uint32_t i = 0; i < r->voices && i < 1024; i++) {
        const Voice *v = &r->voice[i];
        int st = SW_OFF;
        if (v->in_use && v->parts >= 2) {
            dry[i] = v->played || v->play_state != 0 ? 0 : dry[i] < 1000 ? dry[i] + 1 : dry[i];
            st = v->play_state == 0 ? dry[i] >= 20 ? SW_DRY : SW_ON : v->play_state == 3 ? SW_PAUSED : SW_OFF;  // (0.1 s)
        } else if (v->in_use && v->played) {
            others++;
        }
        if (st == was[i]) continue;
        was[i] = (uint8_t)st;
        size_t n = strlen(b[st]);
        snprintf(b[st] + n, sizeof b[st] - n, st == SW_OFF ? " v%u" : " v%u (%s)", i, stream_volume(r, v, vol));
    }
    for (int k = 0; k < 4; k++)
        if (b[k][0] && lines++ < 40) LOG("[audio] %.1f s, streamed sound %s:%s\n", r->elapsed_frames / 200.0, says[k], b[k]);
    if (r->elapsed_frames - last < 6000) return;
    char s[400] = "";
    int streams = 0;
    for (uint32_t i = 0; i < r->voices && i < 1024; i++)
        if (was[i]) {
            size_t n = strlen(s);
            snprintf(s + n, sizeof s - n, "%s v%u %s, %s", streams++ ? ";" : ":", i, says[was[i]], stream_volume(r, &r->voice[i], vol));
        }
    double rms = sqrt(sum / (double)((r->elapsed_frames - last) * r->sample_count * 2));  // (a stereo pair's worth)
    LOG("[audio] %.1f s: level %.0f dB, peak %.0f dB, %d sounds and %d streamed ones%s\n", r->elapsed_frames / 200.0,
        20 * log10(rms + 1e-6), 20 * log10(peak + 1e-6), others, streams, s);
    last = r->elapsed_frames, sum = 0, peak = 0, lines = 0;
}

// (the kernel's short-stall report, runtime/kernel.c: whether this thread kept going while the game stood still)
_Atomic uint64_t g_audio_ticks;
static void *renderer_tick(void *arg) {
    Renderer *r = arg;
    uint32_t N = r->sample_count;
    float *sink = calloc((size_t)N * 6, sizeof(float)), *out = calloc((size_t)N * 8, sizeof(float));
    float *wav = calloc((size_t)N * 8, sizeof(float));
    uint64_t next = 0;
    struct timespec now;
    int target = 4 * (int)N;  // frames queued ahead of the device: >= 2 device periods
    if (r->stream) {
        SDL_AudioSpec dev;
        int dev_frames = 0;
        if (SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(r->stream), &dev, &dev_frames) && dev_frames > 0) {
            int t = 2 * dev_frames * (int)r->sample_rate / (dev.freq ? dev.freq : 48000) + (int)N;
            if (t > target) target = t;
            LOG("[audren] device %d Hz, %d channels, %d frames/period; queue target %d samples\n", dev.freq,
                dev.channels, dev_frames, target);
        }
    }
    int speakers = g_settings.speakers, since = 0;
    while (!r->quit) {
        if (r->stream) {
            // (the device looked at once a second: a lock each time, and a change can wait that long)
            if (speakers != g_settings.speakers || ++since >= 200) speakers = g_settings.speakers, since = 0, renderer_speakers(r);
            while (SDL_GetAudioStreamQueued(r->stream) / (r->out_ch * (int)sizeof(float)) >= target && !r->quit) {
                struct timespec ts = {0, 1000000};
                nanosleep(&ts, NULL);
            }
        } else {
            clock_gettime(CLOCK_MONOTONIC, &now);
            uint64_t t = now.tv_sec * 1000000000ull + now.tv_nsec;
            if (!next) next = t;
            if (next > t) { struct timespec ts = {0, (long)(next - t)}; nanosleep(&ts, NULL); }
            next += (uint64_t)N * 1000000000ull / r->sample_rate;
        }
        pthread_mutex_lock(&r->lock);
        bool playing = r->state == 0;
        if (playing) {
            render_frame(r, sink);
            r->elapsed_frames++;
            stream_watch(r, sink);
        } else {
            memset(sink, 0, (size_t)N * 6 * sizeof(float));
        }
        pthread_mutex_unlock(&r->lock);
        if (r->stream) {
            float peak = speaker_layout(sink, out, r->out_ch, N);
            if (peak > 1.0f && playing) clip_note(r, peak);
            apply_gain(r->stream);
            levels_note(out, r->out_ch, N, SDL_GetAudioStreamGain(r->stream));
            SDL_PutAudioStreamData(r->stream, out, (int)(N * r->out_ch * sizeof(float)));
        }
        if (r->wav && playing) {
            int bytes = (int)(N * r->wav_ch * sizeof(float));
            float peak = speaker_layout(sink, wav, r->wav_ch, N);
            if (peak > 1.0f && !r->stream) clip_note(r, peak);  // (a muted test run's recording)
            fwrite(wav, 1, bytes, r->wav);
            r->wav_bytes += bytes;
            if ((r->elapsed_frames & 255) == 0) { wav_header(r->wav, r->wav_ch, r->wav_bytes); fflush(r->wav); }
        }
        pthread_mutex_lock(&g_klock);
        kernel_signal(r->event);
        pthread_mutex_unlock(&g_klock);
        g_audio_ticks++;
    }
    free(sink), free(out), free(wav);
    return NULL;
}

static void update_voice(Renderer *r, Voice *v, const uint8_t *p, uint8_t *out) {
    uint8_t is_new = p[8];
    if (is_new) {
        memset(v, 0, sizeof *v);
        v->play_state = 1;
        v->mix_id = -1;
        v->splitter_id = 0xFFFFFFFF;
        for (int i = 0; i < WB_COUNT; i++) v->wb[i].sent = 1;
        v->is_new = 1;
    }
    v->in_use = 1;
    uint8_t ps = p[10];
    if (ps == 0) v->play_state = 0;
    else if (ps == 1) { if (v->play_state != 1) v->play_state = 2; }
    else if (ps == 2) v->play_state = 3;
    v->fmt = p[11];
    memcpy(&v->rate, p + 12, 4);
    uint32_t ch;
    memcpy(&ch, p + 24, 4);
    v->chans = ch > 6 ? 6 : (uint8_t)ch;
    memcpy(&v->pitch, p + 28, 4);
    memcpy(&v->volume, p + 32, 4);
    memcpy(&v->wb_count, p + 60, 4);
    memcpy(&v->ds_addr, p + 72, 8);
    memcpy(&v->mix_id, p + 88, 4);
    memcpy(&v->splitter_id, p + 92, 4);
    memcpy(v->chan_ids, p + 320, 24);
    v->flush += p[345];
    memcpy(&v->behaviour, p + 348, 2);
    if (p[344]) v->drop = 0;
    for (int f = 0; f < 2; f++) {  // BiquadFilterParameter: enable, reserved, s16 numerator[3], denominator[2] (Q14)
        const uint8_t *b = p + 36 + f * 12;
        if (b[0] && !v->bq_on[f]) {
            v->bq_reset[f] = 1;
            if (getenv("LARECOMP_AUDIO_LOG")) {
                int16_t k[5];
                memcpy(k, b + 2, 10);
                LOG("[audren] v%ld biquad%d on: %d %d %d / %d %d\n", (long)(v - r->voice), f, k[0], k[1], k[2], k[3], k[4]);
            }
        }
        int16_t c[5];
        memcpy(c, b + 2, 10);
        if (g_pulse > 0 && b[0] && v->bq_on[f] && memcmp(c, v->bq_q[f], sizeof c)) {  // (LARECOMP_AUDIO_PULSE)
            const double *st = r->chst[v->chan_ids[0] % r->voices].bq[f];
            LOG("[pulse] f%llu v%ld filter %d now %d %d %d / %d %d (was %d %d %d / %d %d; last outputs %.0f %.0f)\n",
                (unsigned long long)r->elapsed_frames, (long)(v - r->voice), f, c[0], c[1], c[2], c[3], c[4], v->bq_q[f][0],
                v->bq_q[f][1], v->bq_q[f][2], v->bq_q[f][3], v->bq_q[f][4], st[2], st[3]);
        }
        v->bq_on[f] = b[0];
        if (b[0] && (memcmp(c, v->bq_q[f], sizeof c) || v->bq_reset[f])) {
            memcpy(v->bq_q[f], c, sizeof c);
            biquad_coefs(v->bq[f], c);
        }
    }
    ChanState *cs0 = &r->chst[v->chan_ids[0] % r->voices];
    if (is_new)
        for (int c = 0; c < v->chans; c++) memset(r->chst[v->chan_ids[c] % r->voices].valid, 0, WB_COUNT);
    for (int i = 0; i < WB_COUNT; i++) {
        const uint8_t *w = p + 96 + i * 0x38;
        WaveBuf *wb = &v->wb[i];
        if (!cs0->valid[i] && wb->sent) wb->addr = 0;
        if (!w[26]) {  // !SentToServer: a new buffer for the DSP
            memcpy(&wb->addr, w, 8);
            memcpy(&wb->size, w + 8, 8);
            memcpy(&wb->start, w + 16, 4);
            memcpy(&wb->end, w + 20, 4);
            wb->loop = w[24];
            wb->eos = w[25];
            if (!wb->eos && !wb->loop) v->parts++;
            memcpy(&wb->loop_count, w + 28, 4);
            memcpy(&wb->ctx, w + 32, 8);
            memcpy(&wb->loop_start, w + 48, 4);
            memcpy(&wb->loop_end, w + 52, 4);
            if ((r->revision >> 24) - '0' < 8) {  // WaveBuffer version 1: loop forever over [start, end)
                wb->loop_count = -1;
                wb->loop_start = wb->loop_end = 0;
            }
            wb->sent = 0;
            static int dumped;
            if (getenv("LARECOMP_AUDIO_DUMPWB") && !dumped && wb->size > 0x100000 && v->fmt == 6 && v->ds_addr) {
                dumped = 1;
                FILE *f = fopen("build/wb_dump.bin", "wb");
                if (f) {
                    uint32_t hdr[4] = {(uint32_t)wb->size, wb->start, wb->end, (uint32_t)(wb->ctx != 0)};
                    fwrite(hdr, 4, 4, f);
                    fwrite((const void *)(uintptr_t)v->ds_addr, 1, 32, f);
                    int16_t ctx[3] = {0};
                    if (wb->ctx) memcpy(ctx, (const void *)(uintptr_t)wb->ctx, 6);
                    fwrite(ctx, 2, 3, f);
                    fwrite((const void *)(uintptr_t)wb->addr, 1, wb->size, f);
                    fclose(f);
                    LOG("[audren] dumped wave buffer %llx (%llx bytes) ds %llx ctx %d %d %d\n", (unsigned long long)wb->addr,
                        (unsigned long long)wb->size, (unsigned long long)v->ds_addr, ctx[0], ctx[1], ctx[2]);
                }
            }
            static int vlog = -1;
            if (vlog < 0) vlog = getenv("LARECOMP_AUDIO_LOG") ? 1 : 0;
            if (vlog)
                LOG("[audren] f%llu v%ld wb%d fmt %u rate %u ch %u pitch %.3f vol %.3f mix %d res %u addr %llx size %llx "
                    "[%u,%u) loop %u/%d eos %u ctx %llx ds %llx\n", (unsigned long long)r->elapsed_frames,
                    (long)(v - r->voice), i, v->fmt, v->rate, v->chans, v->pitch, v->volume, v->mix_id, v->chan_ids[0],
                    (unsigned long long)wb->addr, (unsigned long long)wb->size, wb->start, wb->end, wb->loop,
                    wb->loop_count, wb->eos, (unsigned long long)wb->ctx, (unsigned long long)v->ds_addr);
            if (vlog && v->ds_addr) {
                const int16_t *k = (const int16_t *)(uintptr_t)v->ds_addr;
                LOG("[audren]   coefs v%ld:", (long)(v - r->voice));
                for (int j = 0; j < 19; j++) LOG(" %d", k[j]);
                LOG("\n");
            }
        }
    }
    // VoiceOutStatus
    if (is_new || v->is_new) {
        memset(out, 0, 0x10);
    } else {
        memcpy(out, &cs0->played, 8);
        memcpy(out + 8, &cs0->consumed, 4);
        out[12] = v->drop;
    }
}

static void update_mix(Renderer *r, const uint8_t *p, int id) {
    if (id < 0 || (uint32_t)id >= r->nmix) return;
    Mix *m = &r->mix[id];
    Mix old = *m;
    memcpy(&m->volume, p, 4);
    memcpy(&m->bufs, p + 8, 4);
    if (m->bufs > MIXBUF_MAX) m->bufs = MIXBUF_MAX;
    m->used = p[12];
    memcpy(&m->dest, p + 0x924, 4);
    memcpy(&m->dest_splitter, p + 0x928, 4);
    memcpy(m->vol, p + 0x24, sizeof m->vol);
    if (!m->buf) m->buf = calloc(MIXBUF_MAX * r->sample_count, sizeof(float));
    // (logged when its routing changes - the game updates its mixes all through play - or, with LARECOMP_AUDIO_LOG,
    // its gains by more than 0.05)
    static float logged_vol[256], logged_sum[256];
    static int vlog = -1;
    if (vlog < 0) vlog = getenv("LARECOMP_AUDIO_LOG") ? 1 : 0;
    float sum = 0;
    for (int i = 0; i < MIXBUF_MAX * MIXBUF_MAX; i++) sum += fabsf(m->vol[i]);
    int gains = vlog && id < 256 && (fabsf(m->volume - logged_vol[id]) > 0.05f || fabsf(sum - logged_sum[id]) > 0.05f);
    if (old.buf && old.used == m->used && old.bufs == m->bufs && old.dest == m->dest && old.dest_splitter == m->dest_splitter &&
        !gains)
        return;
    if (id < 256) logged_vol[id] = m->volume, logged_sum[id] = sum;
    LOG("[audren] f%llu mix %d used %u vol %.3f bufs %u dest %d splitter %d:", (unsigned long long)r->elapsed_frames, id,
        m->used, m->volume, m->bufs, m->dest, (int)m->dest_splitter);
    for (int i = 0; i < MIXBUF_MAX * MIXBUF_MAX; i++)
        if (m->vol[i] != 0) LOG(" %d>%d=%.3f", i / MIXBUF_MAX, i % MIXBUF_MAX, m->vol[i]);
    LOG("\n");
}

static uint32_t rd32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }

// The splitter section carries what changed since the last update: a header ('SNDH', info count, destination count;
// 0x20 bytes), the infos ('SNDI', id, sample rate, n, n destination ids, 12 bytes more), then the destinations
// ('SNDD', id, 24 volumes, mix, used; 0x70 bytes).
static void update_splitters(Renderer *r, const uint8_t *p, const uint8_t *end) {
    if (p + 0x20 > end || rd32(p) != 0x48444E53) return;
    static int vlog = -1, warned;
    if (vlog < 0) vlog = getenv("LARECOMP_AUDIO_LOG") ? 1 : 0;
    uint32_t ninfo = rd32(p + 4), ndest = rd32(p + 8);
    p += 0x20;
    for (uint32_t i = 0; i < ninfo; i++) {
        uint32_t n = p + 0x1C <= end ? rd32(p + 12) : 0;
        if (p + 0x1C > end || rd32(p) != 0x49444E53 || n > r->split_dests || p + 0x1C + 4ull * n > end) {
            if (!warned++) LOG("[audren] splitter info %u of %u unreadable\n", i, ninfo);
            return;
        }
        uint32_t id = rd32(p + 4);
        if (id < r->splitters) {
            Splitter *s = &r->spl[id];
            if (n > s->cap) s->dest = realloc(s->dest, n * 4), s->cap = n;
            memcpy(s->dest, p + 0x10, n * 4);
            s->n = n;
            if (vlog) {
                LOG("[audren] f%llu splitter %u:", (unsigned long long)r->elapsed_frames, id);
                for (uint32_t k = 0; k < n; k++) LOG(" %u", s->dest[k]);
                LOG("\n");
            }
        }
        p += 0x1C + 4 * n;
    }
    for (uint32_t i = 0; i < ndest; i++) {
        if (p + 0x70 > end || rd32(p) != 0x44444E53) {
            if (!warned++) LOG("[audren] splitter destination %u of %u unreadable\n", i, ndest);
            return;
        }
        uint32_t id = rd32(p + 4);
        if (id < r->split_dests) {
            SplitDest *d = &r->sdst[id];
            int32_t old_mix = d->mix;
            uint8_t old_used = d->used;
            memcpy(&d->mix, p + 0x68, 4);
            memcpy(d->vol, p + 8, sizeof d->vol);
            if (!d->used && p[0x6C]) memcpy(d->prev, d->vol, sizeof d->prev);
            d->used = p[0x6C];
            if (vlog && (d->mix != old_mix || d->used != old_used)) {  // (volumes change every frame for 3D sounds)
                LOG("[audren] f%llu destination %u: mix %d used %u:", (unsigned long long)r->elapsed_frames, id, d->mix,
                    d->used);
                for (int k = 0; k < MIXBUF_MAX; k++) if (d->vol[k] != 0) LOG(" %d=%.3f", k, d->vol[k]);
                LOG("\n");
            }
        }
        p += 0x70;
    }
}

// RequestUpdate: input is an UpdateDataHeader + sections; write a matching output.
static void request_update(Renderer *r, IpcReq *req, IpcResp *resp) {
    IpcBuf *in = in_buf(req, 0), *out = out_buf(req, 0);
    if (!in || !out || !in->size || !out->size) return;
    const uint8_t *ip = (const uint8_t *)(uintptr_t)in->addr;
    uint8_t *op = (uint8_t *)(uintptr_t)out->addr;
    const uint32_t *h = (const uint32_t *)ip;
    uint32_t behavior_sz = h[1], pools_sz = h[2], voices_sz = h[3], chans_sz = h[4], effects_sz = h[5];
    uint32_t mixes_sz = h[6], sinks_sz = h[7], perf_sz = h[8];
    {
        // LARECOMP_AUDIO_DUMP=1 (updates 300, 2000, 6000, 12000) or a list of update numbers
        static long dump_at[16] = {-1};
        static long count;
        if (dump_at[0] == -1) {
            const char *e = getenv("LARECOMP_AUDIO_DUMP");
            long def[] = {300, 2000, 6000, 12000};
            memset(dump_at, 0, sizeof dump_at);
            if (e && strchr(e, ','))
                for (int i = 0; i < 16 && *e; i++) { dump_at[i] = strtol(e, (char **)&e, 10); if (*e == ',') e++; }
            else if (e)
                memcpy(dump_at, def, sizeof def);
        }
        count++;
        int dump_now = 0;
        for (int i = 0; i < 16; i++) if (dump_at[i] == count) dump_now = 1;
        if (dump_now) {
            char path[64];
            snprintf(path, sizeof path, "build/audren_in_%ld.bin", count);
            FILE *f = fopen(path, "wb");
            if (f) { fwrite(ip, 1, in->size, f); fclose(f); }
            LOG("[audren] dumped %s (%llu bytes, rev %08x)\n", path, (unsigned long long)in->size, r->revision);
        }
    }
    uint32_t npools = pools_sz / 0x20, nvoices = voices_sz / 0x170, neffects = effects_sz / 0xC0;
    uint32_t nchans = chans_sz / 0x70, nsinks = sinks_sz / 0x140;
    if (nvoices > r->voices) nvoices = r->voices;
    if (nchans > r->voices) nchans = r->voices;
    memset(op, 0, out->size);
    uint32_t *oh = (uint32_t *)op;
    oh[0] = h[0];
    uint32_t o = 0x40;
    pthread_mutex_lock(&r->lock);
    // memory pools: acknowledge attach/detach requests
    const uint8_t *pin = ip + 0x40 + behavior_sz;
    oh[2] = npools * 0x10;
    for (uint32_t i = 0; i < npools && o + 0x10 <= out->size; i++, o += 0x10) {
        uint32_t st = *(const uint32_t *)(pin + i * 0x20 + 0x10);
        *(uint32_t *)(op + o) = st == 4 ? 5 : st == 2 ? 3 : st;
    }
    // voice channel resources
    const uint8_t *cin = pin + pools_sz;
    for (uint32_t i = 0; i < nchans; i++) {
        const uint8_t *c = cin + i * 0x70;
        uint32_t id;
        memcpy(&id, c, 4);
        if (id >= r->voices) continue;
        r->chres[id].used = c[0x64];
        if (c[0x64]) memcpy(r->chres[id].mix, c + 4, sizeof r->chres[id].mix);
    }
    // voices
    const uint8_t *vin = cin + chans_sz;
    oh[3] = r->voices * 0x10;
    for (uint32_t i = 0; i < r->voices; i++) r->voice[i].in_use = 0;
    for (uint32_t i = 0; i < nvoices && o + 0x10 <= out->size; i++, o += 0x10) {
        const uint8_t *v = vin + i * 0x170;
        if (v[9]) update_voice(r, &r->voice[i], v, op + o);
    }
    // effects (not processed): report them as enabled/disabled per request
    const uint8_t *ein = vin + voices_sz;
    oh[5] = neffects * 0x10;
    for (uint32_t i = 0; i < neffects && o + 0x10 <= out->size; i++, o += 0x10) {
        const uint8_t *e = ein + i * 0xC0;
        op[o] = e[2] ? 3 : 4;  // EffectState Enabled / Disabled
        if (i < r->effects) effect_update(&r->fx[i], e);
        static uint32_t seen_types;
        if (e[0] && e[0] < 32 && !(seen_types & (1u << e[0]))) {
            seen_types |= 1u << e[0];
            LOG("[audren] effect type %u used%s: slot %u mix %d enabled %u\n", e[0],
                e[0] >= 2 && e[0] <= 6 ? "" : " (not implemented)", i, *(const int32_t *)(e + 4), e[2]);
        }
        if (e[0] && getenv("LARECOMP_AUDIO_LOG")) {
            static uint8_t last[16][0xC0];
            if (i < 16 && memcmp(last[i], e, 0xC0)) {
                memcpy(last[i], e, 0xC0);
                LOG("[audren] f%llu effect %u:", (unsigned long long)r->elapsed_frames, i);
                for (int k = 0; k < 0x70; k += 4) LOG(" %08x", *(const uint32_t *)(e + k));
                LOG("\n");
            }
        }
    }
    const uint8_t *min = ein + effects_sz;
    if (r->splitters) update_splitters(r, min, ip + in->size);
    // mixes: the section ends right before the sinks
    const uint8_t *sin = ip + h[15] - perf_sz - sinks_sz;
    min = sin - mixes_sz;
    if ((r->revision >> 24) - '0' >= 7 && *(const uint32_t *)min == 0xCAFEBABE) {
        uint32_t n = *(const uint32_t *)(min + 4);
        for (uint32_t i = 0; i < n; i++) {
            const uint8_t *m = min + 0x20 + i * 0x930;
            int32_t id;
            memcpy(&id, m + 16, 4);
            update_mix(r, m, id);
        }
    } else {
        for (uint32_t i = 0; i < mixes_sz / 0x930; i++) update_mix(r, min + i * 0x930, i);
    }
    // sinks
    oh[7] = nsinks * 0x20;
    for (uint32_t i = 0; i < nsinks; i++, o += 0x20) {
        const uint8_t *s = sin + i * 0x140;
        if (s[0] == 1) {  // device sink
            uint8_t was[8] = {r->sink_used, r->sink_inputs};
            memcpy(was + 2, r->sink_input, 6);
            r->sink_used = s[1];
            uint32_t n;
            memcpy(&n, s + 0x20 + 0x100, 4);
            r->sink_inputs = n > 6 ? 6 : n;
            memcpy(r->sink_input, s + 0x124, 6);
            if (was[0] != r->sink_used || was[1] != r->sink_inputs || memcmp(was + 2, r->sink_input, r->sink_inputs))
                LOG("[audren] device sink: used %u, %u channels from final mix buffers %u %u %u %u %u %u\n", r->sink_used,
                    r->sink_inputs, r->sink_input[0], r->sink_input[1], r->sink_input[2], r->sink_input[3],
                    r->sink_input[4], r->sink_input[5]);
        }
    }
    uint64_t elapsed = r->elapsed_frames;
    pthread_mutex_unlock(&r->lock);
    oh[8] = perf_sz ? 0x10 : 0;
    o += oh[8];
    oh[1] = 0xB0;  // behavior / error info
    o += 0xB0;
    oh[10] = 0x10;  // render info: elapsed frame count
    if (o + 0x10 <= out->size) *(uint64_t *)(op + o) = elapsed;
    o += 0x10;
    oh[15] = o;
    (void)resp;
}

static void renderer_open_output(Renderer *r) {
    bool sound = !(getenv("LARECOMP_NO_AUDIO") && strcmp(getenv("LARECOMP_NO_AUDIO"), "0"));
    if (sound && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        LOG("[audren] SDL audio init failed: %s\n", SDL_GetError());
        sound = false;
    }
    int dc;
    r->out_ch = out_channels(sound ? SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK : 0, &dc);
    if (getenv("LARECOMP_AUDIO_WAV")) {  // (muted test runs too: the Speakers setting's channels, Auto = stereo)
        r->wav = fopen(getenv("LARECOMP_AUDIO_WAV"), "wb");
        r->wav_ch = r->out_ch;
        if (r->wav) wav_header(r->wav, r->wav_ch, 0);
    }
    if (!sound) return;
    SDL_AudioSpec spec = {SDL_AUDIO_F32, r->out_ch, (int)r->sample_rate};
    r->stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
    if (!r->stream) { LOG("[audren] SDL audio open failed: %s\n", SDL_GetError()); return; }
    g_out_ch = r->out_ch, g_device_ch = dc;
    LOG("[audren] speakers %s (device: %d channels)\n", layout_name(r->out_ch), dc);
    if (getenv("LARECOMP_AUDIO_GAIN")) SDL_SetAudioStreamGain(r->stream, (float)atof(getenv("LARECOMP_AUDIO_GAIN")));
    SDL_ResumeAudioStreamDevice(r->stream);
}

static void audio_renderer(Service *s, IpcReq *req, IpcResp *resp) {
    Renderer *r = s->state;
    switch (req->cmd) {
    case 0: OUT(uint32_t, 0) = r->sample_rate; resp_size(resp, 4); break;
    case 1: OUT(uint32_t, 0) = r->sample_count; resp_size(resp, 4); break;
    case 2: OUT(uint32_t, 0) = r->mix_buffers; resp_size(resp, 4); break;
    case 3: OUT(uint32_t, 0) = r->state; resp_size(resp, 4); break;
    case 4: case 10: request_update(r, req, resp); break;
    case 5: r->state = 0; break;
    case 6: r->state = 1; break;
    case 7: resp->copy_handles[resp->ncopy++] = r->event_r; break;
    case 8: break;
    case 9: OUT(uint32_t, 0) = 100; resp_size(resp, 4); break;
    default: LOG("[audren] IAudioRenderer cmd %u (ok)\n", req->cmd);
    }
}

static uint32_t new_event_handle(void) {
    uint32_t w, r;
    kernel_create_event_pair(&w, &r);
    return r;
}

static void audio_device(Service *s, IpcReq *req, IpcResp *resp) {
    (void)s;
    switch (req->cmd) {
    case 0: case 6: {  // ListAudioDeviceName(Auto)
        IpcBuf *b = out_buf(req, 0);
        if (b && b->size >= 0x100) strcpy((char *)(uintptr_t)b->addr, "AudioTvOutput");
        OUT(uint32_t, 0) = 1;
        resp_size(resp, 4);
        break;
    }
    case 3: case 10: {  // GetActiveAudioDeviceName(Auto)
        IpcBuf *b = out_buf(req, 0);
        if (b && b->size) strncpy((char *)(uintptr_t)b->addr, "AudioTvOutput", b->size);
        break;
    }
    case 4: case 11: case 12: resp->copy_handles[resp->ncopy++] = new_event_handle(); break;
    // GetActiveChannelCount: 6 on surround speakers, as a Switch tells a game on a 5.1 TV (MPR asks once at boot and
    // mixes the same 5.1 either way - its sink takes six channels; checked 2026-11-06)
    case 5: OUT(uint32_t, 0) = g_out_ch >= 6 ? 6 : 2; resp_size(resp, 4); break;
    case 8: OUT(float, 0) = 1.0f; resp_size(resp, 4); break;
    default: {
        static uint32_t seen;
        if (req->cmd < 32 && !(seen & 1u << req->cmd)) seen |= 1u << req->cmd, LOG("[audren] IAudioDevice cmd %u (ok)\n", req->cmd);
    }
    }
}

typedef struct AudioOut AudioOut;
static void audio_track(Renderer *r, AudioOut *a);

SERVICE("audren:u", audren_u) {
    (void)s;
    switch (req->cmd) {
    case 0: {  // OpenAudioRenderer(params, work size, aruid, pid, transfer mem, process)
        Renderer *r = calloc(1, sizeof *r);
        const uint32_t *p = (const uint32_t *)req->data;
        r->sample_rate = p[0]; r->sample_count = p[1]; r->mix_buffers = p[2]; r->submixes = p[3];
        r->voices = p[4]; r->sinks = p[5]; r->effects = p[6]; r->perf_frames = p[7];
        r->splitters = p[9];
        r->split_dests = p[10];
        r->revision = p[12];
        if (r->splitters > 4096) r->splitters = 4096;
        if (r->split_dests > 65536) r->split_dests = 65536;
        r->spl = calloc(r->splitters ? r->splitters : 1, sizeof(Splitter));
        r->sdst = calloc(r->split_dests ? r->split_dests : 1, sizeof(SplitDest));
        r->state = 1;
        if (r->voices > 1024) r->voices = 1024;
        r->nmix = r->submixes + 1;
        pthread_mutex_init(&r->lock, NULL);
        r->voice = calloc(r->voices, sizeof(Voice));
        r->chres = calloc(r->voices, sizeof(ChanRes));
        r->chst = calloc(r->voices, sizeof(ChanState));
        r->mix = calloc(r->nmix, sizeof(Mix));
        r->fx = calloc(r->effects ? r->effects : 1, sizeof(Effect));
        renderer_open_output(r);
        r->event = kernel_create_event_pair(&r->event_w, &r->event_r);
        pthread_create(&r->thread, NULL, renderer_tick, r);
        audio_track(r, NULL);
        LOG("[audren] renderer %u Hz, %u samples/frame, %u voices, %u mixes, %u mix buffers, %u splitters (%u "
            "destinations), %u effects, rev %.4s\n", r->sample_rate, r->sample_count, r->voices, r->nmix, r->mix_buffers,
            r->splitters, r->split_dests, r->effects, (const char *)&r->revision);
        ipc_return_object(resp, service_new("IAudioRenderer", audio_renderer, r));
        break;
    }
    case 1: OUT(uint64_t, 0) = 0x1000000; resp_size(resp, 8); break;  // GetWorkBufferSize: 16 MB
    case 2: case 4: ipc_return_object(resp, service_new("IAudioDevice", audio_device, NULL)); break;
    default: LOG("[audren] cmd %u (ok)\n", req->cmd);
    }
}

// ------------------------------------------------------------------ audout (buffers released in real time)
typedef struct AudioOut {
    uint32_t rate, channels, state;
    uint64_t tags[64], sizes[64], datas[64];
    SDL_AudioStream *stream;
    FILE *wav;
    uint32_t wav_bytes;
    int queued, released_n;
    uint64_t released[64];
    uint32_t ev_r, ev_w;
    KEvent *event;
    uint64_t played;
    pthread_mutex_t lock;
    pthread_t thread;
    volatile bool quit;  // reboot (audio_reset)
} AudioOut;

// Every renderer / audio out of this boot: a reboot stops their threads (they read guest memory and signal this
// boot's kernel events) and closes their output streams.
static Renderer *g_rens[8];
static AudioOut *g_outs[8];
static pthread_mutex_t g_track_lock = PTHREAD_MUTEX_INITIALIZER;
static void audio_track(Renderer *r, AudioOut *a) {
    pthread_mutex_lock(&g_track_lock);
    for (int i = 0; i < 8; i++) {
        if (r && !g_rens[i]) { g_rens[i] = r; r = NULL; }
        if (a && !g_outs[i]) { g_outs[i] = a; a = NULL; }
    }
    pthread_mutex_unlock(&g_track_lock);
}

static void audout_free(AudioOut *a) {
    a->quit = true;
    pthread_join(a->thread, NULL);
    if (a->stream) SDL_DestroyAudioStream(a->stream);
    if (a->wav) fclose(a->wav);
    free(a);
}

// The game closes its IAudioOut after every movie (the title's attract loop opens one per showing): stop the
// thread and the output stream then, or each showing leaves both running and fills g_outs.
static void audout_close(Service *s) {
    AudioOut *a = s->state;
    bool mine = false;
    pthread_mutex_lock(&g_track_lock);
    for (int i = 0; i < 8; i++) if (g_outs[i] == a) { g_outs[i] = NULL; mine = true; }
    pthread_mutex_unlock(&g_track_lock);
    if (!mine) return;  // (a reboot already closed it)
    s->state = NULL;
    audout_free(a);
    LOG("[audout] closed\n");
}

RT_ON_RESET(audio_reset) {
    int n = 0;
    for (int i = 0; i < 8; i++) {
        Renderer *r = g_rens[i];
        if (r) {
            r->quit = true;
            pthread_join(r->thread, NULL);
            if (r->stream) SDL_DestroyAudioStream(r->stream);
            if (r->wav) { wav_header(r->wav, r->wav_ch, r->wav_bytes); fclose(r->wav); }
            for (uint32_t m = 0; m < r->nmix; m++) free(r->mix[m].buf);
            for (uint32_t s = 0; s < r->splitters; s++) free(r->spl[s].dest);
            free(r->voice), free(r->chres), free(r->chst), free(r->mix), free(r->fx);  // (reverb delay lines leak)
            free(r->spl), free(r->sdst);
            free(r);
            g_rens[i] = NULL;
            n++;
        }
        if (g_outs[i]) { audout_free(g_outs[i]); g_outs[i] = NULL; n++; }
    }
    LOG("[audio] reboot: %d outputs closed\n", n);
}

// Buffers are copied into an SDL stream and released once the stream has drained below its target, so the
// stream plays the role of the hardware queue. Without a device, buffers are released in real time.
static void *audout_thread(void *arg) {
    AudioOut *a = arg;
    uint32_t ch = a->channels ? a->channels : 2;
    int target = 0;
    if (a->stream) {
        SDL_AudioSpec dev;
        int dev_frames = 0;
        if (!SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(a->stream), &dev, &dev_frames) || dev_frames <= 0)
            dev_frames = 1024;
        target = 2 * dev_frames * 2 * (int)ch;  // bytes of s16 at the source rate (close enough at 48 kHz)
    }
    while (!a->quit) {
        pthread_mutex_lock(&a->lock);
        uint64_t size = 0, tag = 0, data = 0;
        if (a->state == 0 && a->queued) { size = a->sizes[0]; tag = a->tags[0]; data = a->datas[0]; }
        pthread_mutex_unlock(&a->lock);
        if (!size) { struct timespec ts = {0, 1000000}; nanosleep(&ts, NULL); continue; }
        uint64_t frames = size / (2 * ch);
        if (a->stream) {
            apply_gain(a->stream);
            if (data) SDL_PutAudioStreamData(a->stream, (const void *)(uintptr_t)data, (int)size);
            while (SDL_GetAudioStreamQueued(a->stream) > target && !a->quit) { struct timespec ts = {0, 1000000}; nanosleep(&ts, NULL); }
        } else {
            uint64_t ns = frames * 1000000000ull / (a->rate ? a->rate : 48000);
            struct timespec ts = {(time_t)(ns / 1000000000ull), (long)(ns % 1000000000ull)};
            nanosleep(&ts, NULL);
        }
        if (a->wav && data) { fwrite((const void *)(uintptr_t)data, 1, size, a->wav); a->wav_bytes += (uint32_t)size; }
        pthread_mutex_lock(&a->lock);
        if (a->queued && a->tags[0] == tag) {
            if (a->released_n < 64) a->released[a->released_n++] = a->tags[0];
            memmove(a->tags, a->tags + 1, (a->queued - 1) * 8);
            memmove(a->sizes, a->sizes + 1, (a->queued - 1) * 8);
            memmove(a->datas, a->datas + 1, (a->queued - 1) * 8);
            a->queued--;
            a->played += frames;
        }
        pthread_mutex_unlock(&a->lock);
        pthread_mutex_lock(&g_klock);
        kernel_signal(a->event);
        pthread_mutex_unlock(&g_klock);
    }
    return NULL;
}

static void audio_out(Service *s, IpcReq *req, IpcResp *resp) {
    AudioOut *a = s->state;
    if (getenv("LARECOMP_AUDIO_LOG") && req->cmd != 3 && req->cmd != 7) {
        IpcBuf *ob = out_buf(req, 0);
        LOG("[audout] cmd %u out %llx/%llx\n", req->cmd, ob ? (unsigned long long)ob->addr : 0ull,
            ob ? (unsigned long long)ob->size : 0ull);
    }
    switch (req->cmd) {
    case 0: OUT(uint32_t, 0) = a->state; resp_size(resp, 4); break;   // GetAudioOutState
    case 1: a->state = 0; break;                                      // Start
    case 2: a->state = 1; break;                                      // Stop
    case 3: case 7: {  // AppendAudioOutBuffer(tag) <- AudioOutBuffer {next, samples, capacity, size, offset}
        IpcBuf *b = in_buf(req, 0);
        uint64_t tag = IN(uint64_t, 0);
        uint64_t size = b && b->size >= 0x28 ? ((uint64_t *)(uintptr_t)b->addr)[3] : 0;
        if (getenv("LARECOMP_AUDIO_LOG") && b)
            LOG("[audout] append tag %llx buf %llx size %llx: %llx %llx %llx %llx %llx\n", (unsigned long long)tag,
                (unsigned long long)b->addr, (unsigned long long)b->size, ((unsigned long long *)(uintptr_t)b->addr)[0],
                ((unsigned long long *)(uintptr_t)b->addr)[1], ((unsigned long long *)(uintptr_t)b->addr)[2],
                ((unsigned long long *)(uintptr_t)b->addr)[3], ((unsigned long long *)(uintptr_t)b->addr)[4]);
        pthread_mutex_lock(&a->lock);
        // AudioOutBuffer {next, samples, capacity, size, offset}
        uint64_t data = b && b->size >= 0x28 ? ((uint64_t *)(uintptr_t)b->addr)[1] + ((uint64_t *)(uintptr_t)b->addr)[4] : 0;
        if (a->queued < 64) {
            a->tags[a->queued] = tag;
            a->sizes[a->queued] = size ? size : 4096;
            a->datas[a->queued] = size ? data : 0;
            a->queued++;
        }
        pthread_mutex_unlock(&a->lock);
        break;
    }
    case 4: resp->copy_handles[resp->ncopy++] = a->ev_r; break;  // RegisterBufferEvent
    case 5: case 8: {  // GetReleasedAudioOutBuffers -> tags
        IpcBuf *b = out_buf(req, 0);
        pthread_mutex_lock(&a->lock);
        int n = a->released_n;
        int max = b ? (int)(b->size / 8) : 0;
        if (n > max) n = max;
        if (b && b->size) memset((void *)(uintptr_t)b->addr, 0, b->size);  // SDK reads entry 0 even when n == 0
        for (int i = 0; i < n; i++) ((uint64_t *)(uintptr_t)b->addr)[i] = a->released[i];
        if (getenv("LARECOMP_AUDIO_LOG") && n) LOG("[audout] released %d (first %llx)\n", n, (unsigned long long)a->released[0]);
        memmove(a->released, a->released + n, (a->released_n - n) * 8);
        a->released_n -= n;
        pthread_mutex_unlock(&a->lock);
        OUT(uint32_t, 0) = (uint32_t)n;
        resp_size(resp, 4);
        break;
    }
    case 6: OUT(uint8_t, 0) = 0; resp_size(resp, 1); break;
    case 9: OUT(uint32_t, 0) = (uint32_t)a->queued; resp_size(resp, 4); break;
    case 10: OUT(uint64_t, 0) = a->played; resp_size(resp, 8); break;
    case 11: OUT(uint8_t, 0) = 1; resp_size(resp, 1); break;
    case 12: break;
    case 13: OUT(float, 0) = 1.0f; resp_size(resp, 4); break;
    default: LOG("[audout] IAudioOut cmd %u (ok)\n", req->cmd);
    }
}

SERVICE("audout:u", audout_u) {
    (void)s;
    switch (req->cmd) {
    case 0: case 2: {  // ListAudioOuts
        IpcBuf *b = out_buf(req, 0);
        if (b && b->size >= 0x100) strcpy((char *)(uintptr_t)b->addr, "DeviceOut");
        OUT(uint32_t, 0) = 1;
        resp_size(resp, 4);
        break;
    }
    case 1: case 3: {  // OpenAudioOut(rate, channels, aruid, name) -> rate, channels, format, state + IAudioOut
        AudioOut *a = calloc(1, sizeof *a);
        a->rate = IN(uint32_t, 0) ? IN(uint32_t, 0) : 48000;
        a->channels = IN(uint16_t, 4) ? IN(uint16_t, 4) : 2;
        if (a->channels != 1 && a->channels != 2 && a->channels != 6) a->channels = 2;
        a->state = 1;
        pthread_mutex_init(&a->lock, NULL);
        a->event = kernel_create_event_pair(&a->ev_w, &a->ev_r);
        if (getenv("LARECOMP_AUDOUT_WAV")) a->wav = fopen(getenv("LARECOMP_AUDOUT_WAV"), "wb");
        if (!(getenv("LARECOMP_NO_AUDIO") && strcmp(getenv("LARECOMP_NO_AUDIO"), "0")) && SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            SDL_AudioSpec spec = {SDL_AUDIO_S16, (int)a->channels, (int)a->rate};
            a->stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
            if (a->stream) {
                if (getenv("LARECOMP_AUDIO_GAIN")) SDL_SetAudioStreamGain(a->stream, (float)atof(getenv("LARECOMP_AUDIO_GAIN")));
                SDL_ResumeAudioStreamDevice(a->stream);
            }
        }
        pthread_create(&a->thread, NULL, audout_thread, a);
        audio_track(NULL, a);
        IpcBuf *b = out_buf(req, 0);
        if (b && b->size) strncpy((char *)(uintptr_t)b->addr, "DeviceOut", b->size);
        OUT(uint32_t, 0) = a->rate;
        OUT(uint32_t, 4) = a->channels;
        OUT(uint32_t, 8) = 2;  // PCM16
        OUT(uint32_t, 12) = 1; // stopped
        resp_size(resp, 16);
        Service *svc = service_new("IAudioOut", audio_out, a);
        svc->on_close = audout_close;
        ipc_return_object(resp, svc);
        LOG("[audout] opened %u Hz, %u ch\n", a->rate, a->channels);
        break;
    }
    default: LOG("[audout] cmd %u (ok)\n", req->cmd);
    }
}
