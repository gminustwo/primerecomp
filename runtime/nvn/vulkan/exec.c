// Executes recorded NVN command lists with Vulkan (a port of LAS Recomp's Metal renderer, since extended).
#include <SDL3/SDL_cpuinfo.h>
#include <SDL3/SDL_timer.h>
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef __linux__
#include <unistd.h>  // (close: gmem_import_dmabuf)
#endif

#include "../../kernel.h"
#include "shaders.h"
#include "vk.h"
#include "../dlss.h"
#include "../fsr.h"
#include "../renderer.h"
#include "../inflate.h"
#include "../../settings.h"

// Global memory as a window onto the heap, placed by gbase (exec.c gmem_info, translate.c maxwell_gmem_window): on
// macOS, where an import's pinned pages count against what the GPU may use at once, only the game's memory pools.
#ifdef __APPLE__
#define GMEM_WINDOW true
#else
#define GMEM_WINDOW false
#endif

// Shaders find global memory through gbase (a window placed anywhere in the heap): on macOS (GMEM_WINDOW), and where
// the heap doesn't fit in one allocation (AMD's Windows driver: 2 GB of the 3.25 GB) - there the window ends at the top
// of the game's memory pools (gmem_want). (test) LARECOMP_VK_GMEM_WINDOW=0 / 1: off / on whatever the device.
static int gmem_nshared;  // (Android) the heap is the GPU's own memory, in this many pieces (vk_heap_share); 0: it isn't
static bool gmem_windowed(void) {
    if (gmem_nshared) return true;
    static _Atomic int on = -1;  // (the shader translators' threads ask too; the device is made before them)
    int v = atomic_load(&on);
    if (v < 0) {
        const char *e = getenv("LARECOMP_VK_GMEM_WINDOW");
        v = e ? atoi(e) != 0 : GMEM_WINDOW || (g_vk.max_alloc && (g_vk.max_alloc & ~0xFFFFull) < HEAP_MAX);
        atomic_store(&on, v);
    }
    return v;
}

// How many windows it takes to reach the whole heap, each of at most gmem_wsize bytes (issues #207, #208): 1 where one
// buffer holds it all, and on macOS (one window that grows). maxwell_gmem_windows: the shaders look an address up in them.
// Fewer where the device binds fewer storage buffers a stage: then the lowest pools stay out of reach.
#define GMEM_PIECE (64ull << 20)  // (what windows start at multiples of; the dma-bufs' size)
static uint64_t gmem_wsize(void) { return g_vk.max_alloc & ~(GMEM_PIECE - 1); }
static int gmem_nwin(void) {
    if (gmem_nshared) return gmem_nshared;
    static _Atomic int num = 0;
    int v = atomic_load(&num);
    if (!v) {
        uint64_t w = gmem_wsize();
        v = 1;
        if (gmem_windowed() && !GMEM_WINDOW && w) {
            uint64_t n = (HEAP_MAX + w - 1) / w, most = g_vk.props.limits.maxPerStageDescriptorStorageBuffers;
            most = most > 4 ? most - 3 : 1;  // (beside them: the compute copy, transform feedback's count)
            if (most > GMEM_WINDOWS_MAX) most = GMEM_WINDOWS_MAX;
            v = (int)(n < most ? n : most);
        }
        atomic_store(&num, v);
    }
    return v;
}

static uint64_t stat_draws, stat_skipped, stat_passes, stat_dispatches, stat_wait_ns, stat_flushes, stat_feedback_copies;
// skipped draws / dispatches by reason (the stats line): compute program not ready, no program, graphics program not
// ready (translation failed or still compiling), topology, pipeline not ready, skip lists
enum { SKIP_CS, SKIP_NOPROG, SKIP_PROG, SKIP_TOPO, SKIP_PIPE, SKIP_LIST, SKIP_N };
static uint64_t stat_skip[SKIP_N];
#define SKIP(r) do { stat_skipped++; stat_skip[r]++; return; } while (0)
static uint64_t stat_upload_bytes;
// LARECOMP_VK_PROF=1: render-thread time per category in the fps log (exec = whole command lists, draw = draw(),
// sets = descriptor sets incl. cbuf copies, vtx = index scan + vertex copies, submit = vkQueueSubmit2)
static int prof = -1;
static uint64_t prof_exec, prof_draw, prof_sets, prof_vtx, prof_submit, prof_pre, prof_key, prof_dyn, prof_tex, prof_up, prof_gpu;
static VkQueryPool prof_qp;  // a timestamp at the start and end of each submission (always: the FPS overlay's GPU time)
static uint64_t gpu_busy_ns;  // those submissions' GPU time, summed
static uint64_t cum_exec, cum_wait, cum_draws, cum_submits;  // (profiling) never reset: hitch log
static uint32_t prof_end_line[4096];  // passes ended, by the exec.c line that ended them (0: submit / present)
uint64_t prof_views_created;  // textures.c vk_image_view cache misses
uint64_t prof_img_ns, prof_view_ns;  // (never reset: the hitch log) textures.c image creation / view creation time
uint64_t prof_up_ns = ~0ull;  // textures.c upload checks (~0: profiling off)
#define PROF_T0() uint64_t prof_t0_ = prof ? SDL_GetTicksNS() : 0
#define PROF_ADD(v) do { if (prof) v += SDL_GetTicksNS() - prof_t0_; } while (0)
static _Atomic int stat_compiles;
static uint64_t op_counts[CMD_COUNT];
bool g_debug_frame;
static char stats_text[2048];
void vk_collect_dead(void);

// ================================================================== submissions
// A submission = optional upload command buffer + the main one, signalling the timeline with its number.
#define SUBS 8
typedef struct {
    VkCommandBuffer main, upload;
    bool main_begun, upload_begun, ts;  // ts: GPU timestamps written (profiling)
    uint64_t seq;
    VkDescriptorPool pools[16];
    uint32_t pool_has[16][8];  // (of each descriptor type: vk_alloc_set)
    int npools, cur_pool;
} Sub;
static Sub subs[SUBS];
static int cur_sub;
static void ss_forget(void);
static uint64_t submit_seq;  // last submitted
static pthread_mutex_t seq_lock = PTHREAD_MUTEX_INITIALIZER;
static bool in_pass;

uint64_t vk_completed_seq(void) {
    uint64_t v = 0;
    vkGetSemaphoreCounterValue(g_vk.dev, g_vk.timeline, &v);
    return v;
}

// (LARECOMP_VK_PROF) waits on the GPU by cause: the caller names it in wait_why just before waiting
static __thread const char *wait_why;
static struct { const char *why; uint64_t ns, n; } wait_tab[12];
static pthread_mutex_t wait_tab_lock = PTHREAD_MUTEX_INITIALIZER;
static void wait_account(uint64_t ns) {
    const char *why = wait_why ? wait_why : "other";
    wait_why = NULL;
    pthread_mutex_lock(&wait_tab_lock);
    for (int i = 0; i < 12; i++)
        if (!wait_tab[i].why || wait_tab[i].why == why) { wait_tab[i].why = why; wait_tab[i].ns += ns; wait_tab[i].n++; break; }
    pthread_mutex_unlock(&wait_tab_lock);
}

static void cq_resolve_done(uint64_t done);

static __thread uint64_t t_gpu_wait_ns;  // this thread's time waiting for the GPU (vk_pace_frame: not work)

void vk_wait_seq(uint64_t seq) {
    if (!seq) { wait_why = NULL; return; }
    VkSemaphoreWaitInfo wi = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, .semaphoreCount = 1, .pSemaphores = &g_vk.timeline,
                              .pValues = &seq};
    uint64_t t0 = SDL_GetTicksNS();
    VkResult r = vkWaitSemaphores(g_vk.dev, &wi, 10ull * 1000000000ull);
    stat_wait_ns += SDL_GetTicksNS() - t0;
    t_gpu_wait_ns += SDL_GetTicksNS() - t0;
    cum_wait += SDL_GetTicksNS() - t0;
    wait_account(SDL_GetTicksNS() - t0);
    if (r == VK_TIMEOUT) LOG("[vk] GPU did not finish submission %llu within 10 s (device lost?)\n", (unsigned long long)seq);
    else if (r == VK_SUCCESS) cq_resolve_done(seq);  // (the game reads its timing counters after waiting)
    else {
        vk_device_fault_report();
        FATAL("vkWaitSemaphores: %d (device lost)\n", r);
    }
}

uint64_t vk_pending_seq(void) { return submit_seq + 1; }

// (test) LARECOMP_TEST_GPU_WAIT_MS=<ms>: each frame waits that long more for "the GPU" (device.c vk_frame_begin, from
// frame 2600) - what a display that holds the GPU's work does with V-Sync on, as a 59.95 Hz one did in issue #151
void vk_test_gpu_wait(uint64_t frame) {
    static long ms = -1;
    if (ms < 0) ms = getenv("LARECOMP_TEST_GPU_WAIT_MS") ? atol(getenv("LARECOMP_TEST_GPU_WAIT_MS")) : 0;
    if (ms <= 0 || frame < 2600) return;
    uint64_t t0 = SDL_GetTicksNS();
    SDL_Delay((Uint32)ms);
    t_gpu_wait_ns += SDL_GetTicksNS() - t0;
}

// ---- the game's GPU timing counters (nvnCommandBufferReportCounter, two per frame)
// The game times its GPU work with these and drops to 30 fps when frames look slow. They used to get the host clock
// at translation time, so our command translation counted as GPU time: busy scenes (outdoors, ~400 draws) looked slow
// and the game locked itself at 30 even on fast GPUs, at any resolution. Now each counter also records a GPU
// timestamp at its place in the command stream; once that submission is done (the game waits on its fence before
// reading - on the Switch the GPU writes them too) the GPU time replaces the provisional host value, in the host
// clock's terms (offset calibrated at each resolve: a timestamp can't be later than the moment its submission is seen
// done). LARECOMP_VK_COUNTER=cpu: host clock only; =frozen: one value per presented frame (test); =legacy: the host
// clock in ns instead of GPU ticks, as before (test: reproduces the locked 30).
#define CQ_MAX 64
typedef struct { VkQueryPool pool; uint32_t n; uint64_t seq; uint64_t *out[CQ_MAX]; } CounterQ;
static CounterQ cq[SUBS];
static pthread_mutex_t cq_lock = PTHREAD_MUTEX_INITIALIZER;
static int64_t cq_offset;  // host ns - GPU ns (the smallest seen)
// Counter timestamps are in the Switch GPU's ticks (614.4 MHz): the game converts the difference to ns itself
// (x 625 / 384). Writing ns made every GPU time look 1.63x as long.
static uint64_t ns_to_gpu_ticks(uint64_t ns) { return (uint64_t)((unsigned __int128)ns * 384 / 625); }
static bool cq_calibrated;
static int counter_mode = -1;  // 0 cpu, 1 frozen, 2 gpu
static uint64_t stat_counters_gpu;

static int vk_counter_mode(void) {
    if (counter_mode < 0) {
        const char *e = getenv("LARECOMP_VK_COUNTER");
        counter_mode = e && !strcmp(e, "cpu") ? 0 : e && !strcmp(e, "frozen") ? 1 : e && !strcmp(e, "legacy") ? 3 : 2;
        if (counter_mode == 2 && !g_vk.props.limits.timestampComputeAndGraphics) counter_mode = 0;
    }
    return counter_mode;
}

// ---- frame pacing: the game's own 30 fps mode when we can't hold 60
// The game advances its world one fixed step per frame in its 60 fps mode, and two steps per frame in its 30 fps mode
// (measured: Link walks twice as far per frame there) - so a 60-mode frame that takes 20 ms plays in slow motion, while
// the 30 mode plays at full speed. The game picks its mode from these counters (GPU time per frame), as on the Switch;
// but our frames can be slow for reasons its GPU time doesn't show (command translation, a slower CPU). So each
// presented frame's busy time is measured: the presenting thread's own work (present to present, minus the time it was
// blocked in kernel waits and sleeps - the game waits for vsync through its own threads - and minus its waits for the
// GPU), or the GPU's own work per frame if that's more (timestamps around each submission: our upscaling and
// presentation too, which the game's counters don't see). Never a wait: with V-Sync on (FIFO) the GPU's work queues
// behind the display, so waiting for it is waiting for the display - on a 59.95 Hz display the game, at 60, filled
// the queue and every frame's wait counted as work: "frames don't fit 60", the 30 fps mode with the GPU at 1 ms
// (issue #151; V-Sync off was smooth). When frames don't fit 60 (12 of the last 60 over 16.2 ms), the counters report a frame of at least PACE_SLOW_NS: the game
// takes its 30 fps mode, at full speed. Back to the real times after 2 s with headroom (busy under 13 ms on average,
// at most 2 of the last 60 frames over). The game itself also tries 60 again now and then.
// LARECOMP_PACE=0: off.
#define PACE_SLOW_NS 20000000ull
static float g_frame_ms[3] = {-1, -1, -1};  // game update / render thread / GPU, ms per frame (vk_pace_frame)
void renderer_frame_times(float out[3]) { for (int i = 0; i < 3; i++) out[i] = g_frame_ms[i]; }
extern __thread uint64_t g_blocked_ns;  // kernel.c: this thread's time blocked in waits / sleeps
static bool pace_slow;
static uint64_t stat_pace_over;

void vk_pace_frame(void) {
    static __thread bool perf_core;  // (the game's graphics thread, our command translation in it: platform.h)
    if (!perf_core) perf_core = true, plat_thread_perf_core(PLAT_PERF_RENDER);
    static int on = -1;
    if (on < 0) { const char *e = getenv("LARECOMP_PACE"); on = !e || atoi(e) != 0; }
    static uint64_t last, last_wait;
    static uint8_t over[60];
    static int idx, nover, calm;
    static double avg;  // busy ms, moving average (~20 frames)
    static uint64_t last_gpu_wait, last_gpu_busy;
    static double gpu_avg;  // the GPU's work per frame, ms, averaged over ~8 frames (its timestamps come back late)
    uint64_t now = plat_now_ns(), w = g_blocked_ns, gwait = t_gpu_wait_ns, gbusy = gpu_busy_ns;
    uint64_t p = now - last, wt = w - last_wait, gw = gwait - last_gpu_wait, gb = gbusy - last_gpu_busy;
    bool first = !last;
    last = now, last_wait = w, last_gpu_wait = gwait, last_gpu_busy = gbusy;
    if (first || p > 100000000ull) return;  // (loading, a hitch: not a pace)
    double own = (p > wt + gw ? p - wt - gw : 0) / 1e6;
    gpu_avg = prof_qp ? gpu_avg + (gb / 1e6 - gpu_avg) * 0.125 : 0;
    double busy = own > gpu_avg ? own : gpu_avg;
    avg = avg ? avg + (busy - avg) * 0.05 : busy;
    {   // the FPS overlay / stats line: per frame over half a second - the game's update (game.c), this thread's
        // work (the game's rendering and our command translation, without its waits for the GPU) and the GPU's
        extern uint64_t game_update_busy_ns(void);
        static uint64_t gpu_wait_last, gpu_last, game_last, sum_render, t0;
        static int n;
        uint64_t gw = t_gpu_wait_ns - gpu_wait_last;
        gpu_wait_last = t_gpu_wait_ns;
        sum_render += p > wt + gw ? p - wt - gw : 0;
        n++;
        if (!t0) t0 = now, gpu_last = gpu_busy_ns, game_last = game_update_busy_ns();
        if (now - t0 >= 500000000ull) {
            uint64_t g = game_update_busy_ns();
            g_frame_ms[0] = (float)((double)(g - game_last) / n / 1e6);
            g_frame_ms[1] = (float)((double)sum_render / n / 1e6);
            g_frame_ms[2] = prof_qp ? (float)((double)(gpu_busy_ns - gpu_last) / n / 1e6) : -1;
            t0 = now, gpu_last = gpu_busy_ns, game_last = g, sum_render = 0, n = 0;
        }
    }
    static int log = -1;  // LARECOMP_LOG_PACE=1: each frame's period, vsync wait and busy time
    if (log < 0) log = getenv("LARECOMP_LOG_PACE") != NULL;
    if (log) LOG("[pace] period %.2f blocked %.2f GPU wait %.2f own %.2f GPU %.2f -> busy %.2f ms\n", p / 1e6, wt / 1e6,
                 gw / 1e6, own, gpu_avg, busy);
    int o = busy > 16.2;
    stat_pace_over += o;
    nover += o - over[idx];
    over[idx] = (uint8_t)o;
    idx = (idx + 1) % 60;
    if (!on) return;  // (measured and counted all the same: LARECOMP_LOG_PACE, the stats)
    if (!pace_slow && nover >= 12) {
        pace_slow = true, calm = 0;
        LOG("[pace] frames don't fit 60 fps (%d of the last 60 over 16.2 ms busy): the game's 30 fps mode\n", nover);
    } else if (pace_slow) {
        // headroom: busy well under a 60 fps frame on average, hardly a frame over (single spikes are normal play)
        calm = avg < 13.0 && nover <= 2 ? calm + 1 : 0;
        if (calm >= 120) {
            pace_slow = false, nover = 0;
            memset(over, 0, sizeof over);
            LOG("[pace] 2 s with headroom: back to the game's own choice\n");
        }
    }
}

// a pair's end counter (the 16 bytes after its start) is at least PACE_SLOW_NS after it while pace_slow
static uint64_t pace_end_counter(const uint64_t *start_entry, const uint64_t *entry, uint64_t value) {
    if (!pace_slow || !start_entry || (const uint8_t *)entry - (const uint8_t *)start_entry != 16) return value;
    uint64_t min = start_entry[1] + ns_to_gpu_ticks(PACE_SLOW_NS);
    return value < min ? min : value;
}

static void cq_resolve(int i) {  // (cq_lock held) submission slot i is done: its counters get their GPU times
    CounterQ *q = &cq[i];
    if (!q->n) return;
    uint64_t t[CQ_MAX];
    if (vkGetQueryPoolResults(g_vk.dev, q->pool, 0, q->n, sizeof t, t, 8, VK_QUERY_RESULT_64_BIT) == VK_SUCCESS) {
        double per = g_vk.props.limits.timestampPeriod;
        int64_t cand = (int64_t)plat_now_ns() - (int64_t)((double)t[q->n - 1] * per);
        if (!cq_calibrated || cand < cq_offset) cq_offset = cand, cq_calibrated = true;
        static int log = -1;  // LARECOMP_LOG_COUNTER=1: the host (provisional) and GPU times of each counter
        if (log < 0) log = getenv("LARECOMP_LOG_COUNTER") != NULL;
        for (uint32_t k = 0; k < q->n; k++) {
            uint64_t gpu = ns_to_gpu_ticks((uint64_t)((int64_t)((double)t[k] * per) + cq_offset));
            if (log) LOG("[counter] seq %llu #%u at %llx host %.3f gpu %.3f ms\n", (unsigned long long)q->seq, k,
                         (unsigned long long)(uintptr_t)q->out[k], q->out[k][1] * 625.0 / 384 / 1e6, gpu * 625.0 / 384 / 1e6);
            q->out[k][1] = pace_end_counter(k ? q->out[k - 1] : NULL, q->out[k], gpu);
        }
        stat_counters_gpu += q->n;
    }
    q->n = 0;
}

// ---- the game's occlusion queries (ResetCounter, draws, ReportCounter: SAMPLES_PASSED)
// MPR tests lights (NLightGatherBin) and scene nodes (NHardwareOcclusion) by drawing a proxy between ResetCounter and
// ReportCounter and reading the samples that passed (CGraphicsOcclusionQueryToken_NVN::GetPixelCount). The report
// said 0: everything it tests was hidden. Now a Vulkan occlusion query covers the draws in between - a pass boundary
// ends it and the next pass begins another segment, the report sums them - and the count is written when the
// submission is done. Until then the report holds the previous count for that address (a new one: visible), as the
// game may read it as soon as our early-signalled fence lets it.
#define OQ_MAX 1024
typedef struct { uint64_t *out; uint16_t first, count; } OccRep;
typedef struct { VkQueryPool pool; uint32_t n, nrep; uint64_t seq; OccRep rep[OQ_MAX]; } OccQ;
static OccQ oq[SUBS];
static bool oq_counting, oq_open;  // between ResetCounter and ReportCounter / a query begun in the open pass
static uint32_t oq_first;          // the counting's first query in the slot
static struct { uint64_t *out; uint64_t v; } oq_last[2048];  // previous count per report address
static uint64_t *oq_last_slot(uint64_t *out) {
    uint32_t h = (uint32_t)(((uintptr_t)out >> 3) * 2654435761u) & 2047;
    for (int k = 0; k < 2048; k++, h = (h + 1) & 2047)
        if (oq_last[h].out == out || !oq_last[h].out) { oq_last[h].out = out; return &oq_last[h].v; }
    return &oq_last[0].v;
}
static void oq_resolve(int i) {  // (cq_lock held) slot i is done: its reports get their counts
    OccQ *q = &oq[i];
    static uint64_t r[OQ_MAX];
    if (q->n && vkGetQueryPoolResults(g_vk.dev, q->pool, 0, q->n, sizeof r, r, 8, VK_QUERY_RESULT_64_BIT) != VK_SUCCESS) {
        q->n = q->nrep = 0;
        return;
    }
    for (uint32_t k = 0; k < q->nrep; k++) {
        uint64_t sum = 0;
        for (uint32_t j = 0; j < q->rep[k].count; j++) sum += r[q->rep[k].first + j];
        q->rep[k].out[0] = sum;
        *oq_last_slot(q->rep[k].out) = sum;
    }
    q->n = q->nrep = 0;
}
static void oq_begin_segment(void) {  // (in a pass) start counting the draws that follow
    OccQ *q = &oq[cur_sub];
    if (!oq_counting || oq_open || !in_pass || !q->pool || q->n >= OQ_MAX) return;
    vkCmdBeginQuery(vk_cmd(), q->pool, q->n++, g_vk.occlusion_precise ? VK_QUERY_CONTROL_PRECISE_BIT : 0);
    oq_open = true;
}
static void oq_end_segment(void) {
    if (!oq_open) return;
    vkCmdEndQuery(vk_cmd(), oq[cur_sub].pool, oq[cur_sub].n - 1);
    oq_open = false;
}

// ---- texture -> buffer copies the CPU reads (nvnCommandBufferCopyTextureToBuffer; MPR: the frame's average radiance
// for its exposure, every frame, into a pool of staging buffers it polls with fences - CGameRenderJob::
// FeedLastFrameAverageRadianceBackToGame, CStagingBufferPool::RetrieveLastCompleted). Each copy goes to a readback
// buffer of its own, and its bytes to guest memory once its submission is done (rb_complete: a fence poll or wait that
// sees it done, and every presented frame). Before, the copy flushed and waited for the GPU right away, which held the
// CPU every frame until the GPU had caught up: their times added up (on a Steam Deck CPU + GPU, not the larger).
// LARECOMP_VK_SYNC_READBACK=1: the old way.
#define RB_MAX 32
typedef struct { uint64_t seq, dst, size, cap; VkBuffer buf; VmaAllocation mem; void *ptr; VkImage img; VmaAllocation img_mem; } Readback;
static Readback rb_q[RB_MAX], rb_spare[8];  // pending (in submission order) / done buffers kept for the next copies
static int rb_n, rb_nspare;
static pthread_mutex_t rb_lock = PTHREAD_MUTEX_INITIALIZER;

static void rb_complete(uint64_t done) {
    pthread_mutex_lock(&rb_lock);
    int k = 0;
    for (int i = 0; i < rb_n; i++) {
        Readback *r = &rb_q[i];
        if (r->seq > done) { rb_q[k++] = *r; continue; }
        vmaInvalidateAllocation(g_vk.vma, r->mem, 0, r->size);
        memcpy((void *)(uintptr_t)r->dst, r->ptr, r->size);
        if (r->img) vmaDestroyImage(g_vk.vma, r->img, r->img_mem);
        r->img = VK_NULL_HANDLE;
        if (rb_nspare < 8) rb_spare[rb_nspare++] = *r;
        else vmaDestroyBuffer(g_vk.vma, r->buf, r->mem);
    }
    rb_n = k;
    pthread_mutex_unlock(&rb_lock);
}

// A buffer range the CPU reads (src at off, size bytes, from the commands recorded so far on cb): a readback buffer
// of its own, its bytes to guest memory at dst once the submission is done (rb_complete) - as a texture copy's.
static void rb_to_guest(VkCommandBuffer cb, VkBuffer src, uint64_t off, uint64_t dst, uint64_t size) {
    if (rb_n == RB_MAX) {  // (the oldest one first)
        if (rb_q[0].seq > vk_completed_seq() && rb_q[0].seq == vk_pending_seq()) {
            static int nlog;  // (all of them in the work being recorded: it can't wait for itself)
            if (nlog++ < 3) LOG("[vk] readbacks full in one submission: a heap write-back left out\n");
            return;
        }
        wait_why = "readbacks full";
        vk_wait_seq(rb_q[0].seq);
        rb_complete(rb_q[0].seq);
    }
    Readback r = {0};
    pthread_mutex_lock(&rb_lock);
    for (int i = 0; i < rb_nspare; i++)
        if (rb_spare[i].cap >= size) { r = rb_spare[i]; rb_spare[i] = rb_spare[--rb_nspare]; break; }
    pthread_mutex_unlock(&rb_lock);
    if (!r.buf) {
        r.cap = size < 65536 ? 65536 : (size + 65535) & ~65535ull;
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = r.cap, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
                                      .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
        VmaAllocationInfo info;
        if (vmaCreateBuffer(g_vk.vma, &bi, &ai, &r.buf, &r.mem, &info) != VK_SUCCESS) return;
        r.ptr = info.pMappedData;
    }
    VkBufferCopy cp = {off, 0, size};
    vkCmdCopyBuffer(cb, src, r.buf, 1, &cp);
    r.seq = vk_pending_seq(), r.dst = dst, r.size = size;
    pthread_mutex_lock(&rb_lock);
    rb_q[rb_n++] = r;
    pthread_mutex_unlock(&rb_lock);
}

static void cq_resolve_done(uint64_t done) {  // every slot whose submission is done
    pthread_mutex_lock(&cq_lock);
    for (int i = 0; i < SUBS; i++) if (cq[i].n && cq[i].seq <= done) cq_resolve(i);
    for (int i = 0; i < SUBS; i++) if (oq[i].nrep && oq[i].seq <= done) oq_resolve(i);
    pthread_mutex_unlock(&cq_lock);
    rb_complete(done);
}

// (once per presented frame: device.c) readbacks whose submissions are done, for a game that reads without polling
void vk_readbacks_poll(void) {
    if (rb_n) cq_resolve_done(vk_completed_seq());
}

static Sub *sub(void) {
    Sub *s = &subs[cur_sub];
    if (s->seq != submit_seq + 1) {  // slot reused: its previous submission must be done
        wait_why = "ring slot";
        vk_wait_seq(s->seq);
        cq_resolve_done(s->seq);
        if (s->ts) {  // GPU time of that submission
            uint64_t t[2];
            if (vkGetQueryPoolResults(g_vk.dev, prof_qp, (uint32_t)cur_sub * 2, 2, sizeof t, t, 8, VK_QUERY_RESULT_64_BIT) == VK_SUCCESS && t[1] > t[0]) {
                uint64_t ns = (uint64_t)((double)(t[1] - t[0]) * g_vk.props.limits.timestampPeriod);
                gpu_busy_ns += ns;
                if (prof) prof_gpu += ns;
            }
            s->ts = false;
        }
        for (int i = 0; i < s->npools; i++) vkResetDescriptorPool(g_vk.dev, s->pools[i], 0);
        s->cur_pool = 0;
        s->seq = submit_seq + 1;
        s->main_begun = s->upload_begun = false;
    }
    return s;
}

static void begin_cb(VkCommandBuffer *cb, bool *begun) {
    if (*begun) return;
    if (!*cb) {
        VkCommandBufferAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = g_vk.pool,
                                          .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY, .commandBufferCount = 1};
        VK_CHECK(vkAllocateCommandBuffers(g_vk.dev, &ai, cb));
    }
    VkCommandBufferBeginInfo bi = {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
    VK_CHECK(vkBeginCommandBuffer(*cb, &bi));
    *begun = true;
}

static void gp_mark(VkCommandBuffer cb, const char *fmt, ...);
VkCommandBuffer vk_cmd(void) {
    Sub *s = sub();
    if (!s->main_begun) {
        begin_cb(&s->main, &s->main_begun);
        ss_forget();  // (a new command buffer starts with no state)
        if (vk_counter_mode() == 2) {  // this slot's timing counter queries (reset outside any render pass)
            CounterQ *q = &cq[cur_sub];
            if (!q->pool) {
                VkQueryPoolCreateInfo qi = {.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, .queryType = VK_QUERY_TYPE_TIMESTAMP,
                                            .queryCount = CQ_MAX};
                if (vkCreateQueryPool(g_vk.dev, &qi, NULL, &q->pool) != VK_SUCCESS) q->pool = VK_NULL_HANDLE;
            }
            pthread_mutex_lock(&cq_lock);
            q->n = 0;  // (resolved when the slot was freed: sub())
            q->seq = s->seq;
            pthread_mutex_unlock(&cq_lock);
            if (q->pool) vkCmdResetQueryPool(s->main, q->pool, 0, CQ_MAX);
        }
        {   // this slot's occlusion queries (reset outside any render pass)
            OccQ *q = &oq[cur_sub];
            if (!q->pool) {
                VkQueryPoolCreateInfo qi = {.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, .queryType = VK_QUERY_TYPE_OCCLUSION,
                                            .queryCount = OQ_MAX};
                if (vkCreateQueryPool(g_vk.dev, &qi, NULL, &q->pool) != VK_SUCCESS) q->pool = VK_NULL_HANDLE;
            }
            pthread_mutex_lock(&cq_lock);
            q->n = q->nrep = 0;  // (resolved when the slot was freed: sub())
            q->seq = s->seq;
            pthread_mutex_unlock(&cq_lock);
            if (q->pool) vkCmdResetQueryPool(s->main, q->pool, 0, OQ_MAX);
            oq_open = false;
            if (oq_counting) oq_first = 0;  // (a counting across submissions keeps only this one's draws)
        }
        gp_mark(s->main, "(submission start; includes GPU idle before it)");
        if (prof_qp) {
            vkCmdResetQueryPool(s->main, prof_qp, (uint32_t)cur_sub * 2, 2);
            vkCmdWriteTimestamp2(s->main, VK_PIPELINE_STAGE_2_NONE, prof_qp, (uint32_t)cur_sub * 2);
            s->ts = true;
        }
    }
    return s->main;
}

VkCommandBuffer vk_upload_cmd(void) {
    Sub *s = sub();
    if (!s->upload_begun) {
        begin_cb(&s->upload, &s->upload_begun);
        // after everything submitted before it: a submission's commands may start while the previous one's still run,
        // and these copies overwrite what those may read (textures being replaced, vertex cache pages)
        vk_full_barrier(s->upload);
    }
    return s->upload;
}

void vk_full_barrier(VkCommandBuffer cb) {
    VkMemoryBarrier2 mb = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                           .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT, .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                           .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
    VkDependencyInfo di = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &mb};
    vkCmdPipelineBarrier2(cb, &di);
}

static void ring_retire(void);
static void pipes_retire(void);
void vc_flush(void);
void gmem_mirror_sync(void);

// ---- LARECOMP_GPUPROF_AT=<frame>: GPU time per pass / dispatch / copy of that frame, logged as "[gpuprof]".
// A timestamp (ALL_COMMANDS: after everything before it) at each mark; a row = the work since the previous mark.
bool g_gpuprof_frame;
static VkQueryPool gp_qp;
static int gp_n;
static char gp_label[512][112];
static uint32_t gp_draws[512];
// The last 128 GPU operations (two or three frames'), into the log when the device is lost: what a player's log says of
// it is this and the driver's fault report. Some 50 short notes a frame: about 0.01 ms. LARECOMP_VK_DEVLOST_TRACE=0:
// none, 2: see its uses (with LARECOMP_SYNC_SUBMIT=1 the dump ends with the command list that faulted).
enum { DL_RING = 128 };
static char dl_ring[DL_RING][128];
static unsigned dl_n;
static int dl_on = -1;
static void dl_note(const char *fmt, ...) {
    if (dl_on < 0) dl_on = getenv("LARECOMP_VK_DEVLOST_TRACE") ? atoi(getenv("LARECOMP_VK_DEVLOST_TRACE")) : 1;
    if (!dl_on) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(dl_ring[dl_n++ % DL_RING], sizeof dl_ring[0], fmt, ap);
    va_end(ap);
}
void vk_dl_note_upload(void *img, uint32_t w, uint32_t h, uint32_t lv) { dl_note("  upload %p %ux%u lv%u", img, w, h, lv); }
void vk_devlost_dump(void) {
    if (!dl_on) return;
    LOG("[vk] last GPU operations before the device loss (oldest first):\n");
    for (unsigned i = dl_n > DL_RING ? dl_n - DL_RING : 0; i < dl_n; i++) LOG("[vk]   %s\n", dl_ring[i % DL_RING]);
}
static void gp_mark(VkCommandBuffer cb, const char *fmt, ...) {
    if (!g_gpuprof_frame || gp_n >= 511) return;
    if (!gp_qp) {
        VkQueryPoolCreateInfo qi = {.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, .queryType = VK_QUERY_TYPE_TIMESTAMP, .queryCount = 512};
        if (vkCreateQueryPool(g_vk.dev, &qi, NULL, &gp_qp) != VK_SUCCESS) { g_gpuprof_frame = false; return; }
    }
    if (!gp_n) vkCmdResetQueryPool(cb, gp_qp, 0, 512);
    vkCmdWriteTimestamp2(cb, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, gp_qp, (uint32_t)gp_n);
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(gp_label[gp_n], sizeof gp_label[0], fmt, ap);
    va_end(ap);
    gp_draws[gp_n] = 0;
    gp_n++;
}
void renderer_flush(void);
void vk_gpuprof_report(void) {
    if (!gp_n) return;
    renderer_flush();
    uint64_t t[512];
    if (vkGetQueryPoolResults(g_vk.dev, gp_qp, 0, (uint32_t)gp_n, sizeof t, t, 8, VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT) == VK_SUCCESS) {
        double per = g_vk.props.limits.timestampPeriod / 1e6, total = (t[gp_n - 1] - t[0]) * per;
        LOG("[gpuprof] %d marks, %.2f ms first to last (rows: the work after each mark, until the next)\n", gp_n, total);
        for (int i = 0; i + 1 < gp_n; i++) {
            double ms = (t[i + 1] - t[i]) * per;
            LOG("[gpuprof] %6.3f ms %5.1f%%  %s%s", ms, 100 * ms / (total > 0 ? total : 1), gp_label[i], gp_draws[i] ? "" : "\n");
            if (gp_draws[i]) LOG(", %u draws\n", gp_draws[i]);
        }
    }
    gp_n = 0;
}

// Submit the pending work (if any). wait/signal: binary semaphores for presentation (may be null).
void vk_submit_extra(VkSemaphore wait, VkSemaphore signal, VkCommandBuffer extra) {
    (void)extra;
    vk_end_pass();
    Sub *s = sub();
    if (!s->main_begun && !s->upload_begun && !wait && !signal) return;
    VkCommandBufferSubmitInfo cbs[2];
    int n = 0;
    gmem_mirror_sync();  // (before the upload buffer closes: its copies run ahead of the work)
    vc_flush();
    if (s->upload_begun) {
        vk_full_barrier(s->upload);  // uploads complete before anything in the main buffer reads them
        VK_CHECK(vkEndCommandBuffer(s->upload));
        cbs[n++] = (VkCommandBufferSubmitInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, .commandBuffer = s->upload};
    }
    vk_cmd();  // (an empty main buffer still carries the semaphores)
    if (s->ts) vkCmdWriteTimestamp2(s->main, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, prof_qp, (uint32_t)cur_sub * 2 + 1);
    VK_CHECK(vkEndCommandBuffer(s->main));
    cbs[n++] = (VkCommandBufferSubmitInfo){.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, .commandBuffer = s->main};
    VkSemaphoreSubmitInfo sig[2] = {{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = g_vk.timeline,
                                     .value = submit_seq + 1, .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT},
                                    {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = signal,
                                     .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT}};
    VkSemaphoreSubmitInfo wt = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = wait,
                                .stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT};
    VkSubmitInfo2 si = {.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2, .commandBufferInfoCount = (uint32_t)n, .pCommandBufferInfos = cbs,
                        .signalSemaphoreInfoCount = signal ? 2 : 1, .pSignalSemaphoreInfos = sig,
                        .waitSemaphoreInfoCount = wait ? 1 : 0, .pWaitSemaphoreInfos = &wt};
    {
        extern void vk_tex_fills_wait(void);  // (textures.c: staging spans still being filled - the copies read them)
        vk_tex_fills_wait();
        PROF_T0();
        dl_note("submit %llu", (unsigned long long)submit_seq + 1);
        VkResult sr = vkQueueSubmit2(g_vk.queue, 1, &si, VK_NULL_HANDLE);
        VK_CHECK(sr);
        PROF_ADD(prof_submit);
    }
    pthread_mutex_lock(&seq_lock);
    submit_seq++;
    pthread_mutex_unlock(&seq_lock);
    cur_sub = (cur_sub + 1) % SUBS;
    stat_flushes++;
    cum_submits++;
    ring_retire();
    pipes_retire();
    vk_collect_dead();
}

void renderer_submit(void) { vk_submit_extra(VK_NULL_HANDLE, VK_NULL_HANDLE, VK_NULL_HANDLE); }

void renderer_flush(void) {
    renderer_submit();
    if (!wait_why) wait_why = "flush";
    vk_wait_seq(submit_seq);
}

void renderer_sync(void) {
    pthread_mutex_lock(&seq_lock);
    uint64_t s = submit_seq;
    pthread_mutex_unlock(&seq_lock);
    wait_why = "QueueFinish / sync all";
    vk_wait_seq(s);
}

uint64_t renderer_fence_seq(void) {
    pthread_mutex_lock(&seq_lock);
    uint64_t q = submit_seq + (subs[cur_sub].main_begun || subs[cur_sub].upload_begun ? 1 : 0);
    pthread_mutex_unlock(&seq_lock);
    return q;
}

void renderer_wait_seq(uint64_t seq) {
    if (!seq) return;
    pthread_mutex_lock(&seq_lock);
    uint64_t s = submit_seq;
    pthread_mutex_unlock(&seq_lock);
    wait_why = seq > s ? "SyncWait (fence not submitted yet)" : "SyncWait";
    vk_wait_seq(seq > s ? s : seq);  // not submitted yet (other thread): everything submitted so far
}

// A fence poll (nvnSyncWait without a timeout: the game's NVNUtil::is_sync_complete) answered without waiting: 1 the
// submission is done (its counters, occlusion counts and readbacks written first, as after a wait), 0 submitted and
// still running, -1 not submitted yet.
int renderer_poll_seq(uint64_t seq) {
    uint64_t done = vk_completed_seq();
    if (seq <= done) { cq_resolve_done(done); return 1; }
    pthread_mutex_lock(&seq_lock);
    uint64_t s = submit_seq;
    pthread_mutex_unlock(&seq_lock);
    return seq <= s ? 0 : -1;
}

uint64_t renderer_submitted_seq(void) {
    pthread_mutex_lock(&seq_lock);
    uint64_t s = submit_seq;
    pthread_mutex_unlock(&seq_lock);
    return s;
}

// A set from this submission's pools. A pool gives only the descriptor types it was made with: NVIDIA's and AMD's drivers
// hand out others all the same, Mali's doesn't (VK_ERROR_OUT_OF_POOL_MEMORY, as the spec allows) - the frigate's
// hangar has a shader that writes an image, pools had no storage images, and every new one was refused the same way
// (issue #223). LARECOMP_STRICT_POOLS=1: refuse like that on any device (test).
VkDescriptorSet vk_alloc_set(VkDescriptorSetLayout layout) {
    static int strict = -1;
    if (strict < 0) strict = getenv("LARECOMP_STRICT_POOLS") != NULL;
    Sub *s = sub();
    uint32_t need[8];
    bool needs = false, fresh = false;  // (need is filled; the pool was made for this set)
    VkResult last = VK_SUCCESS;
    for (;;) {
        if (s->cur_pool == s->npools) {
            if (!needs) vk_layout_needs(layout, need), needs = true;
            if (fresh || s->npools == 16)
                FATAL("descriptor pools exhausted: error %d from %s pool (%d of them) for a set with %u samplers, %u textures + "
                      "samplers, %u textures, %u storage images, %u uniform and %u storage buffers\n", last, fresh ? "a new" : "the last",
                      s->npools, need[0], need[1], need[2], need[3], need[6], need[7]);
            VkDescriptorPoolSize sizes[] = {{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 32768},
                                            {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 4096u * (uint32_t)gmem_nwin()},
                                            {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 32768},
                                            {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1024}, {VK_DESCRIPTOR_TYPE_SAMPLER, 1024},
                                            {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1024}};
            for (int i = 0; i < 6; i++) {  // (never less than some of the sets that asked for it)
                if (sizes[i].descriptorCount < need[sizes[i].type] * 16) sizes[i].descriptorCount = need[sizes[i].type] * 16;
                s->pool_has[s->npools][sizes[i].type] = sizes[i].descriptorCount;
            }
            VkDescriptorPoolCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, .maxSets = 8192,
                                             .poolSizeCount = 6, .pPoolSizes = sizes};
            VK_CHECK(vkCreateDescriptorPool(g_vk.dev, &ci, NULL, &s->pools[s->npools++]));
            fresh = true;
        }
        if (strict) {
            if (!needs) vk_layout_needs(layout, need), needs = true;
            bool fits = true;
            for (int t = 0; t < 8; t++) fits &= need[t] <= s->pool_has[s->cur_pool][t];
            if (!fits) { last = VK_ERROR_OUT_OF_POOL_MEMORY, s->cur_pool++; continue; }
        }
        VkDescriptorSetAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                                          .descriptorPool = s->pools[s->cur_pool], .descriptorSetCount = 1, .pSetLayouts = &layout};
        VkDescriptorSet set;
        last = vkAllocateDescriptorSets(g_vk.dev, &ai, &set);
        if (last == VK_SUCCESS) return set;
        s->cur_pool++;
    }
}

// ================================================================== transient memory ring
// 64 MB host-visible chunks (device-local when the GPU exposes resizable BAR); a chunk is reused once every
// submission that allocated from it has completed.
// Without resizable BAR the device-local host-visible memory is a small window (~256 MB), shared with the driver and
// other programs: LAS Recomp saw two chunks take 128 of an RTX 3080 Ti's 132 MB in use there, and a GTX 1060 stop
// with "out of device memory" (their issue #45). So a chunk goes into a window (a heap under 1 GB) only while its use
// stays under half its budget, later ones to system memory (slower for the GPU to read, ~1 ms a frame there); a
// failed allocation moves the ring to system memory; with no memory left at all, vk_transient waits for a chunk the
// GPU has finished with - if every chunk is in the work being recorded (a save's load fills 4 or more), it stops
// with a message. As LAS Recomp's 1f9103d / 519dfe1 / 7069cc5.
// (test) LARECOMP_VK_RING_FAIL=<n>: device-local allocations fail from chunk n on; LARECOMP_VK_RING_FAIL_ALL=<n>:
// every allocation does (the wait). LARECOMP_VK_RING_BAR=1: no budget check.
#ifdef __ANDROID__
#define CHUNK_SIZE (16ull << 20)  // (a phone ends an app that takes too much memory: less of it unused)
#else
#define CHUNK_SIZE (64ull << 20)
#endif
typedef struct { VkBuffer buf; VmaAllocation mem; uint8_t *ptr; uint64_t size, used, seq; } Chunk;
static Chunk *chunks;
static int nchunks, active = -1;
static bool ring_sysmem;  // a chunk is in system memory (no resizable BAR, or the window ran out)
bool vk_transient_sysmem(void) { return ring_sysmem; }

static void ring_log_memory(const char *why) {
    const VkPhysicalDeviceMemoryProperties *mp;
    vmaGetMemoryProperties(g_vk.vma, &mp);
    VmaBudget bud[VK_MAX_MEMORY_HEAPS];
    vmaGetHeapBudgets(g_vk.vma, bud);
    LOG("[vk] memory (%s):", why);
    for (uint32_t i = 0; i < mp->memoryHeapCount; i++)
        LOG(" heap %u %s%llu MB: %llu used, budget %llu", i, mp->memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT ? "device-local " : "",
            (unsigned long long)(mp->memoryHeaps[i].size >> 20), (unsigned long long)(bud[i].usage >> 20),
            (unsigned long long)(bud[i].budget >> 20));
    LOG("\n");
}

static VkResult ring_alloc(VkBufferCreateInfo *bi, VmaAllocationCreateInfo *ai, Chunk *c, VmaAllocationInfo *info) {
    static long fail = -2, fail_all = -2;
    if (fail == -2) {
        fail = getenv("LARECOMP_VK_RING_FAIL") ? atol(getenv("LARECOMP_VK_RING_FAIL")) : -1;
        fail_all = getenv("LARECOMP_VK_RING_FAIL_ALL") ? atol(getenv("LARECOMP_VK_RING_FAIL_ALL")) : -1;
    }
    if (fail_all >= 0 && nchunks >= fail_all) return VK_ERROR_OUT_OF_DEVICE_MEMORY;
    if (fail >= 0 && nchunks >= fail && ai->usage != VMA_MEMORY_USAGE_AUTO_PREFER_HOST) return VK_ERROR_OUT_OF_DEVICE_MEMORY;
    return vmaCreateBuffer(g_vk.vma, bi, ai, &c->buf, &c->mem, info);
}

static int new_chunk(uint64_t size) {
    chunks = realloc(chunks, (nchunks + 1) * sizeof *chunks);
    Chunk *c = &chunks[nchunks];
    memset(c, 0, sizeof *c);
    VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = size,
                             .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                                      VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                                      VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO,
                                  .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
    static bool sysmem;  // (the device-local window ran out: system memory from then on)
    bool spill = false;  // (the window is past half its budget: this chunk in system memory)
    if (!sysmem && !getenv("LARECOMP_VK_RING_BAR")) {
        uint32_t type;
        if (vmaFindMemoryTypeIndexForBufferInfo(g_vk.vma, &bi, &ai, &type) == VK_SUCCESS) {
            const VkPhysicalDeviceMemoryProperties *mp;
            vmaGetMemoryProperties(g_vk.vma, &mp);
            uint32_t heap = mp->memoryTypes[type].heapIndex;
            VmaBudget bud[VK_MAX_MEMORY_HEAPS];
            vmaGetHeapBudgets(g_vk.vma, bud);
            // (only a window: with resizable BAR - or one memory, as on the Steam Deck - the heap is all of video
            // memory, where a big render target's use past half its budget would move the ring for nothing)
            spill = (mp->memoryTypes[type].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT) &&
                    mp->memoryHeaps[heap].size < (1ull << 30) && bud[heap].usage + size > bud[heap].budget / 2;
            static bool logged;
            if (spill && !logged) {
                logged = true;
                LOG("[vk] transient ring: device-local window %llu of %llu MB budget in use: new chunks in system memory\n",
                    (unsigned long long)(bud[heap].usage >> 20), (unsigned long long)(bud[heap].budget >> 20));
            }
        }
    }
    if (sysmem || spill || getenv("LARECOMP_VK_RING_SYSMEM")) ai.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST;  // (test: a GPU without resizable BAR)
    VmaAllocationInfo info;
    VkResult r = ring_alloc(&bi, &ai, c, &info);
    bool moved = false;
    // (a driver may report the full window as out of host memory too; if memory is really gone, the retry fails as well)
    if ((r == VK_ERROR_OUT_OF_DEVICE_MEMORY || r == VK_ERROR_OUT_OF_HOST_MEMORY) && ai.usage != VMA_MEMORY_USAGE_AUTO_PREFER_HOST) {
        LOG("[vk] transient ring: device-local memory full after %d chunks, system memory from now on\n", nchunks);
        ring_log_memory("ring chunk failed");
        sysmem = moved = true;
        ai.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST;
        r = ring_alloc(&bi, &ai, c, &info);
    }
    if (r != VK_SUCCESS) {  // (system memory too: vk_transient waits for a chunk to come free)
        LOG("[vk] transient ring: no memory for chunk %d (%llu MB, error %d)\n", nchunks, (unsigned long long)(size >> 20), r);
        ring_log_memory("ring chunk failed");
        return -1;
    }
    c->ptr = info.pMappedData;
    c->size = size;
    VkMemoryPropertyFlags f;
    vmaGetMemoryTypeProperties(g_vk.vma, info.memoryType, &f);
    if (!(f & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)) ring_sysmem = true;
    static bool spilled;  // (the first chunk in system memory: logged too)
    if (!nchunks || moved || (spill && !spilled)) {  // where the ring lives: device-local (resizable BAR) or system memory read across PCIe
        if (spill) spilled = true;
        LOG("[vk] transient ring: memory type %u (%s%s%s)\n", info.memoryType, f & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT ? "device-local " : "system memory ",
            f & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT ? "host-visible " : "", f & VK_MEMORY_PROPERTY_HOST_CACHED_BIT ? "cached" : "");
    }
    return nchunks++;
}

// ---- GPU scratch: device-local memory only the GPU touches, for work it writes and reads back in one submission
// (the ASTC decoder's blocks and texels, textures.c). With the ring in system memory (no resizable BAR) the decoder
// read its blocks and wrote every texel across PCIe, 4 bytes at a time, and the copy into the image read them back:
// a second at the frigate's first room on an RTX 5090 (issue #67), and past Windows' 2 s GPU timeout at the Chozo
// Ruins elevator on an RTX 2060 SUPER (device lost, issue #50). Chunks as the ring's, reused once their submissions are
// done; the ones (past the first) unused for ~10 s are freed, so a burst of decoding doesn't keep its video memory.
typedef struct { VkBuffer buf; VmaAllocation mem; uint64_t size, used, seq; } Scratch;
static Scratch *scr;
static int nscr, scr_active = -1;

VkSpan vk_gpu_scratch(uint64_t size, uint64_t align) {
    uint64_t pending = vk_pending_seq();
    if (scr_active >= 0) {
        Scratch *c = &scr[scr_active];
        uint64_t off = (c->used + align - 1) & ~(align - 1);
        if (off + size <= c->size) {
            c->used = off + size, c->seq = pending;
            return (VkSpan){c->buf, off, NULL};
        }
    }
    uint64_t done = vk_completed_seq();
    int pick = -1;
    for (int i = 0; i < nscr; i++)
        if (i != scr_active && scr[i].seq <= done && scr[i].size >= size) { pick = i; break; }
    if (pick < 0) {
        Scratch c = {.size = size > CHUNK_SIZE ? size : CHUNK_SIZE};
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = c.size,
                                 .usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT |
                                          VK_BUFFER_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VkResult r = vmaCreateBuffer(g_vk.vma, &bi, &ai, &c.buf, &c.mem, NULL);
        if (r != VK_SUCCESS) {
            static int nlog;
            if (nlog++ < 3) LOG("[vk] GPU scratch: no memory for %llu MB (error %d)\n", (unsigned long long)(c.size >> 20), r);
            return (VkSpan){0};
        }
        static int nlog;
        if (nlog++ < 6) LOG("[vk] GPU scratch: chunk %d, %llu MB of video memory\n", nscr + 1, (unsigned long long)(c.size >> 20));
        scr = realloc(scr, (nscr + 1) * sizeof *scr);
        scr[pick = nscr++] = c;
    }
    scr_active = pick;
    scr[pick].used = size, scr[pick].seq = pending;
    return (VkSpan){scr[pick].buf, 0, NULL};
}

static void ring_retire(void) {  // (after each submission; the ring's own chunks are recycled lazily in vk_transient)
    if (submit_seq % 64) return;
    uint64_t done = vk_completed_seq();
#ifdef __ANDROID__
    // (the ring too: a room's textures took hundreds of MB once, memory that a phone doesn't have to spare)
    for (int i = nchunks - 1; i >= 0 && nchunks > 4; i--) {
        if (i == active || chunks[i].seq > done || chunks[i].seq + 240 > submit_seq) continue;
        vmaDestroyBuffer(g_vk.vma, chunks[i].buf, chunks[i].mem);
        chunks[i] = chunks[--nchunks];
        if (active == nchunks) active = i;
    }
#endif
    for (int i = nscr - 1; i >= 0 && nscr > 1; i--) {  // (the scratch chunks)
        if (i == scr_active || scr[i].seq > done || scr[i].seq + 1200 > submit_seq) continue;
        vmaDestroyBuffer(g_vk.vma, scr[i].buf, scr[i].mem);
        scr[i] = scr[--nscr];
        if (scr_active == nscr) scr_active = i;
        static int nlog;
        if (nlog++ < 6) LOG("[vk] GPU scratch: an unused chunk freed, %d left\n", nscr);
    }
}

VkSpan vk_transient(uint64_t size, uint64_t align) {
    if (align < 16) align = 16;
    uint64_t pending = vk_pending_seq();
    if (active >= 0) {
        Chunk *c = &chunks[active];
        uint64_t off = (c->used + align - 1) & ~(align - 1);
        if (off + size <= c->size) {
            c->used = off + size;
            c->seq = pending;
            stat_upload_bytes += size;
            return (VkSpan){c->buf, off, c->ptr + off};
        }
    }
    uint64_t done = vk_completed_seq();
    int pick = -1;
    for (int i = 0; i < nchunks; i++)
        if (i != active && chunks[i].seq <= done && chunks[i].size >= size) { pick = i; break; }
    if (pick < 0) pick = new_chunk(size > CHUNK_SIZE ? size : CHUNK_SIZE);
    if (pick < 0) {  // no memory for another chunk: wait for the work already submitted, which frees the chunks only it
        // used, and take one of those (the recording in progress keeps its own)
        vk_wait_seq(submit_seq);
        done = vk_completed_seq();
        for (int i = 0; i < nchunks; i++)
            if (i != active && chunks[i].seq <= done && chunks[i].size >= size) { pick = i; break; }
        if (pick < 0) FATAL("the graphics card ran out of memory for uploads (%llu MB needed, %d chunks in use)\n",
                            (unsigned long long)(size >> 20), nchunks);
        static int nlog;
        if (nlog++ < 5) LOG("[vk] transient ring: reused chunk %d after waiting for the GPU\n", pick);
    }
    active = pick;
    chunks[pick].used = size;
    chunks[pick].seq = pending;
    stat_upload_bytes += size;
    return (VkSpan){chunks[pick].buf, 0, chunks[pick].ptr};
}

// GPU -> CPU copies: the ring is write-combined (often device-local over the BAR), where CPU reads crawl (a
// 1280x720 screenshot took 7 s). Readbacks use one host-cached buffer instead. Every user waits for the GPU and
// reads the data before the next readback (render thread), so a single grow-only buffer suffices.
VkSpan vk_readback(uint64_t size) {
    static VkBuffer buf;
    static VmaAllocation mem;
    static uint8_t *ptr;
    static uint64_t cap;
    if (size > cap) {
        if (buf) { vk_wait_seq(submit_seq); vmaDestroyBuffer(g_vk.vma, buf, mem); }
        cap = (size + (16 << 20) - 1) & ~((16ull << 20) - 1);
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = cap, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
                                      .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
        VmaAllocationInfo info;
        VK_CHECK(vmaCreateBuffer(g_vk.vma, &bi, &ai, &buf, &mem, &info));
        ptr = info.pMappedData;
    }
    return (VkSpan){buf, 0, ptr};
}

VkSpan vk_transient_copy(const void *data, uint64_t size, uint64_t align) {
    VkSpan s = vk_transient(size ? size : 16, align);
    if (size) memcpy(s.ptr, data, size);
    return s;
}

// Per-draw constants that usually repeat the previous draw's (scale table, driver constants): reuse that copy
// while it's identical, within one submission. slot: one per kind of data.
enum { DEDUPE_RSCALE_V, DEDUPE_RSCALE_F, DEDUPE_DRV_V, DEDUPE_DRV_F, DEDUPE_DRV_C, DEDUPE_SLOTS };
static VkSpan copy_dedupe(int slot, const void *data, uint64_t size, uint64_t align) {
    static struct { uint64_t seq, size; uint8_t data[0x800]; VkSpan span; } last[DEDUPE_SLOTS];
    uint64_t seq = vk_pending_seq();
    if (size > sizeof last[0].data) return vk_transient_copy(data, size, align);
    if (last[slot].seq == seq && last[slot].size == size && !memcmp(last[slot].data, data, size)) return last[slot].span;
    VkSpan s = vk_transient_copy(data, size, align);
    last[slot].seq = seq; last[slot].size = size; memcpy(last[slot].data, data, size); last[slot].span = s;
    return s;
}

// Guest memory copied once per submission: draws binding the same range share the copy.
#define GCOPY_TAB 4096
static struct { uint64_t addr, size, seq; VkSpan span; } gcopy[GCOPY_TAB];
static uint64_t gcopy_gen;  // bumped to drop every shared copy (guest memory written mid-list)
static void guest_copy_flush(void) { gcopy_gen++; }
static VkSpan guest_copy(uint64_t addr, uint64_t size) {
    uint64_t seq = vk_pending_seq() + (gcopy_gen << 40), h = (addr * 0x9E3779B97F4A7C15ull) ^ (size * 0xC2B2AE3D27D4EB4Full);
    uint32_t slot = (uint32_t)(h ^ (h >> 32)) & (GCOPY_TAB - 1);
    if (gcopy[slot].seq == seq && gcopy[slot].addr == addr && gcopy[slot].size == size) return gcopy[slot].span;
    VkSpan s = vk_transient_copy((const void *)(uintptr_t)addr, size, 256);
    gcopy[slot].addr = addr; gcopy[slot].size = size; gcopy[slot].seq = seq; gcopy[slot].span = s;
    return s;
}

// ================================================================== worker threads (shader / pipeline builds)
// First-use compiles run off the render thread; draws needing them are skipped until ready (as on Metal).
// LARECOMP_SYNC_SHADERS=1 builds on first use, blocking (deterministic tests).
typedef struct Job { void (*fn)(void *); void *arg; struct Job *next; } Job;
static Job *jobs_head, *jobs_tail;
static Job *low_head, *low_tail;  // (run_job_low: taken when there's nothing else - the shader pre-load's pipelines)
static pthread_mutex_t jobs_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t jobs_cond = PTHREAD_COND_INITIALIZER;

static void *worker(void *a) {
    (void)a;
    plat_thread_background();  // (the game's threads first: builds run beside them, draws skip what isn't ready)
    for (;;) {
        pthread_mutex_lock(&jobs_lock);
        while (!jobs_head && !low_head) pthread_cond_wait(&jobs_cond, &jobs_lock);
        Job **head = jobs_head ? &jobs_head : &low_head, **tail = jobs_head ? &jobs_tail : &low_tail;
        Job *j = *head;
        *head = j->next;
        if (!*head) *tail = NULL;
        pthread_mutex_unlock(&jobs_lock);
        j->fn(j->arg);
        free(j);
    }
    return NULL;
}

static bool sync_shaders(void) {
    static int v = -1;
    if (v < 0) v = getenv("LARECOMP_SYNC_SHADERS") != NULL;
    return v;
}

// Shader translation: one dedicated thread (the translator isn't re-entrant - translate.c's RSC2 string ring - and
// translating on the game thread cost up to ~90 ms per frame on entering an area). Compiles go on to the workers.
static pthread_mutex_t translate_lock = PTHREAD_MUTEX_INITIALIZER;  // (compute shaders translate on the game thread)
static Job *tjobs_head, *tjobs_tail;
static pthread_mutex_t tjobs_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t tjobs_cond = PTHREAD_COND_INITIALIZER;
static void *translator(void *a) {
    (void)a;
    plat_thread_background();
    for (;;) {
        pthread_mutex_lock(&tjobs_lock);
        while (!tjobs_head) pthread_cond_wait(&tjobs_cond, &tjobs_lock);
        Job *j = tjobs_head;
        tjobs_head = j->next;
        if (!tjobs_head) tjobs_tail = NULL;
        pthread_mutex_unlock(&tjobs_lock);
        j->fn(j->arg);
        free(j);
    }
    return NULL;
}
static bool sync_shaders(void);
static void run_translate(void (*fn)(void *), void *arg) {
    if (sync_shaders()) { fn(arg); return; }
    static bool started;
    if (!started) { started = true; pthread_t t; pthread_create(&t, NULL, translator, NULL); }
    Job *j = malloc(sizeof *j);
    j->fn = fn; j->arg = arg; j->next = NULL;
    pthread_mutex_lock(&tjobs_lock);
    if (tjobs_tail) tjobs_tail->next = j; else tjobs_head = j;
    tjobs_tail = j;
    pthread_cond_signal(&tjobs_cond);
    pthread_mutex_unlock(&tjobs_lock);
}

static void workers_start(void) {
    // first entry into an area builds dozens of pipelines at once: use most of the CPU (draws wait for them).
    // LARECOMP_COMPILE_THREADS=<n>: that many (tests: a Steam Deck's 4 on a bigger CPU)
    int n = SDL_GetNumLogicalCPUCores() - 4;
    if (n < 4) n = 4;
    if (n > 16) n = 16;
    if (getenv("LARECOMP_COMPILE_THREADS") && atoi(getenv("LARECOMP_COMPILE_THREADS")) > 0) n = atoi(getenv("LARECOMP_COMPILE_THREADS"));
    for (int i = 0; i < n; i++) { pthread_t t; pthread_create(&t, NULL, worker, NULL); }
}

static void run_job_(void (*fn)(void *), void *arg, bool low) {
    if (sync_shaders()) { fn(arg); return; }
    static pthread_once_t once = PTHREAD_ONCE_INIT;  // (jobs come from several threads: the render thread, the
    pthread_once(&once, workers_start);              //  translator, the pre-load, the workers themselves)
    Job *j = malloc(sizeof *j);
    j->fn = fn; j->arg = arg; j->next = NULL;
    Job **head = low ? &low_head : &jobs_head, **tail = low ? &low_tail : &jobs_tail;
    pthread_mutex_lock(&jobs_lock);
    if (*tail) (*tail)->next = j; else *head = j;
    *tail = j;
    pthread_cond_signal(&jobs_cond);
    pthread_mutex_unlock(&jobs_lock);
}
static void run_job(void (*fn)(void *), void *arg) { run_job_(fn, arg, false); }
static void run_job_low(void (*fn)(void *), void *arg) { run_job_(fn, arg, true); }

// ================================================================== state
typedef struct {
    NvnTexture *color[8];
    NvnTextureView cview[8];
    uint8_t has_cview[8];
    int ncolor;
    NvnTexture *depth;
    NvnTextureView dview;
    uint8_t has_dview;
} RtState;

typedef struct { uint64_t addr, size; } Range;

static struct {
    RtState rt;
    bool rt_dirty;
    NvnProgram *program;
    uint8_t blend[8][8];
    uint32_t channel_mask;
    uint8_t color_state[4], ds[8], ms[0x18], poly[4];
    float poly_offset[3];
    uint32_t attrib[16];
    int nattrib;
    uint32_t stream[16][2];
    int nstream;
    Range vbuf[16], ubuf[6][18], sbuf[6][16];
    uint64_t tex[6][32], img[6][8];
    NvnDescPool *tpool, *spool;
    float viewport[16][4];
    int32_t scissor[16][4];
    float depth_range[16][2];
    float blend_color[4];
    uint32_t stencil_ref[2], stencil_mask[2], stencil_vmask[2];
    bool prim_restart;
    bool raster_discard;  // nvnCommandBufferSetRasterizerDiscard
    uint32_t restart_index;
    uint64_t copy_row_stride, copy_image_stride;
} st;

uint32_t nvn_window_origin(void);
uint32_t nvn_depth_mode(void);
bool renderer_origin_lower_left(void) { return nvn_window_origin() == 0; }

// (LARECOMP_VK_PROF) called once per presented frame: frames over 50 ms (LARECOMP_HITCH_MS) are logged with where their
// time went - the render thread's draw() categories as in the stats line (the counters it resets: a frame across that
// reset shows less). present_ns: time in backend_present's acquire/blit/present.
void vk_prof_frame(uint64_t frame, uint64_t present_ns) {
    if (!prof) return;
    static uint64_t last_t, l_exec, l_wait, l_draws, l_subs, l_draw, l_pre, l_key, l_dyn, l_sets, l_tex, l_up, l_vtx, l_views,
        l_img, l_view;
    static double hitch_ms = -1;
    if (hitch_ms < 0) hitch_ms = getenv("LARECOMP_HITCH_MS") ? atof(getenv("LARECOMP_HITCH_MS")) : 50;
    uint64_t now = SDL_GetTicksNS();
    if (last_t && now - last_t > hitch_ms * 1e6) {
        uint64_t dt = now - last_t, ex = cum_exec - l_exec, wt = cum_wait - l_wait;
#define D(v, l) ((v) >= (l) ? (double)((v) - (l)) / 1e6 : (double)(v) / 1e6)
        LOG("[hitch] frame %llu: %.0f ms = backend exec %.1f (of which GPU waits %.1f) + present %.1f + other %.1f; %llu draws, "
            "%llu submits, compiles %d pending | draw %.1f (pre %.1f key %.1f dyn %.1f sets %.1f tex %.1f upload %.1f vtx %.1f) "
            "views %llu (%.1f) images %.1f\n", (unsigned long long)frame, dt / 1e6, ex / 1e6, wt / 1e6, present_ns / 1e6,
            ((double)dt - ex - present_ns) / 1e6, (unsigned long long)(cum_draws - l_draws), (unsigned long long)(cum_submits - l_subs),
            atomic_load(&stat_compiles), D(prof_draw, l_draw), D(prof_pre, l_pre), D(prof_key, l_key), D(prof_dyn, l_dyn),
            D(prof_sets, l_sets), D(prof_tex, l_tex), D(prof_up_ns, l_up), D(prof_vtx, l_vtx),
            (unsigned long long)(prof_views_created >= l_views ? prof_views_created - l_views : prof_views_created),
            D(prof_view_ns, l_view), D(prof_img_ns, l_img));
#undef D
    }
    last_t = now; l_exec = cum_exec; l_wait = cum_wait; l_draws = cum_draws; l_subs = cum_submits;
    l_draw = prof_draw, l_pre = prof_pre, l_key = prof_key, l_dyn = prof_dyn, l_sets = prof_sets, l_tex = prof_tex;
    l_up = prof_up_ns, l_vtx = prof_vtx, l_views = prof_views_created, l_img = prof_img_ns, l_view = prof_view_ns;
}

const char *renderer_stats(void) {
    static int dumps;
    if (dumps++ < 3) {
        LOG("[vk] command counts:");
        for (int i = 0; i < CMD_COUNT; i++) if (op_counts[i]) LOG(" %d:%llu", i, (unsigned long long)op_counts[i]);
        LOG("\n");
    }
    snprintf(stats_text, sizeof stats_text,
             "%llu draws, %llu skipped [cs %llu noprog %llu prog %llu topo %llu pipe %llu list %llu], %llu passes, %llu dispatches, %llu flushes, wait %.0fms, compile %d, fbcopy %llu, upload %.1fMB, textures %d / images %d",
             (unsigned long long)stat_draws, (unsigned long long)stat_skipped, (unsigned long long)stat_skip[SKIP_CS],
             (unsigned long long)stat_skip[SKIP_NOPROG], (unsigned long long)stat_skip[SKIP_PROG],
             (unsigned long long)stat_skip[SKIP_TOPO], (unsigned long long)stat_skip[SKIP_PIPE],
             (unsigned long long)stat_skip[SKIP_LIST], (unsigned long long)stat_passes,
             (unsigned long long)stat_dispatches, (unsigned long long)stat_flushes, (double)stat_wait_ns / 1e6,
             atomic_exchange(&stat_compiles, 0), (unsigned long long)stat_feedback_copies, (double)stat_upload_bytes / 1048576.0,
             vk_live_textures(), vk_live_images());
    {   // (a mirrored heap: what was copied in - gmem_mirror_sync)
        extern uint64_t prof_mirror_bytes, prof_mirror_ns, prof_mirror_query_ns;
        size_t l = strlen(stats_text);
        if (prof_mirror_ns && l < sizeof stats_text)
            snprintf(stats_text + l, sizeof stats_text - l, ", heap mirror %.1fMB in %.1fms (%.1fms write tracking)",
                     (double)prof_mirror_bytes / 1048576.0, (double)prof_mirror_ns / 1e6, (double)prof_mirror_query_ns / 1e6);
        prof_mirror_bytes = prof_mirror_ns = prof_mirror_query_ns = 0;
    }
    {   // (and the game's simulation steps per second: 60 at any frame rate - 90 / 120 at 90 / 120 - and its speed,
        // game time per real time: 1 while it keeps up)
        extern uint64_t game_ticks_total(void), game_sim_ns(void);
        static uint64_t last_ticks, last_sim, last_ns;
        uint64_t ticks = game_ticks_total(), sim = game_sim_ns(), ns = SDL_GetTicksNS();
        double hz = last_ns ? (double)(ticks - last_ticks) * 1e9 / (double)(ns - last_ns) : 0;
        double speed = last_ns ? (double)(sim - last_sim) / (double)(ns - last_ns) : 0;
        last_ticks = ticks, last_sim = sim, last_ns = ns;
        size_t n = strlen(stats_text);
        snprintf(stats_text + n, sizeof stats_text - n,
                 " | per frame: game %.1f render %.1f gpu %.1f ms, sim %.0f Hz, speed %.2fx", g_frame_ms[0],
                 g_frame_ms[1], g_frame_ms[2], hz, speed);
    }
    {   // (video memory: the renderer's allocations in the device-local heaps, against their budget - running out of
        // it: issues #106, #143. The allocator's own count: other programs' use isn't in it)
        const VkPhysicalDeviceMemoryProperties *mp;
        vmaGetMemoryProperties(g_vk.vma, &mp);
        VmaBudget bud[VK_MAX_MEMORY_HEAPS];
        vmaGetHeapBudgets(g_vk.vma, bud);
        uint64_t used = 0, budget = 0;
        for (uint32_t i = 0; i < mp->memoryHeapCount; i++)
            if (mp->memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) used += bud[i].usage, budget += bud[i].budget;
        size_t n = strlen(stats_text);
        snprintf(stats_text + n, sizeof stats_text - n, ", vram %llu of %llu MB", (unsigned long long)(used >> 20),
                 (unsigned long long)(budget >> 20));
    }
    stat_feedback_copies = stat_upload_bytes = 0;
    {
        extern void vk_vram_note(void);
        vk_vram_note();
    }
    {
        extern void vk_alias_stats(void);
        vk_alias_stats();
    }
    if (prof) {
        prof_up = prof_up_ns;
        prof_up_ns = 0;
        size_t n = strlen(stats_text);
        snprintf(stats_text + n, sizeof stats_text - n, " | gpu %.0f cpu exec %.0f draw %.0f (pre %.0f key %.0f dyn %.0f sets %.0f tex %.0f (upload %.0f) vtx %.0f) submit %.0f ms",
                 prof_gpu / 1e6, prof_exec / 1e6, prof_draw / 1e6, prof_pre / 1e6, prof_key / 1e6, prof_dyn / 1e6, prof_sets / 1e6,
                 prof_tex / 1e6, prof_up / 1e6, prof_vtx / 1e6, prof_submit / 1e6);
        extern uint64_t prof_tex_checks, prof_tex_samples, prof_tex_full, prof_tex_full_bytes, prof_tex_dyn;
        n = strlen(stats_text);
        snprintf(stats_text + n, sizeof stats_text - n, " | tex checks %llu samples %llu full %llu (%.1f MB, dynamic %llu)",
                 (unsigned long long)prof_tex_checks, (unsigned long long)prof_tex_samples, (unsigned long long)prof_tex_full,
                 prof_tex_full_bytes / 1048576.0, (unsigned long long)prof_tex_dyn);
        n = strlen(stats_text);
        snprintf(stats_text + n, sizeof stats_text - n, " | pass ends:");
        for (int l = 0; l < 4096; l++)
            if (prof_end_line[l] > 20) { n = strlen(stats_text); snprintf(stats_text + n, sizeof stats_text - n, " %d:%u", l, prof_end_line[l]); }
        memset(prof_end_line, 0, sizeof prof_end_line);
        n = strlen(stats_text);
        snprintf(stats_text + n, sizeof stats_text - n, " | views created %llu | counters gpu %llu | pace %s, %llu frames over", (unsigned long long)prof_views_created,
                 (unsigned long long)stat_counters_gpu, pace_slow ? "30" : "60", (unsigned long long)stat_pace_over);
        stat_counters_gpu = stat_pace_over = 0;
        {
            extern uint64_t prof_vc_hits, prof_vc_bypass, prof_vc_copied, prof_vc_queries, prof_vc_scan_pages, prof_vc_scan_ns;
            n = strlen(stats_text);
            snprintf(stats_text + n, sizeof stats_text - n,  " | vcache %llu hit %llu in place %.1f MB copied, %llu queries %.2f ms, %llu pages written",
                     (unsigned long long)prof_vc_hits, (unsigned long long)prof_vc_bypass, prof_vc_copied / 1048576.0,
                     (unsigned long long)prof_vc_queries, prof_vc_scan_ns / 1e6, (unsigned long long)prof_vc_scan_pages);
            prof_vc_hits = prof_vc_bypass = prof_vc_copied = prof_vc_queries = prof_vc_scan_pages = prof_vc_scan_ns = 0;
            extern uint64_t prof_tex_watch_skips;
            n = strlen(stats_text);
            snprintf(stats_text + n, sizeof stats_text - n, " | tex unwritten %llu", (unsigned long long)prof_tex_watch_skips);
            prof_tex_watch_skips = 0;
        }
        pthread_mutex_lock(&wait_tab_lock);
        for (int i = 0; i < 12 && wait_tab[i].why; i++) {
            n = strlen(stats_text);
            snprintf(stats_text + n, sizeof stats_text - n, "%s%s %llux %.0f ms", i ? "," : " | waits:", wait_tab[i].why,
                     (unsigned long long)wait_tab[i].n, wait_tab[i].ns / 1e6);
        }
        memset(wait_tab, 0, sizeof wait_tab);
        pthread_mutex_unlock(&wait_tab_lock);
        prof_views_created = 0;
        prof_tex_checks = prof_tex_samples = prof_tex_full = prof_tex_full_bytes = prof_tex_dyn = 0;
        prof_exec = prof_draw = prof_sets = prof_vtx = prof_submit = prof_pre = prof_key = prof_dyn = prof_tex = prof_up = prof_gpu = 0;
    }
    stat_draws = stat_skipped = stat_passes = stat_dispatches = stat_flushes = stat_wait_ns = 0;
    memset(stat_skip, 0, sizeof stat_skip);
    return stats_text;
}

static void st_defaults(void) {
    memset(&st, 0, sizeof st);
    for (int i = 0; i < 16; i++) {
        st.viewport[i][2] = 1280; st.viewport[i][3] = 720;
        st.scissor[i][2] = 16384; st.scissor[i][3] = 16384;
        st.depth_range[i][1] = 1.0f;
    }
    st.channel_mask = 0xFFFFFFFF;
    st.stencil_mask[0] = st.stencil_mask[1] = 0xFF;
    st.stencil_vmask[0] = st.stencil_vmask[1] = 0xFF;
    st.ds[1] = 1; st.ds[2] = 2;
    st.poly[1] = 1; st.poly[2] = 2;
    for (int i = 0; i < 8; i++) { st.blend[i][1] = 2; st.blend[i][2] = 1; st.blend[i][3] = 2; st.blend[i][4] = 1; st.blend[i][5] = 1; st.blend[i][6] = 1; }
}

void vk_exec_init(void) {
    prof = getenv("LARECOMP_VK_PROF") != NULL;
    if (prof) prof_up_ns = 0;
    if (g_vk.props.limits.timestampComputeAndGraphics) {
        VkQueryPoolCreateInfo qi = {.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, .queryType = VK_QUERY_TYPE_TIMESTAMP, .queryCount = SUBS * 2};
        if (vkCreateQueryPool(g_vk.dev, &qi, NULL, &prof_qp) != VK_SUCCESS) prof_qp = VK_NULL_HANDLE;
    }
    st_defaults();
}

void renderer_texture_scale(NvnTexture *t, float *sx, float *sy);
bool renderer_texture_presented(NvnTexture *t);
bool renderer_texture_first_write(NvnTexture *t);
bool renderer_texture_level_fresh(NvnTexture *t);
bool renderer_texture_frame_fresh(NvnTexture *t);
void renderer_texture_mark_presented(NvnTexture *t);
uint64_t renderer_present_count(void);
void renderer_save_texture_tex(TexBackend *b, const char *path);
static void renderer_save_texture_alpha(TexBackend *b, const char *path);
static float pass_sx = 1, pass_sy = 1;
static float vp_sx = 1, vp_sy = 1, vp_ox = 0, vp_oy = 0;
static bool vp_edge;  // this draw is boxed with the edge stretch (draw_): its scissor reaches the window's edges
static float tex_sc[2][64][2];
static uint32_t tex_wh[2][64][2];

// ================================================================== render passes
static VkFormat pass_color[8], pass_depth, pass_stencil;
static uint32_t pass_ncolor, pass_samples = 1, pass_w, pass_h, pass_layers = 1;
static int debug_pass_no;
static char debug_dir[96] = "build";  // where the debug frame's passes go: F9 gives each capture its own folder
void vk_debug_capture_dir(const char *dir) {
    snprintf(debug_dir, sizeof debug_dir, "%s", dir);
    mkdir("build", 0755);  // (a release copy has no build/ folder until something makes one: F9 saved nothing there)
    mkdir(debug_dir, 0755);
    debug_pass_no = 0;
}

// Redundant-state filter: what draw() last set in the current command buffer, so unchanged pipeline binds, dynamic
// state and vertex / index buffer binds are not recorded again (a draw used to issue ~20 vkCmd* calls; most repeat the
// previous draw's). Forgotten (ss_forget) whenever something else may have recorded state: a new command buffer, a new
// render pass (present, ImGui, post-processing and copies all run between game passes) and the clear pipeline.
// Descriptor sets are not filtered: every draw writes new ones (sharing identical sets within a submission was tried:
// a third matched, but comparing them cost more than allocating and writing them on NVIDIA).
// LARECOMP_VK_STATE_FILTER=0: every draw sets everything, as before.
enum { SS_PIPE = 1 << 0, SS_DT = 1 << 1, SS_DW = 1 << 2, SS_DOP = 1 << 3, SS_STEN = 1 << 4, SS_SFACE0 = 1 << 5, SS_SFACE1 = 1 << 6,
       SS_BC = 1 << 7, SS_CULL = 1 << 8, SS_FF = 1 << 9, SS_TOPO = 1 << 10, SS_PRE = 1 << 11, SS_DBE = 1 << 12, SS_DB = 1 << 13,
       SS_VP = 1 << 14, SS_SC = 1 << 15, SS_IB = 1 << 16, SS_RD = 1 << 17 };
static struct {
    uint32_t known;  // SS_* bits: the value below is what the command buffer has
    uint32_t vb_known;  // per vertex binding
    VkPipeline pipe;
    VkBool32 dt, dw, sten, pre, dbe, rd;
    VkCompareOp dop;
    uint32_t sface[2][7];  // fail, pass, depth fail, compare, compare mask, write mask, reference
    float bc[4], db[3];
    VkCullModeFlags cull;
    VkFrontFace ff;
    VkPrimitiveTopology topo;
    VkViewport vp;
    VkRect2D sc;
    VkBuffer ib; VkDeviceSize io; VkIndexType it;
    VkBuffer vb[17]; VkDeviceSize vo[17];
} ss;
static int ss_on = -1;
static void ss_forget(void) { ss.known = 0; ss.vb_known = 0; }
static bool ss_enabled(void) {
    if (ss_on < 0) { const char *e = getenv("LARECOMP_VK_STATE_FILTER"); ss_on = !e || atoi(e) != 0; }
    return ss_on;
}
// true: the state must be recorded (and is remembered as known)
static inline bool ss_need(uint32_t bit, bool same) {
    if (ss_on && (ss.known & bit) && same) return false;
    ss.known |= bit;
    return true;
}

static void vk_end_pass_at(int line);
void vk_end_pass(void) { vk_end_pass_at(0); }
#define vk_end_pass() vk_end_pass_at(__LINE__)
static NvnTexture *pass_color0;  // (debug frame) the colour target the open pass renders to: st.rt may hold the next
                                 // pass's targets already when it ends
static void vk_end_pass_at(int line) {
    if (!in_pass) return;
    if (prof && line < 4096) prof_end_line[line]++;
    oq_end_segment();  // (a query can't outlive its pass: the next pass begins another segment)
    vkCmdEndRendering(vk_cmd());
    in_pass = false;
    if (g_debug_frame && pass_color0 && pass_color0->backend) {
        char path[256];
        static uint64_t debug_pass_frame = ~0ull;
        static int multi = -1;
        if (multi < 0) multi = getenv("LARECOMP_DEBUG_FRAMES") != NULL;
        if (multi && renderer_present_count() != debug_pass_frame) { debug_pass_frame = renderer_present_count(); debug_pass_no = 0; }
        if (multi) snprintf(path, sizeof path, "%s/pass_%llu_%03d.png", debug_dir, (unsigned long long)debug_pass_frame, debug_pass_no++);
        else snprintf(path, sizeof path, "%s/pass_%03d.png", debug_dir, debug_pass_no++);
        // (LARECOMP_DEBUG_ALPHA=1: with the target's alpha, as the game left it - the map's see-through parts, issue #53;
        // else opaque, as the window would show the target)
        static int alpha = -1;
        if (alpha < 0) alpha = getenv("LARECOMP_DEBUG_ALPHA") != NULL;
        if (alpha) renderer_save_texture_alpha(pass_color0->backend, path);
        else renderer_save_texture_tex(pass_color0->backend, path);
    }
}

static uint32_t level_extent(uint32_t v, uint32_t lv) { v >>= lv; return v ? v : 1; }

static void begin_pass(void) {
    if (in_pass && !st.rt_dirty) return;
    vk_end_pass();
    if (dl_on == 2) renderer_flush();  // (LARECOMP_VK_DEVLOST_TRACE=2: each pass its own submission)
    st.rt_dirty = false;
    if (g_debug_frame && st.rt.ncolor && st.rt.color[0] && st.rt.color[0]->backend && getenv("LARECOMP_DEBUG_PREPASS")) {
        char path[64];  // (debug) the target as the pass finds it: pre_NNN.png next to pass_NNN.png
        snprintf(path, sizeof path, "%s/pre_%03d.png", debug_dir, debug_pass_no);
        renderer_save_texture_tex(st.rt.color[0]->backend, path);
    }
    pass_color0 = st.rt.ncolor ? st.rt.color[0] : NULL;
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);  // passes, copies and dispatches see each other's results
    {
        NvnTexture *t0n = st.rt.ncolor ? st.rt.color[0] : NULL;
        dl_note("pass %d color %ux%u fmt %#x depth %p", st.rt.ncolor, t0n ? t0n->width : 0, t0n ? t0n->height : 0, t0n ? t0n->format : 0,
                (void *)st.rt.depth);
    }
    if (g_gpuprof_frame) {
        NvnTexture *t0 = st.rt.ncolor ? st.rt.color[0] : NULL;
        gp_mark(cb, "pass: %d color %ux%u fmt %#x, depth %s", st.rt.ncolor, t0 ? t0->width : 0, t0 ? t0->height : 0,
                t0 ? t0->format : 0, st.rt.depth ? "yes" : "no");
    }
    VkRenderingAttachmentInfo ca[8], da = {0}, sa = {0};
    uint32_t w = 0, minw = UINT32_MAX, minh = UINT32_MAX;  // w: first attachment seen
    uint32_t layers = UINT32_MAX;  // bound by every attachment (array / cube targets: all theirs, textures.c)
    pass_ncolor = (uint32_t)st.rt.ncolor;
    pass_samples = 1;
    for (int i = 0; i < st.rt.ncolor; i++) {
        NvnTexture *t = st.rt.color[i];
        ca[i] = (VkRenderingAttachmentInfo){.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        pass_color[i] = VK_FORMAT_UNDEFINED;
        if (!t) continue;
        renderer_mark_gpu_owned(t);
        VkImageView v = vk_view(t, &st.rt.cview[i], st.rt.has_cview[i], true, TEXTYPE_2D);
        TexBackend *b = t->backend;
        if (!v) continue;
        ca[i].imageView = v;
        ca[i].imageLayout = VK_IMAGE_LAYOUT_GENERAL;
        ca[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        ca[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        bool fresh = (int)renderer_texture_level_fresh(t) | (int)renderer_texture_frame_fresh(t);  // both: each marks its state
        if (renderer_texture_first_write(t) || fresh) {
            ca[i].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
            ca[i].clearValue.color.float32[3] = fresh ? 0.0f : 1.0f;
        }
        pass_color[i] = st.rt.has_cview[i] && (st.rt.cview[i].setmask & 4) && vk_format(t->format) == b->format
                      ? vk_format(st.rt.cview[i].format) : b->format;
        uint32_t lv = st.rt.has_cview[i] && (st.rt.cview[i].setmask & 1) ? st.rt.cview[i].base_level : 0;
        uint32_t ew = level_extent(b->width, lv), eh = level_extent(b->height, lv);
        if (g_debug_frame)
            LOG("[pass] color%d %p @%llx %ux%u f%#x: image %ux%u lv %u -> %ux%u, %s\n", i, (void *)t,
                (unsigned long long)t->addr, t->width, t->height, t->format, b->width, b->height, lv, ew, eh, ca[i].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR ? "CLEAR" : "load");
        if (!w) { renderer_texture_scale(t, &pass_sx, &pass_sy); w = ew; }
        if (ew < minw) minw = ew;
        if (eh < minh) minh = eh;
        uint32_t rl = vk_render_layers(t, &st.rt.cview[i], st.rt.has_cview[i]);
        if (rl < layers) layers = rl;
        pass_samples = b->samples;
        static int log_cube = -1;  // LARECOMP_LOG_CUBE_PASS: passes into cube targets (MPR's reflection probe blend)
        if (log_cube < 0) log_cube = getenv("LARECOMP_LOG_CUBE_PASS") != NULL;
        static uint64_t cube_logged = ~0ull;
        if (log_cube && rl == 6 && cube_logged != renderer_present_count()) {
            cube_logged = renderer_present_count();
            LOG("[cube] frame %llu: pass into %p @%llx %ux%u f%#x target %u depth %u levels %u flags %#x stride %u, image %p "
                "refs %d %s\n", (unsigned long long)cube_logged, (void *)t, (unsigned long long)t->addr, t->width, t->height,
                t->format, t->target, t->depth, t->levels, t->flags, (unsigned)t->stride, (void *)b, b->refs,
                b->uploaded ? "uploaded" : "");
        }
    }
    pass_depth = pass_stencil = VK_FORMAT_UNDEFINED;
    bool has_d = false, has_s = false;
    if (st.rt.depth) {
        renderer_mark_gpu_owned(st.rt.depth);
        VkImageView v = vk_view(st.rt.depth, &st.rt.dview, st.rt.has_dview, true, TEXTYPE_2D);
        TexBackend *b = st.rt.depth->backend;
        if (v && renderer_format_is_depth(st.rt.depth->format)) {
            VkRenderingAttachmentInfo a = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = v,
                                           .imageLayout = VK_IMAGE_LAYOUT_GENERAL, .loadOp = VK_ATTACHMENT_LOAD_OP_LOAD,
                                           .storeOp = VK_ATTACHMENT_STORE_OP_STORE};
            if (b->aspect & VK_IMAGE_ASPECT_DEPTH_BIT) { da = a; has_d = true; pass_depth = b->format; }
            if (b->aspect & VK_IMAGE_ASPECT_STENCIL_BIT) { sa = a; has_s = true; pass_stencil = b->format; }
            uint32_t lv = st.rt.has_dview && (st.rt.dview.setmask & 1) ? st.rt.dview.base_level : 0;
            uint32_t ew = level_extent(b->width, lv), eh = level_extent(b->height, lv);
            if (g_debug_frame)
                LOG("[pass] depth %p %ux%u f%#x: image %ux%u lv %u -> %ux%u\n", (void *)st.rt.depth, st.rt.depth->width,
                    st.rt.depth->height, st.rt.depth->format, b->width, b->height, lv, ew, eh);
            if (!w) { renderer_texture_scale(st.rt.depth, &pass_sx, &pass_sy); w = ew; }
            if (ew < minw) minw = ew;
            if (eh < minh) minh = eh;
            uint32_t rl = vk_render_layers(st.rt.depth, &st.rt.dview, st.rt.has_dview);
            if (rl < layers) layers = rl;
            if (!pass_ncolor) pass_samples = b->samples;
        }
    }
    if (!w) { pass_sx = pass_sy = 1; minw = minh = 16; }
    pass_w = minw; pass_h = minh;
    pass_layers = layers == UINT32_MAX ? 1 : layers;
    VkRenderingInfo ri = {.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .renderArea = {{0, 0}, {minw, minh}}, .layerCount = pass_layers,
                          .colorAttachmentCount = pass_ncolor, .pColorAttachments = ca,
                          .pDepthAttachment = has_d ? &da : NULL, .pStencilAttachment = has_s ? &sa : NULL};
    vk_begin_rendering(cb, &ri, pass_color, pass_depth ? pass_depth : pass_stencil, pass_samples);
    ss_forget();  // (whatever ran between the passes may have set its own state)
    in_pass = true;
    oq_begin_segment();
    vp_sx = pass_sx; vp_sy = pass_sy; vp_ox = 0; vp_oy = 0;
    stat_passes++;
}

static void pass_size(int *w, int *h) {
    *w = *h = 0;
    for (int i = 0; i < st.rt.ncolor && !*w; i++)
        if (st.rt.color[i]) { *w = (int)st.rt.color[i]->width; *h = (int)st.rt.color[i]->height; }
    if (!*w && st.rt.depth) { *w = (int)st.rt.depth->width; *h = (int)st.rt.depth->height; }
    *w = (int)lroundf(*w * pass_sx);
    *h = (int)lroundf(*h * pass_sy);
}

static VkRect2D scissor_rect(void) {
    int w, h;
    pass_size(&w, &h);
    if (!w) return (VkRect2D){{0, 0}, {pass_w, pass_h}};
    int x = st.scissor[0][0], y = st.scissor[0][1], sw = st.scissor[0][2], sh = st.scissor[0][3];
    if (vp_sx != 1 || vp_sy != 1 || vp_ox != 0 || vp_oy != 0) {
        double x0 = floor(x * (double)vp_sx + vp_ox), y0 = floor(y * (double)vp_sy + vp_oy);
        double x1 = ceil(((double)x + sw) * vp_sx + vp_ox), y1 = ceil(((double)y + sh) * vp_sy + vp_oy);
        if (vp_edge && x <= 0) x0 = 0;  // (the edge stretch draws past the box's sides)
        if (vp_edge && st.rt.ncolor && st.rt.color[0] && (uint32_t)x + (uint32_t)sw >= st.rt.color[0]->width) x1 = 1e9;
        if (vp_edge && y <= 0) y0 = 0;
        if (vp_edge && st.rt.ncolor && st.rt.color[0] && (uint32_t)y + (uint32_t)sh >= st.rt.color[0]->height) y1 = 1e9;
        if (sw >= 16384) x1 = 1e9;
        if (sh >= 16384) y1 = 1e9;
        if (x1 > 1e9) x1 = 1e9;
        if (y1 > 1e9) y1 = 1e9;
        x = (int)x0; y = (int)y0; sw = (int)(x1 - x0); sh = (int)(y1 - y0);
    }
    if (x < 0) { sw += x; x = 0; }
    if (y < 0) { sh += y; y = 0; }
    if (w > (int)pass_w) w = (int)pass_w;
    if (h > (int)pass_h) h = (int)pass_h;
    if (x >= w || y >= h) { x = y = 0; sw = sh = 0; }
    if (x + sw > w) sw = w - x;
    if (y + sh > h) sh = h - y;
    if (sw < 0) sw = 0;
    if (sh < 0) sh = 0;
    return (VkRect2D){{x, y}, {(uint32_t)sw, (uint32_t)sh}};
}

static void apply_scissor(void) {
    VkRect2D r = scissor_rect();
    if (!ss_need(SS_SC, !memcmp(&r, &ss.sc, sizeof r))) return;
    ss.sc = r;
    vkCmdSetScissor(vk_cmd(), 0, 1, &r);
}

// ---- Temporal upscalers: NVIDIA DLSS (dlss.cpp; Video tab "NVIDIA DLSS") and AMD FSR 3 / FSR 4 (fsr.cpp; Video tab
// "Upscaler"). What they need from the frame (named dlss_* as DLSS came first; tu_kind says which one runs). The game
// has no temporal anti-aliasing, so nothing here comes for free:
// - jitter: the scene passes (a colour target of the game image's size with a depth target, one layer) are drawn
//   with the viewport shifted by a sub-pixel amount: the same as jittering the projection, without touching a shader.
// - depth: the biggest depth target drawn into with depth writes this frame. The game clears it for later passes
//   (the weapon, the HUD), so it is copied (dlss_snapshot) just before the first clear that follows drawing.
// - reverse-Z: voted per frame from the depth function of the draws that write depth (GREATER / GEQUAL: 1 at the
//   camera) and from the clear value (0 = reverse-Z); DLSS gets the DepthInverted flag. LARECOMP_DLSS_DEPTH=
//   normal|inverted overrides, and the verdict is in the log ("[dlss] depth ...").
// - motion vectors: the game makes none, so they're the camera's (dlss_mv): every world draw (depth range from
//   0.039 to 1 - NCustomRender's world group) has the camera's block in vertex cbuf 3: its view-projection (16 floats,
//   column-major, OpenGL clip space) at +0, the projection at +352 (dlss_note_camera). Each pixel's depth, through
//   this frame's view-projection back into the world and the last frame's out again, gives where it was. Depths
//   under 0.039 (the gun 0.0098-0.0387, the helmet and HUD under 0.005) move with the camera: zero. So do the pixels
//   the helmet and HUD draw over the world without writing depth: the game image is copied just before its first
//   camera-attached draw (dlss_before_draw), and what changed since is HUD. Without a camera for both frames (menus,
//   movies), zeros. LARECOMP_TU_NO_MOTION=1: zeros always (as before 2026-11-16); LARECOMP_TU_NO_HUD_MASK=1: no HUD copy.
// LARECOMP_DLSS_JITTER_FLIP=1 negates the jitter DLSS / FSR is told, if the image shimmers or doubles while still.
int vk_stereo_mode(void);
static struct {
    uint32_t w, h, ow, oh;      // the game image of the last frame, and its place in the window
    TexBackend *depth;          // this frame's scene depth
    bool drawn;                 // drawn into since its last clear
    int inv, norm;              // this frame's reverse-Z votes
    int verdict;                // 0 not known yet, 1 normal, 2 inverted
    TexBackend snap;            // the depth before its first clear this frame
    bool snap_valid;            // snap holds this frame's depth
    float jx, jy;               // the jitter drawn with this frame (0 when no pass took it)
    bool jit_done;              // this frame's jitter is chosen
    float jnext_x, jnext_y;
    bool had;                   // a frame went through DLSS already (else: reset the history)
    bool ready;                 // the last frame had its depth: jitter is only drawn when DLSS will take the frame
    int kind;                   // the upscaler of the last frame that went through one (tu_kind)
    bool broken;                // the last frame's upscale failed: frames aren't jittered until one works
    float vp[16], vp_prev[16];  // this frame's and the last frame's camera (view-projection, column-major)
    bool vp_ok, vp_prev_ok;
    float zworld;               // where the world's depth range starts (0.039)
    float fov_y;                // the camera's field of view up and down (radians)
    TexBackend hud;             // the game image just before its first camera-attached draw (the HUD) this frame
    const TexBackend *hud_of;   // the image it is of (hud_valid)
    bool hud_valid;
    const TexBackend *shown[3]; // the last frames' presented images
} dl;

// Which temporal upscaler takes the frames: 0 none, 1 NVIDIA DLSS (its checkbox wins), 3 / 4 AMD FSR 3 / FSR 4 (the
// Upscaler choice; FSR 4 where this GPU has it, else FSR 3)
static int tu_kind(void) {
    if (vk_stereo_mode()) return 0;  // (stereoscopic 3D: two pictures a frame, one history)
    if (g_settings.dlss && dlss_available()) return 1;
    if (g_settings.upscaler == UPSCALE_FSR4 && fsr_available(4)) return 4;
    if ((g_settings.upscaler == UPSCALE_FSR4 || g_settings.upscaler == UPSCALE_FSR3) && fsr_available(3)) return 3;
    return 0;
}
static bool dlss_wanted(void) { return tu_kind() != 0; }

static bool dlss_depth_ok(const TexBackend *b) {
    if (!b || !b->image || !(b->aspect & VK_IMAGE_ASPECT_DEPTH_BIT) || b->layers > 1 || b->samples > 1) return false;
    if (dl.w) return b->width == dl.w && b->height == dl.h;  // (the game image's size: not shadow maps, probes)
    return !dl.depth || (uint64_t)b->width * b->height >= (uint64_t)dl.depth->width * dl.depth->height;
}

// A draw that writes depth (fn: NVN's depth function)
static void dlss_note_draw(NvnTexture *t, uint8_t fn) {
    if (!dlss_wanted() || !t) return;
    TexBackend *b = t->backend;
    if (!dlss_depth_ok(b)) return;
    dl.depth = b;
    dl.drawn = true;
    if (fn == 5 || fn == 7) dl.inv++;
    else if (fn == 2 || fn == 4) dl.norm++;
}

// A world draw that writes depth (zn: where its depth range starts): the frame's camera from its vertex cbuf 3, the
// first one a frame. Taken only when cbuf 3 is the camera's block: 544 bytes, a perspective projection at +352.
static void dlss_note_camera(uint32_t vcbuf_mask, float zn) {
    if (dl.vp_ok || !dlss_wanted() || !((vcbuf_mask >> 3) & 1)) return;
    Range u = st.ubuf[0][0];
    if (!u.addr || u.size < 544) return;
    const float *f = (const float *)(uintptr_t)u.addr, *p = f + 88;
    if (!(p[0] > 0.1f && p[5] > 0.1f && p[11] == -1.0f && p[15] == 0.0f && p[1] == 0 && p[2] == 0 && p[3] == 0 &&
          p[4] == 0 && p[6] == 0 && p[7] == 0 && p[12] == 0 && p[13] == 0))
        return;
    if (!(fabsf(f[5]) > 0.1f && isfinite(f[12]) && isfinite(f[15]))) return;  // (the view-projection at +0)
    memcpy(dl.vp, f, sizeof dl.vp);
    dl.vp_ok = true;
    dl.zworld = zn;
    dl.fov_y = 2 * atanf(1 / p[5]);
}

static VkFormat raw_format(const TexBackend *b);
// Before a draw's pass begins: the first camera-attached draw (depth range under 0.039, not the gun's) into the image
// that gets presented, after the world: the image as it is, copied into dl.hud (the HUD mask, dlss_mv)
static void dlss_before_draw(void) {
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_TU_NO_HUD_MASK") != NULL || getenv("LARECOMP_TU_NO_MOTION") != NULL;
    if (off || !dl.vp_ok || dl.hud_valid || !st.rt.ncolor || !st.rt.color[0] || !dlss_wanted()) return;
    float zn = st.depth_range[0][0], zf = st.depth_range[0][1];
    if (!(zf > 0 && zf < 0.0391f) || zn == 0.009765623f) return;
    TexBackend *c = st.rt.color[0]->backend;
    if (!c || !c->image || c->width != dl.w || c->height != dl.h || c->layers > 1 || c->samples > 1 ||
        !(c->aspect & VK_IMAGE_ASPECT_COLOR_BIT) || (c != dl.shown[0] && c != dl.shown[1] && c != dl.shown[2]))
        return;
    TexBackend *d = &dl.hud;
    VkFormat f = raw_format(c);
    if (d->image && (d->width != c->width || d->height != c->height || d->format != f)) {
        vk_views_forget(d);
        vk_defer_image(d->image, d->mem);
        d->image = VK_NULL_HANDLE;
        d->mem = VK_NULL_HANDLE;
    }
    vk_end_pass();  // (first: the new image's layout barrier can't go inside a pass)
    VkCommandBuffer cb = vk_cmd();
    if (!d->image) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = f,
                                .extent = {c->width, c->height, 1}, .mipLevels = 1, .arrayLayers = 1,
                                .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = f; d->width = c->width; d->height = c->height; d->depth = 1; d->layers = 1; d->levels = 1;
        d->samples = 1; d->aspect = VK_IMAGE_ASPECT_COLOR_BIT; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        vk_image_init_layout(cb, d->image, d->aspect);
    }
    vk_full_barrier(cb);
    VkImageCopy cp = {.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                      .extent = {c->width, c->height, 1}};
    vkCmdCopyImage(cb, c->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &cp);
    vk_full_barrier(cb);
    dl.hud_valid = true;
    dl.hud_of = c;
}

static void dlss_snapshot(TexBackend *src) {
    TexBackend *d = &dl.snap;
    if (d->image && (d->width != src->width || d->height != src->height || d->format != src->format)) {
        vk_views_forget(d);
        vk_defer_image(d->image, d->mem);
        d->image = VK_NULL_HANDLE;
        d->mem = VK_NULL_HANDLE;
    }
    vk_end_pass();  // (first: the new image's layout barrier can't go inside a pass)
    VkCommandBuffer cb = vk_cmd();
    if (!d->image) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = src->format,
                                .extent = {src->width, src->height, 1}, .mipLevels = 1, .arrayLayers = 1,
                                .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = src->format; d->width = src->width; d->height = src->height; d->depth = 1; d->layers = 1; d->levels = 1;
        d->samples = 1; d->aspect = src->aspect; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        vk_image_init_layout(cb, d->image, d->aspect);
    }
    vk_full_barrier(cb);
    VkImageCopy c = {.srcSubresource = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 0, 1}, .dstSubresource = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 0, 1},
                     .extent = {src->width, src->height, 1}};
    vkCmdCopyImage(cb, src->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &c);
    vk_full_barrier(cb);
    dl.snap_valid = true;
}

// A depth clear is about to run (v: its value)
static void dlss_before_depth_clear(NvnTexture *t, float v) {
    if (!dlss_wanted() || !t) return;
    TexBackend *b = t->backend;
    if (!dlss_depth_ok(b)) return;
    if (v <= 0.0f) dl.inv++;
    else if (v >= 1.0f) dl.norm++;
    if (b == dl.depth && dl.drawn && !dl.snap_valid) dlss_snapshot(b);
    dl.drawn = false;
}

// The viewport of a scene pass, shifted by this frame's jitter
static void dlss_jitter_viewport(float *x, float *y) {
    if (!dl.w || !dl.ready || !dlss_wanted() || pass_layers != 1) return;
    // (depth-only passes too: the game's depth pre-pass, which the colour passes after it test EQUAL against - with
    // only those jittered, the floor and the arm cannon went black every other frame)
    if (!st.rt.depth) return;
    const TexBackend *c = st.rt.ncolor && st.rt.color[0] ? st.rt.color[0]->backend : st.rt.depth->backend;
    if (!c || c->width != dl.w || c->height != dl.h) return;
    if (!dl.jit_done) {
        dl.jit_done = true;
        if (tu_kind() == 1) dlss_jitter(dl.w, dl.ow ? dl.ow : dl.w, &dl.jnext_x, &dl.jnext_y);
        else fsr_jitter(dl.w, dl.ow ? dl.ow : dl.w, &dl.jnext_x, &dl.jnext_y);
    }
    dl.jx = dl.jnext_x; dl.jy = dl.jnext_y;
    *x += dl.jx;
    *y += dl.jy;
}

// Metal convention (y up in NDC, origin top-left) through a negative-height viewport.
static void set_viewport(float x, float y, float w, float h, float zn, float zf) {
    if (w <= 0) w = 1;
    if (h == 0) h = 1;
    dlss_jitter_viewport(&x, &y);
    VkViewport vp = {x, y + h, w, -h, fminf(fmaxf(zn, 0), 1), fminf(fmaxf(zf, 0), 1)};
    if (!ss_need(SS_VP, !memcmp(&vp, &ss.vp, sizeof vp))) return;
    ss.vp = vp;
    vkCmdSetViewport(vk_cmd(), 0, 1, &vp);
}

// ================================================================== clears
static VkPipelineLayout pc_layout(void) {  // push constants only (clears)
    static VkPipelineLayout l;
    if (!l) {
        VkPushConstantRange r = {VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, 32};
        VkPipelineLayoutCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, .pushConstantRangeCount = 1,
                                         .pPushConstantRanges = &r};
        VK_CHECK(vkCreatePipelineLayout(g_vk.dev, &ci, NULL, &l));
    }
    return l;
}

static const VkDynamicState DYN[] = {
    VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_DEPTH_BIAS, VK_DYNAMIC_STATE_BLEND_CONSTANTS,
    VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK, VK_DYNAMIC_STATE_STENCIL_WRITE_MASK, VK_DYNAMIC_STATE_STENCIL_REFERENCE,
    VK_DYNAMIC_STATE_CULL_MODE, VK_DYNAMIC_STATE_FRONT_FACE, VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY,
    VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE, VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,
    VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE, VK_DYNAMIC_STATE_STENCIL_OP, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE,
    VK_DYNAMIC_STATE_PRIMITIVE_RESTART_ENABLE, VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE};
#define NDYN (sizeof DYN / sizeof DYN[0])

// Fixed-function state that isn't part of a pipeline is set explicitly on every bind (it persists across pipelines).
static void dyn_defaults(VkCommandBuffer cb) {
    vkCmdSetDepthBias(cb, 0, 0, 0);
    vkCmdSetDepthBiasEnable(cb, VK_FALSE);
    float bc[4] = {0, 0, 0, 0};
    vkCmdSetBlendConstants(cb, bc);
    vkCmdSetStencilCompareMask(cb, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF);
    vkCmdSetStencilWriteMask(cb, VK_STENCIL_FACE_FRONT_AND_BACK, 0xFF);
    vkCmdSetStencilReference(cb, VK_STENCIL_FACE_FRONT_AND_BACK, 0);
    vkCmdSetCullMode(cb, VK_CULL_MODE_NONE);
    vkCmdSetFrontFace(cb, VK_FRONT_FACE_COUNTER_CLOCKWISE);
    vkCmdSetPrimitiveTopology(cb, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
    vkCmdSetDepthTestEnable(cb, VK_FALSE);
    vkCmdSetDepthWriteEnable(cb, VK_FALSE);
    vkCmdSetDepthCompareOp(cb, VK_COMPARE_OP_ALWAYS);
    vkCmdSetStencilTestEnable(cb, VK_FALSE);
    vkCmdSetStencilOp(cb, VK_STENCIL_FACE_FRONT_AND_BACK, VK_STENCIL_OP_KEEP, VK_STENCIL_OP_KEEP, VK_STENCIL_OP_KEEP,
                      VK_COMPARE_OP_ALWAYS);
    vkCmdSetPrimitiveRestartEnable(cb, VK_FALSE);
    vkCmdSetRasterizerDiscardEnable(cb, VK_FALSE);
}

typedef struct { uint64_t key; VkPipeline pipe; } PipeEnt;
#define CLEAR_TAB 256
static PipeEnt clear_tab[CLEAR_TAB];

static VkPipeline clear_pipeline(int index, int kind, uint32_t mask, bool depth, bool stencil) {
    uint64_t key = 0xcbf29ce484222325ull;
#define MIX(v) do { uint64_t v_ = (uint64_t)(v); for (int b_ = 0; b_ < 8; b_++) { key ^= (v_ >> (b_ * 8)) & 0xFF; key *= 0x100000001B3ull; } } while (0)
    MIX(index); MIX(kind); MIX(mask); MIX(depth); MIX(stencil); MIX(pass_ncolor); MIX(pass_depth); MIX(pass_stencil); MIX(pass_samples);
    for (uint32_t i = 0; i < pass_ncolor; i++) MIX(pass_color[i]);
    uint32_t slot = (uint32_t)key & (CLEAR_TAB - 1);
    for (int p = 0; p < CLEAR_TAB; p++, slot = (slot + 1) & (CLEAR_TAB - 1)) {
        if (clear_tab[slot].key == key) return clear_tab[slot].pipe;
        if (!clear_tab[slot].key) break;
    }
    char fsname[32];
    if (index >= 0) snprintf(fsname, sizeof fsname, "clear.frag.%c%d", kind == 1 ? 'i' : kind == 2 ? 'u' : 'f', index);
    else snprintf(fsname, sizeof fsname, "clear.frag.none");
    VkPipelineShaderStageCreateInfo stages[2] = {
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_VERTEX_BIT,
         .module = vk_builtin_shader("clear.vert"), .pName = "main"},
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
         .module = vk_builtin_shader(fsname), .pName = "main"}};
    VkPipelineVertexInputStateCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo ia = {.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                                                 .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
    VkPipelineViewportStateCreateInfo vs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, .viewportCount = 1, .scissorCount = 1};
    VkPipelineRasterizationStateCreateInfo rs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
                                                 .polygonMode = VK_POLYGON_MODE_FILL, .lineWidth = 1};
    VkPipelineMultisampleStateCreateInfo ms = {.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                                               .rasterizationSamples = (VkSampleCountFlagBits)pass_samples};
    VkPipelineDepthStencilStateCreateInfo ds = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState cba[8] = {0};
    for (uint32_t i = 0; i < pass_ncolor; i++)
        if ((int)i == index) cba[i].colorWriteMask = mask & 0xF;
    VkPipelineColorBlendStateCreateInfo cb = {.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
                                              .attachmentCount = pass_ncolor, .pAttachments = cba};
    VkPipelineDynamicStateCreateInfo dy = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
                                           .dynamicStateCount = NDYN, .pDynamicStates = DYN};
    if (!g_vk.eds) {  // (no extended dynamic state: what clear() otherwise sets dynamically)
        ds.depthTestEnable = ds.depthWriteEnable = depth;
        ds.depthCompareOp = VK_COMPARE_OP_ALWAYS;
        ds.stencilTestEnable = stencil;
        ds.front = ds.back = (VkStencilOpState){VK_STENCIL_OP_KEEP, VK_STENCIL_OP_REPLACE, VK_STENCIL_OP_REPLACE,
                                                VK_COMPARE_OP_ALWAYS, 0xFF, 0xFF, 0};
    }
    VkPipelineRenderingCreateInfo rinfo = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO, .colorAttachmentCount = pass_ncolor,
                                           .pColorAttachmentFormats = pass_color, .depthAttachmentFormat = pass_depth,
                                           .stencilAttachmentFormat = pass_stencil};
    VkGraphicsPipelineCreateInfo pi = {.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, .pNext = &rinfo, .stageCount = 2,
                                       .pStages = stages, .pVertexInputState = &vi, .pInputAssemblyState = &ia, .pViewportState = &vs,
                                       .pRasterizationState = &rs, .pMultisampleState = &ms, .pDepthStencilState = &ds,
                                       .pColorBlendState = &cb, .pDynamicState = &dy, .layout = pc_layout()};
    VkPipeline p = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(g_vk.dev, g_vk.pcache, 1, &pi, NULL, &p) != VK_SUCCESS) LOG("[vk] clear pipeline failed\n");
    clear_tab[slot].key = key;
    clear_tab[slot].pipe = p;
    return p;
}

static void clear(int index, int kind, const void *color, uint32_t mask, bool depth, float dval, bool stencil, uint32_t sval,
                  uint32_t smask) {
    if (g_debug_frame)
        LOG("[clear] index %d kind %d mask %#x depth %d (%.3f) stencil %d (%u/%#x) | rt %d %p depth %p | scissor %d %d %d %d\n",
            index, kind, mask, depth, dval, stencil, sval, smask, st.rt.ncolor, st.rt.ncolor ? (void *)st.rt.color[0] : NULL,
            (void *)st.rt.depth, st.scissor[0][0], st.scissor[0][1], st.scissor[0][2], st.scissor[0][3]);
    begin_pass();
    VkCommandBuffer cb = vk_cmd();
    vp_sx = pass_sx; vp_sy = pass_sy; vp_ox = 0; vp_oy = 0;
    VkRect2D rect = scissor_rect();
    if (!rect.extent.width || !rect.extent.height) return;
    if (index >= 0 && (index >= (int)pass_ncolor || pass_color[index] == VK_FORMAT_UNDEFINED)) return;
    bool simple = (index < 0 || (mask & 0xF) == 0xF) && (!stencil || (smask & 0xFF) == 0xFF);
    if (simple) {
        VkClearAttachment a[2];
        uint32_t n = 0;
        if (index >= 0) {
            a[n] = (VkClearAttachment){.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .colorAttachment = (uint32_t)index};
            memcpy(a[n].clearValue.color.float32, color, 16);
            n++;
        }
        VkImageAspectFlags dsa = (depth && pass_depth ? VK_IMAGE_ASPECT_DEPTH_BIT : 0) | (stencil && pass_stencil ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
        if (dsa) a[n++] = (VkClearAttachment){.aspectMask = dsa, .clearValue.depthStencil = {dval, sval}};
        VkClearRect cr = {rect, 0, pass_layers};
        if (n) vkCmdClearAttachments(cb, n, a, 1, &cr);
        return;
    }
    VkPipeline p = clear_pipeline(index, kind, mask, depth, stencil);
    if (!p) return;
    vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
    ss_forget();  // (its own pipeline and state: the next draw sets everything again)
    dyn_defaults(cb);
    if (depth) { vkCmdSetDepthTestEnable(cb, VK_TRUE); vkCmdSetDepthWriteEnable(cb, VK_TRUE); }
    if (stencil) {
        vkCmdSetStencilTestEnable(cb, VK_TRUE);
        vkCmdSetStencilOp(cb, VK_STENCIL_FACE_FRONT_AND_BACK, VK_STENCIL_OP_KEEP, VK_STENCIL_OP_REPLACE, VK_STENCIL_OP_REPLACE,
                          VK_COMPARE_OP_ALWAYS);
        vkCmdSetStencilWriteMask(cb, VK_STENCIL_FACE_FRONT_AND_BACK, smask);
        vkCmdSetStencilReference(cb, VK_STENCIL_FACE_FRONT_AND_BACK, sval);
    }
    int w, h;
    pass_size(&w, &h);
    VkViewport vp = {0, 0, (float)(w ? w : (int)pass_w), (float)(h ? h : (int)pass_h), 0, 1};
    vkCmdSetViewport(cb, 0, 1, &vp);
    vkCmdSetScissor(cb, 0, 1, &rect);
    float pc[8] = {0};
    if (color) memcpy(pc, color, 16);
    pc[4] = dval;
    vkCmdPushConstants(cb, pc_layout(), VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, 32, pc);
    vkCmdDraw(cb, 3, 1, 0, 0);
}

// ================================================================== programs
#define MAX_BIND 96
#define TEX_ARRAY_MAX 8  // (the translator's bindless texture arrays: TEXB_ARRAY elements)
typedef struct {
    ShaderInfo *vi, *fi, *gi;
    uint64_t code[3], cmax[3];  // translation inputs (copied: translated on the translator thread); [2]: geometry
    ShaderKey vkey, fkey, gkey;
    VkShaderModule vs, fs, gs;
    bool has_gs;  // a translated geometry shader (set 2), between the vertex and fragment shaders
    bool gs_emul;  // a geometry shader the vertex shader runs instead (gs_emul_sources); its cbufs: set 2
    VkBindingInfo binds[MAX_BIND];
    int nbinds;
    VkDescriptorSetLayout set_layout[3];
    VkPipelineLayout layout;
    bool vs_uses_vid;
    _Atomic int state;  // 0 building, 1 ready, 2 failed
    VsSim *vsim;         // the vertex shader run on the CPU (cpu_vs_init; render thread), if it is a simple one
    int8_t vsim_state;   // 0 not tried, 1 built, 2 not a simple shader
    uint64_t ckey;            // its translation inputs' hash (shader record below; 0: none)
    struct ProgIn *in;        // those inputs, copied, until the shader record has them (record_program)
    struct PreProg *pre;      // a pre-loaded program (vk_preload_start): its recorded pipelines come with it
} Prog;
static void record_program(Prog *p, bool ok);
static void preload_compiled(Prog *p, bool ok);

static VkPipelineLayout make_layout(Prog *p, int nsets, VkShaderStageFlags s0, VkShaderStageFlags s1) {
    p->set_layout[0] = vk_set_layout(p->binds, p->nbinds, 0, s0);
    if (nsets > 1) p->set_layout[1] = vk_set_layout(p->binds, p->nbinds, 1, s1);
    if (nsets > 2)
        p->set_layout[2] = vk_set_layout(p->binds, p->nbinds, 2, p->gs_emul ? VK_SHADER_STAGE_VERTEX_BIT : VK_SHADER_STAGE_GEOMETRY_BIT);
    VkPipelineLayoutCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, .setLayoutCount = (uint32_t)nsets,
                                     .pSetLayouts = p->set_layout};
    VkPipelineLayout l;
    VK_CHECK(vkCreatePipelineLayout(g_vk.dev, &ci, NULL, &l));
    return l;
}

// (debug) a translation's name that stays the same between runs (code addresses don't): FNV-1a of the source
static uint64_t glsl_hash(const char *src) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (const char *p = src; *p; p++) { h ^= (uint8_t)*p; h *= 0x100000001B3ull; }
    return h;
}

static void save_glsl(const char *src, uint64_t addr, const char *suffix) {
    if (!getenv("LARECOMP_SAVE_MSL")) return;
    mkdir("build/glsl", 0755);
    char path[256];
    snprintf(path, sizeof path, "build/glsl/%llx_%s.glsl", (unsigned long long)addr, suffix);
    FILE *f = fopen(path, "w");
    if (f) { fputs(src, f); fclose(f); }
    snprintf(path, sizeof path, "build/glsl/h%016llx_%s.glsl", (unsigned long long)glsl_hash(src), suffix);
    f = fopen(path, "w");
    if (f) { fputs(src, f); fclose(f); }
}

// (debug) LARECOMP_GLSL_OVERRIDE=<dir>: <dir>/<code addr>_vs.glsl / _fs.glsl (or h<source hash>_...), replaces the
// translation (experiments on one shader without rebuilding; the directory is relative to build/)
static void override_glsl(char **src, uint64_t addr, const char *suffix) {
    const char *dir = getenv("LARECOMP_GLSL_OVERRIDE");
    if (!dir) return;
    char path[512];
    snprintf(path, sizeof path, "%s/%llx_%s.glsl", dir, (unsigned long long)addr, suffix);
    FILE *f = fopen(path, "rb");
    if (!f) {  // or by the translation's hash (h<hash>_vs.glsl, as LARECOMP_SAVE_MSL names it)
        snprintf(path, sizeof path, "%s/h%016llx_%s.glsl", dir, (unsigned long long)glsl_hash(*src), suffix);
        f = fopen(path, "rb");
        static int nlog;
        if (!f && nlog++ < 3) LOG("[shader] override: no %s (or by address)\n", path);
    }
    if (!f) return;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *s = malloc((size_t)n + 1);
    s[fread(s, 1, (size_t)n, f)] = 0;
    fclose(f);
    *src = s;  // (the translation's string is leaked: debug only)
    LOG("[shader] %s overridden from %s\n", suffix, path);
}

static void compile_program(void *arg) {
    Prog *p = arg;
    size_t nv = 0, nf = 0;
    size_t ng = 0;
    bool arrays = false;  // (bindless texture arrays need non-uniform indexing: g_vk.tex_nonuniform)
    for (int i = 0; i < p->fi->ntex; i++) arrays |= p->fi->tex[i].count > 1;
    for (int i = 0; i < p->vi->ntex; i++) arrays |= p->vi->tex[i].count > 1;
    if (arrays && !g_vk.tex_nonuniform) {
        static int nlog;
        if (nlog++ < 3) LOG("[shader] program left out: bindless texture arrays need shaderSampledImageArrayNonUniformIndexing\n");
        record_program(p, false);
        if (p->pre) preload_compiled(p, false);
        atomic_store(&p->state, 2);
        return;
    }
    uint32_t *sv = vk_glsl_to_spirv(p->vi->msl, STAGE_VERTEX, "vs", &nv);
    uint32_t *sf = sv ? vk_glsl_to_spirv(p->fi->msl, STAGE_FRAGMENT, "fs", &nf) : NULL;
    uint32_t *sg = sf && p->has_gs ? vk_glsl_to_spirv(p->gi->msl, STAGE_GEOMETRY, "gs", &ng) : NULL;
    if (!sv || !sf || (p->has_gs && !sg)) {
        free(sv); free(sf); free(sg);
        record_program(p, false);
        if (p->pre) preload_compiled(p, false);
        atomic_store(&p->state, 2);
        return;
    }
    p->nbinds = vk_reflect(sv, nv, p->binds, MAX_BIND);
    p->nbinds += vk_reflect(sf, nf, p->binds + p->nbinds, MAX_BIND - p->nbinds);
    if (sg) p->nbinds += vk_reflect(sg, ng, p->binds + p->nbinds, MAX_BIND - p->nbinds);
    p->vs = vk_module(sv, nv);
    p->fs = vk_module(sf, nf);
    if (sg) p->gs = vk_module(sg, ng);
    free(sv);
    free(sf);
    free(sg);
    p->layout = make_layout(p, p->has_gs || p->gs_emul ? 3 : 2, VK_SHADER_STAGE_VERTEX_BIT, VK_SHADER_STAGE_FRAGMENT_BIT);
    atomic_fetch_add(&stat_compiles, 1);
    bool ok = p->vs && p->fs && (!p->has_gs || p->gs);
    record_program(p, ok);  // (before it's ready: a pipeline's record comes after its program's)
    if (p->pre) preload_compiled(p, ok);  // (before too: pipelines it won't build are let go before get_program takes it)
    atomic_store(&p->state, ok ? 1 : 2);
}

// (debug) LARECOMP_DUMP_FAILED_SHADERS: the code of a stage the translator rejects -> build/shaders/<addr>_s<stage>.bin
static void dump_failed_shader(uint64_t code, uint64_t max, int stage) {
    if (!getenv("LARECOMP_DUMP_FAILED_SHADERS") || !code) return;
    mkdir("build/shaders", 0755);
    char path[128];
    snprintf(path, sizeof path, "build/shaders/%llx_s%d.bin", (unsigned long long)code, stage);
    FILE *f = fopen(path, "wb");
    if (!f) return;
    fwrite((const void *)(uintptr_t)code, 1, (size_t)(max && max < 0x10000 ? max : 0x4000), f);
    fclose(f);
}

// A geometry shader without geometry shaders (MoltenVK: Metal has none), for a triangle in and the same triangle out, as
// MPR's map draws its rooms' fill: the vertex shader gives world positions, the geometry shader projects each vertex
// (and shades the face from its normal, which the fill's fragment shader doesn't read). Translated as a library
// (ShaderKey.gs_lib), the vertex shader runs it on its own vertex alone - all three inputs that vertex - and the first
// vertex it emits is this vertex's output: exact for every value that depends on its own input vertex only, which is
// what such a shader does with positions and passed-through attributes. Only straight-line ones emitting three vertices
// are run so (translate_program); one that culls (map: none) is drawn without it as before.
static void gs_emul_sources(Prog *p) {
    const ShaderInfo *vi = p->vi, *gi = p->gi;
    size_t cap = strlen(vi->msl) + strlen(gi->msl) + 16384, n = 0;
    char *vs = malloc(cap);
#define CAT(...) (n += (size_t)snprintf(vs + n, cap - n, __VA_ARGS__))
    // (the library calls the host's functions, which use its outputs: prototypes, the library, then their bodies)
    CAT("%svec4 gs_in_pos(uint i);\nvoid gs_emit();\nvoid gs_end();\n", vi->msl);
    for (int i = 0; i < 32; i++)
        if ((gi->attr_mask >> i) & 1) CAT("vec4 gs_in_v%d(uint i);\n", i);
    CAT("%s", gi->msl);
    for (int i = 0; i < 32; i++)
        if ((gi->out_mask >> i) & 1) CAT("layout(location = %d) out vec4 gs_o%d;\n", i, i);
    CAT("vec4 gs_raw_pos;\nvec4 gs_in_pos(uint i) { return gs_raw_pos; }\n");
    for (int i = 0; i < 32; i++)
        if ((gi->attr_mask >> i) & 1) CAT("vec4 gs_in_v%d(uint i) { return v%d; }\n", i, i);
    CAT("bool gs_any = false;\nvoid gs_emit() {\n  if (gs_any) return;\n  gs_any = true;\n  gl_Position = gs_pos;\n");
    for (int i = 0; i < 32; i++)
        if ((gi->out_mask >> i) & 1) CAT("  gs_o%d = gs_v%d;\n", i, i);
    CAT("}\nvoid gs_end() {}\n"
        "void main() {\n  vs_main();\n  gs_raw_pos = gl_Position;\n  gl_Position = vec4(0.0f);\n  gs_main();\n");
    if (p->gkey.flip_y) CAT("  gl_Position.y = -gl_Position.y;\n");
    if (p->gkey.x_mode & 1) CAT("  gl_Position.x = -gl_Position.x;\n");
    if (p->gkey.depth_minus_one) CAT("  gl_Position.z = (gl_Position.z + gl_Position.w) * 0.5f;\n");
    CAT("}\n");
#undef CAT
    free(p->vi->msl);
    p->vi->msl = vs;
}

static void translate_program(void *arg) {
    Prog *p = arg;
    maxwell_gmem_base = HEAP_BASE;
    maxwell_gmem_size = HEAP_MAX;
    maxwell_gmem_window = gmem_windowed();
    maxwell_gmem_windows = gmem_nwin();
    maxwell_gmem_address = gmem_nshared > 0, maxwell_no_int64 = g_vk.no_int64, maxwell_flat_stacks = g_vk.flat_stacks;
    maxwell_clip_distances = g_vk.clip_distance && !getenv("LARECOMP_NO_CLIP_DISTANCE");  // ((test) off: as before)
    pthread_mutex_lock(&translate_lock);
    p->vi = maxwell_translate((const uint8_t *)(uintptr_t)p->code[0], p->cmax[0], STAGE_VERTEX, &p->vkey);
    if (p->vi->msl && (p->has_gs || p->gs_emul)) {  // the geometry shader reads the vertex shader's outputs, the fragment
        p->gkey.vs_out_mask = p->vi->out_mask;      // shader its
        p->gi = maxwell_translate((const uint8_t *)(uintptr_t)p->code[2], p->cmax[2], STAGE_GEOMETRY, &p->gkey);
        if (p->gi->msl && p->gs_emul && p->gi->gs_emits != 3)
            snprintf(p->gi->error, sizeof p->gi->error, "for the vertex shader to run it, one triangle in straight-line code "
                     "(here %d vertices)", p->gi->gs_emits), free(p->gi->msl), p->gi->msl = NULL;
        if (!p->gi->msl) {  // drawn without it, as before: the vertex shader does its own clip space epilogue again
            LOG("[shader] GS translate failed: %s (code %llx): drawn without it\n", p->gi->error, (unsigned long long)p->code[2]);
            dump_failed_shader(p->code[2], p->cmax[2], 2);
            p->has_gs = p->gs_emul = false;
            p->vkey.gs_follows = p->vkey.gs_lib = 0;
            maxwell_free(p->vi);
            p->vi = maxwell_translate((const uint8_t *)(uintptr_t)p->code[0], p->cmax[0], STAGE_VERTEX, &p->vkey);
        }
    }
    if (p->vi->msl) {
        p->fkey.vs_out_mask = p->has_gs || p->gs_emul ? p->gi->out_mask : p->vi->out_mask;
        p->fi = maxwell_translate((const uint8_t *)(uintptr_t)p->code[1], p->cmax[1], STAGE_FRAGMENT, &p->fkey);
    }
    pthread_mutex_unlock(&translate_lock);
    if (p->gs_emul && p->vi->msl) gs_emul_sources(p);
    if (!p->vi->msl) {
        LOG("[shader] VS translate failed: %s (code %llx)\n", p->vi->error, (unsigned long long)p->code[0]);
        dump_failed_shader(p->code[0], p->cmax[0], 0);
        record_program(p, false);
        atomic_store(&p->state, 2);
        return;
    }
    if (!p->fi->msl) {
        LOG("[shader] FS translate failed: %s (code %llx)\n", p->fi->error, (unsigned long long)p->code[1]);
        dump_failed_shader(p->code[1], p->cmax[1], 1);
        record_program(p, false);
        atomic_store(&p->state, 2);
        return;
    }
    if (hdr_patch_tonemap(&p->fi->msl))  // (hdr.c: highlights past paper white when frames go out as HDR)
        LOG("[hdr] the tonemapper (code %llx) patched for HDR\n", (unsigned long long)p->code[1]);
    override_glsl(&p->vi->msl, p->code[0], "vs");
    override_glsl(&p->fi->msl, p->code[1], "fs");
    if (p->has_gs) override_glsl(&p->gi->msl, p->code[2], "gs");  // (emulated: inside the vs source)
    p->vs_uses_vid = strstr(p->vi->msl, "gl_VertexIndex") != NULL;
    save_glsl(p->vi->msl, p->code[0], "vs");
    save_glsl(p->fi->msl, p->code[1], "fs");
    if (p->has_gs) save_glsl(p->gi->msl, p->code[2], "gs");
    run_job(compile_program, p);
}

// ================================================================== shader record (cache/shaders.bin)
// What every graphics program translated here was made from - each stage's code as far as the translator reads it
// (maxwell_code_size), the shader keys - and every pipeline built for one (its PipeKey), appended the first time
// each is built, whatever the setting. Video > Pre-load shaders replays it on the start screen (vk_preload_start):
// all of it translated, compiled and built before PLAY, and get_program takes the pre-loaded program whenever the
// game's has the same code and keys - the same inputs give the same translation - with its pipelines. So nothing
// seen in an earlier session is skipped while it builds (pop-in) the first time it's drawn in this one. The record
// keeps the inputs, not the results: an update that translates differently builds the new translations then.
// LARECOMP_NO_SHADER_RECORD=1: no record, no pre-load.
#define REC_PATH "cache/shaders.bin"
#define REC_BAD_PATH "cache/shaders.bad.bin"
#define REC_MARKER "cache/preload.running"  // (there at start: the last pre-load never finished)
#define REC_MAGIC 0x31435250u               // "PRC1"
#define REC_VERSION 1                       // (+1 when a record's meaning changes; its layout is checked by size)
enum { REC_PROG = 'P', REC_PIPE = 'L' };
typedef struct { uint32_t magic, version, key_size, pipe_size; } RecFileHdr;
typedef struct { uint32_t type, size; uint64_t sum; } RecHdr;  // then `size` bytes; sum: their hash
typedef struct {  // a program's record, then its stages' code (len[i] bytes each)
    uint64_t ckey;
    ShaderKey vkey, fkey;  // as get_program made them (before translation changes any)
    uint8_t gs, emul, gs_in, nstages;  // a translated / vertex-run geometry shader (stage 2), its input class
    uint32_t len[3];
} RecProg;

typedef struct ProgIn {  // a program's translation inputs
    RecProg r;
    const uint8_t *code[3];  // [0, r.len[i]): the game's code (get_program), or copies
    bool owned;              // code[] are copies (free them)
} ProgIn;

static uint64_t hash_words(uint64_t h, const void *p, size_t n);

// a program's inputs' hash (its ckey): the keys, then each stage's code from its SPH (the 0x30-byte NVN header before
// it isn't read). The shipped shader list checks the code it finds in the game's files with it (shader_list_seed).
static uint64_t prog_ckey(const RecProg *r, const uint8_t *const code[3]) {
    uint64_t h = hash_words(0x243F6A8885A308D3ull, &r->vkey, sizeof r->vkey);
    h = hash_words(h, &r->fkey, sizeof r->fkey);
    h = hash_words(h, &r->gs, 4);
    for (int i = 0; i < r->nstages; i++) h = hash_words(h ^ (uint64_t)r->len[i], code[i] + 0x30, r->len[i] - 0x30);
    return h ? h : 1;
}

// inputs (and their hash) of the program get_program is making; ckey 0: a stage too short to translate (not kept)
static void prog_inputs(ProgIn *in, const uint64_t code[3], const uint64_t cmax[3], const ShaderKey *vkey,
                        const ShaderKey *fkey, bool gs, bool emul, int gs_in) {
    memset(in, 0, sizeof *in);
    in->r.vkey = *vkey;
    in->r.fkey = *fkey;
    in->r.gs = gs, in->r.emul = emul, in->r.gs_in = gs || emul ? (uint8_t)gs_in : 0;
    in->r.nstages = gs || emul ? 3 : 2;
    static const int stage[3] = {STAGE_VERTEX, STAGE_FRAGMENT, STAGE_GEOMETRY};
    for (int i = 0; i < in->r.nstages; i++) {
        in->code[i] = (const uint8_t *)(uintptr_t)code[i];
        size_t n = in->code[i] ? maxwell_code_size(in->code[i], cmax[i], stage[i], i == 0 ? vkey : i == 1 ? fkey : NULL) : 0;
        if (n <= 0x80) return;
        in->r.len[i] = (uint32_t)n;
    }
    in->r.ckey = prog_ckey(&in->r, in->code);
}

static bool prog_inputs_equal(const ProgIn *a, const ProgIn *b) {
    if (a->r.ckey != b->r.ckey || memcmp(&a->r.vkey, &b->r.vkey, sizeof a->r.vkey) ||
        memcmp(&a->r.fkey, &b->r.fkey, sizeof a->r.fkey) || memcmp(&a->r.gs, &b->r.gs, 4) ||
        memcmp(a->r.len, b->r.len, sizeof a->r.len))
        return false;
    for (int i = 0; i < a->r.nstages; i++)
        if (memcmp(a->code[i] + 0x30, b->code[i] + 0x30, a->r.len[i] - 0x30)) return false;
    return true;
}

static ProgIn *prog_inputs_copy(const ProgIn *in) {
    ProgIn *c = malloc(sizeof *c);
    *c = *in;
    c->owned = true;
    for (int i = 0; i < in->r.nstages; i++) {
        uint8_t *b = malloc(in->r.len[i]);  // (malloc'd: aligned for the translator's 64-bit reads)
        memcpy(b, in->code[i], in->r.len[i]);
        c->code[i] = b;
    }
    return c;
}

static void prog_inputs_free(ProgIn *in) {
    if (!in) return;
    if (in->owned) for (int i = 0; i < 3; i++) free((void *)in->code[i]);
    free(in);
}

typedef struct { uint64_t *v; size_t n, cap; } U64Set;  // (0 stands for nothing: keys are never 0)
static bool set_has(const U64Set *s, uint64_t k) {
    if (!s->cap) return false;
    for (size_t i = (k ^ (k >> 29)) & (s->cap - 1);; i = (i + 1) & (s->cap - 1)) {
        if (s->v[i] == k) return true;
        if (!s->v[i]) return false;
    }
}
static void set_add(U64Set *s, uint64_t k) {
    if (set_has(s, k)) return;
    if ((s->n + 1) * 2 > s->cap) {
        U64Set g = {calloc(s->cap ? s->cap * 2 : 1024, 8), 0, s->cap ? s->cap * 2 : 1024};
        for (size_t i = 0; i < s->cap; i++) if (s->v[i]) set_add(&g, s->v[i]);
        free(s->v);
        *s = g;
    }
    size_t i = (k ^ (k >> 29)) & (s->cap - 1);
    while (s->v[i]) i = (i + 1) & (s->cap - 1);
    s->v[i] = k;
    s->n++;
}

static pthread_mutex_t rec_lock = PTHREAD_MUTEX_INITIALIZER;
static FILE *rec_file;              // the record, appended to (NULL: none - not writable, or switched off)
static U64Set rec_progs, rec_pipes;  // what it has: program ckeys, pipeline record hashes

static void rec_write(uint32_t type, const void *a, size_t na, const ProgIn *in) {  // (rec_lock held)
    RecHdr h = {type, (uint32_t)na, hash_words(0, a, na)};
    for (int i = 0; in && i < in->r.nstages; i++) h.size += in->r.len[i], h.sum = hash_words(h.sum, in->code[i], in->r.len[i]);
    bool ok = fwrite(&h, sizeof h, 1, rec_file) == 1 && fwrite(a, na, 1, rec_file) == 1;
    for (int i = 0; ok && in && i < in->r.nstages; i++) ok = fwrite(in->code[i], in->r.len[i], 1, rec_file) == 1;
    if (!ok || fflush(rec_file)) {  // (a disk full: a cut-off record at the end, dropped at the next start)
        LOG("[shader] can't write %s: the shader record stops here\n", REC_PATH);
        fclose(rec_file);
        rec_file = NULL;
    }
}

// a program that translated and compiled: into the record (once); its copied inputs go either way
static void record_program(Prog *p, bool ok) {
    ProgIn *in = p->in;
    if (!in) return;
    p->in = NULL;
    pthread_mutex_lock(&rec_lock);
    if (ok && rec_file && !set_has(&rec_progs, in->r.ckey)) {
        rec_write(REC_PROG, &in->r, sizeof in->r, in);
        set_add(&rec_progs, in->r.ckey);
    }
    pthread_mutex_unlock(&rec_lock);
    prog_inputs_free(in);
}

// not recorded yet: get_program copies the inputs. (The render thread doesn't wait for a write or the pre-load's read
// of the record: busy, it copies them anyway - record_program skips what the record has.)
static bool record_wants(uint64_t ckey) {
    if (!ckey) return false;
    if (pthread_mutex_trylock(&rec_lock)) return true;
    bool w = rec_file && !set_has(&rec_progs, ckey);
    pthread_mutex_unlock(&rec_lock);
    return w;
}

// ---- pre-loaded programs (filled by preload_thread, then published: fixed from then on but for their states)
typedef struct PreProg {
    ProgIn in;               // its record's inputs (code: copies)
    Prog *prog;              // translated from them, as get_program would make it
    struct Pipe **pipes;     // its recorded pipelines, built once it compiles (preload_compiled)
    int npipes, cap;
    bool adopted;            // its pipelines are in pipe_tab (render thread; vk_exec_reset starts over)
} PreProg;
static PreProg **pre_all;  // all of them, in record order
static int pre_n;
static PreProg **pre_tab;  // by ckey (open addressing, pre_cap slots)
static size_t pre_cap;
static atomic_bool pre_published;  // pre_all / pre_tab are complete: get_program may look

static PreProg *pre_lookup(uint64_t ckey) {
    if (!pre_cap) return NULL;
    for (size_t i = (ckey ^ (ckey >> 31)) & (pre_cap - 1); pre_tab[i]; i = (i + 1) & (pre_cap - 1))
        if (pre_tab[i]->in.r.ckey == ckey) return pre_tab[i];
    return NULL;
}

// The pre-loaded program with these inputs, if it's built (one still building: the game's own way - that's faster
// than waiting for the pre-load to get to it)
static Prog *preload_find(const ProgIn *in) {
    if (!atomic_load(&pre_published) || !in->r.ckey) return NULL;
    PreProg *pp = pre_lookup(in->r.ckey);
    if (!pp || atomic_load(&pp->prog->state) != 1 || !prog_inputs_equal(&pp->in, in)) return NULL;
    return pp->prog;
}
static void preload_adopt(Prog *p);

// A new program's translation inputs (code: the game's addresses, or a pre-load's copies)
static void prog_init(Prog *p, const uint64_t code[3], const uint64_t cmax[3], const ShaderKey *vkey,
                      const ShaderKey *fkey, bool gs, bool emul, int gs_in) {
    for (int i = 0; i < 2; i++) p->code[i] = code[i], p->cmax[i] = cmax[i];
    p->vkey = *vkey;
    p->fkey = *fkey;
    if (gs || emul) {
        p->has_gs = gs;
        p->gs_emul = emul;
        p->code[2] = code[2];
        p->cmax[2] = cmax[2];
        p->gkey.glsl = 1;
        p->gkey.flip_y = vkey->flip_y;
        p->gkey.x_mode = vkey->x_mode & 1;  // (no edge stretch with a geometry shader: draw_ doesn't ask for it)
        p->gkey.depth_minus_one = vkey->depth_minus_one;
        p->gkey.gs_in = (uint8_t)gs_in;
        p->gkey.gs_lib = emul;
        p->gkey.xfb = vkey->xfb;  // (transform feedback: the geometry shader captures)
    }
}

// Translated programs by their stages' code (addresses and contents: get_program) and keys. Never more than 3/4 full:
// past that it starts over (the programs stay alive - draws and pipelines hold them - and are found again by their
// code: the pre-loaded ones at once, the others translated again).
#define PROG_TAB 16384
static struct { uint64_t key; Prog *prog; } prog_tab[PROG_TAB];
static int prog_n;
// The code hash last translated for each program's addresses and keys (its key without the contents): a program
// whose code differs is logged - a translation that was drawn for it before the fix (issue #26). Starts over with
// prog_tab.
static struct { uint64_t akey, code; } prog_code[PROG_TAB];

// Geometry shaders aren't translated. MPR's cube map passes (one draw renders all six faces) use a passthrough
// geometry shader that only sets the layer from a vertex output:
//   ALD R1, a[0x88] (of the primitive's vertex); F2I R1, R1; AST a[0x64] (layer), R1; EXIT
// The vertex shader writes gl_Layer from that output instead (ShaderKey.layer_attr). Returns the output's byte
// offset, 0 for any other geometry shader (the program is then drawn without it).
static uint32_t gs_layer_attr(uint64_t code) {
    const uint64_t *w = (const uint64_t *)(uintptr_t)(code + 0x80);  // after the NVN header and the SPH
    int store_reg = -1, conv_src = -1;
    uint32_t attr = 0;
    for (int i = 1; i < 64; i++) {
        if (i % 4 == 0) continue;  // scheduling words
        uint64_t x = w[i];
        uint64_t op12 = x >> 52;
        if (op12 == 0xe30) break;                                // EXIT
        if (op12 == 0xfbe || op12 == 0xf6e) return 0;            // OUT: emits vertices itself
        if ((x >> 51) == (0xeff0000000000000ull >> 51)) {        // AST
            if (store_reg >= 0 || ((x >> 20) & 0x3FF) != 0x64 || ((x >> 47) & 3)) return 0;
            store_reg = (int)(x & 0xFF);
        }
    }
    if (store_reg < 0) return 0;
    for (int pass = 0; pass < 2; pass++)  // the value: F2I of an attribute load (or the load itself)
        for (int i = 1; i < 64; i++) {
            if (i % 4 == 0) continue;
            uint64_t x = w[i];
            if ((x >> 52) == 0xe30) break;
            int d = (int)(x & 0xFF);
            if (pass == 0 && (x >> 51) == (0x5cb0000000000000ull >> 51) && d == store_reg)  // F2I R
                conv_src = (int)((x >> 20) & 0xFF);
            if (pass == 1 && (x >> 51) == (0xefd8000000000000ull >> 51) && d == (conv_src >= 0 ? conv_src : store_reg) &&
                !((x >> 47) & 3))  // ALD, one component
                attr = (uint32_t)((x >> 20) & 0x3FF);
        }
    return attr >= 0x80 ? attr : 0;
}

// gs_in: the draw's primitive class (0 points, 1 lines, 2 triangles) - a geometry shader's input
// A stage whose BRX are jump tables in its constants (c1, in the code blob at const_offset): its key with cb1_at, so the
// translation labels just their cases (translate.c brx_label; issue #61: the gallery's pipelines took 15-35 s to build
// with every instruction a case). The tables are in the shader record too (maxwell_code_size takes them in).
// (test) LARECOMP_NO_JUMP_TABLES=1: not read - every instruction a case, as before.
static ShaderKey *with_jump_tables(ShaderKey *copy, ShaderKey *key, const NvnProgram *np, int i, int stage) {
    static int off_ = -1;
    if (off_ < 0) off_ = getenv("LARECOMP_NO_JUMP_TABLES") != NULL;
    if (off_) return key;
    uint32_t off = np->stages[i].const_offset;
    uint32_t ext = off ? maxwell_jump_tables((const uint8_t *)(uintptr_t)np->stages[i].code_addr, off, stage) : 0;
    if (!ext) return key;
    if (off % 256 || off / 256 > 0xFFFF || ext > np->stages[i].const_size) {  // (cb1_at can't say where, or past them)
        static int nlog;
        if (nlog++ < 3)
            LOG("[shader] code %llx: jump tables not read (constants at +0x%x, %u bytes; the tables need %u): every "
                "instruction a case\n", (unsigned long long)np->stages[i].code_addr, off, np->stages[i].const_size, ext);
        return key;
    }
    *copy = *key;
    copy->cb1_at = (uint16_t)(off / 256);
    return copy;
}

static Prog *get_program(NvnProgram *np, ShaderKey *vkey, ShaderKey *fkey, int gs_in) {
    if (!(np->stage_mask & 1) || !(np->stage_mask & 2)) return NULL;
    ShaderKey vk_layer;
    bool gs = false;  // a full geometry shader, translated (not the passthrough layer kind, no tessellation)
    if ((np->stage_mask & 4) && g_vk.output_layer) {
        vk_layer = *vkey;
        vk_layer.layer_attr = (uint16_t)gs_layer_attr(np->stages[2].code_addr);
        vkey = &vk_layer;
    }
    bool emul = false;  // or one the vertex shader runs (no geometry shaders: gs_emul_sources)
    if ((np->stage_mask & 4) && !(np->stage_mask & 0x18) && !vkey->layer_attr && !getenv("LARECOMP_NO_GS")) {
        if (vkey != &vk_layer) { vk_layer = *vkey; vkey = &vk_layer; }
        if (g_vk.geometry) vk_layer.gs_follows = 1, gs = true;
        else if (gs_in == 2) vk_layer.gs_follows = vk_layer.gs_lib = 1, emul = true;
    }
    uint64_t h = 0xcbf29ce484222325ull;
    for (int i = 0; i < (gs || emul ? 3 : 2); i++) { uint64_t a = np->stages[i].code_addr; for (int k = 0; k < 8; k++) { h ^= (a >> (k * 8)) & 0xFF; h *= 0x100000001B3ull; } }
    if (gs || emul) { h ^= (uint64_t)gs_in + 1; h *= 0x100000001B3ull; }
    const uint8_t *vb = (const uint8_t *)vkey;
    for (size_t i = 0; i < sizeof *vkey; i++) { h ^= vb[i]; h *= 0x100000001B3ull; }
    for (int i = 0; i < 8; i++) { h ^= fkey->rt_kind[i]; h *= 0x100000001B3ull; }
    // The code's contents too (NvnShaderStage.code_hash): the game loads other shaders at addresses earlier ones had,
    // and by address alone this found the earlier shader's translation (likely issue #26: the visor's frame and parts
    // of the world in wrong, flickering colors after an elevator ride or a death, until a restart).
    uint64_t ah = h ? h : 1, contents = 0;
    for (int i = 0; i < (gs || emul ? 3 : 2); i++) {
        h ^= np->stages[i].code_hash, h *= 0x100000001B3ull, h ^= h >> 29;
        contents = (contents ^ np->stages[i].code_hash) * 0x100000001B3ull;
    }
    if (!h) h = 1;
    if (prog_n >= PROG_TAB * 3 / 4) {
        LOG("[shader] %d programs: the program table starts over\n", prog_n);
        memset(prog_tab, 0, sizeof prog_tab);
        memset(prog_code, 0, sizeof prog_code);
        prog_n = 0;
    }
    uint32_t slot = (uint32_t)(h ^ (h >> 31)) & (PROG_TAB - 1);
    while (prog_tab[slot].key && prog_tab[slot].key != h) slot = (slot + 1) & (PROG_TAB - 1);
    if (prog_tab[slot].key) return prog_tab[slot].prog;
    {   // (a new one: other code at addresses translated before?)
        uint32_t s = (uint32_t)(ah ^ (ah >> 31)) & (PROG_TAB - 1);
        while (prog_code[s].akey && prog_code[s].akey != ah) s = (s + 1) & (PROG_TAB - 1);
        static int nlog, nchanged;
        if (prog_code[s].akey && prog_code[s].code != contents && (++nchanged <= 10 || (nchanged & (nchanged - 1)) == 0) && nlog++ < 30)
            LOG("[shader] frame %llu: program vs %llx fs %llx is other code than these addresses held before (%d so "
                "far): translated anew\n", (unsigned long long)renderer_present_count(),
                (unsigned long long)np->stages[0].code_addr, (unsigned long long)np->stages[1].code_addr, nchanged);
        prog_code[s].akey = ah, prog_code[s].code = contents;
    }
    uint64_t code[3], cmax[3];
    for (int i = 0; i < 3; i++) {
        code[i] = i < 2 || gs || emul ? np->stages[i].code_addr : 0;
        cmax[i] = np->stages[i].const_offset ? np->stages[i].const_offset : 0x10000;
    }
    ShaderKey vk_tab, fk_tab;  // (the vertex / fragment stage's BRX jump tables, from their constants)
    vkey = with_jump_tables(&vk_tab, vkey, np, 0, STAGE_VERTEX);
    fkey = with_jump_tables(&fk_tab, fkey, np, 1, STAGE_FRAGMENT);
    ProgIn in;
    prog_inputs(&in, code, cmax, vkey, fkey, gs, emul, gs_in);
    Prog *pre = preload_find(&in);
    if (pre) {  // (the same code and keys as a pre-loaded one: that one, built, with its pipelines)
        prog_tab[slot].key = h;
        prog_tab[slot].prog = pre;
        prog_n++;
        preload_adopt(pre);
        return pre;
    }
    Prog *p = calloc(1, sizeof *p);
    prog_tab[slot].key = h;
    prog_tab[slot].prog = p;
    prog_n++;
    prog_init(p, code, cmax, vkey, fkey, gs, emul, gs_in);
    p->ckey = in.r.ckey;
    if (record_wants(in.r.ckey)) p->in = prog_inputs_copy(&in);
    if (gs || emul) {
        LOG("[vk] program vs %llx fs %llx: geometry shader %llx (input class %d) %s\n", (unsigned long long)p->code[0],
            (unsigned long long)p->code[1], (unsigned long long)p->code[2], gs_in,
            gs ? "translated" : "run by the vertex shader (no geometry shaders here)");
    }
    if (fkey->rt_kind[1] == RT_KIND_DUAL)
        LOG("[vk] program vs %llx fs %llx: dual-source blending (its RT1 output the second colour)\n",
            (unsigned long long)p->code[0], (unsigned long long)p->code[1]);
    if (vkey->layer_attr)
        LOG("[vk] program vs %llx fs %llx: passthrough geometry shader %llx, the layer from vertex output %#x\n",
            (unsigned long long)p->code[0], (unsigned long long)p->code[1], (unsigned long long)np->stages[2].code_addr,
            vkey->layer_attr);
    else if ((np->stage_mask & 0x1C) && !gs && !emul)
        LOG("[vk] frame %llu: program vs %llx fs %llx has a geometry / tessellation stage (gs %llx tcs %llx tes %llx): not "
            "supported, drawn without it\n", (unsigned long long)renderer_present_count(), (unsigned long long)p->code[0],
            (unsigned long long)p->code[1],
            (unsigned long long)np->stages[2].code_addr, (unsigned long long)np->stages[3].code_addr,
            (unsigned long long)np->stages[4].code_addr);
    for (int s = 2; s < 5 && getenv("LARECOMP_SAVE_MSL"); s++) {  // (debug) their code: NVN header + SPH + instructions
        uint64_t a = np->stages[s].code_addr;
        if (!a) continue;
        char path[96];
        snprintf(path, sizeof path, "build/glsl/%llx_stage%d.bin", (unsigned long long)a, s);
        FILE *f = fopen(path, "wb");
        if (f) { fwrite((const void *)(uintptr_t)a, 1, 0x800, f); fclose(f); }
    }
    run_translate(translate_program, p);
    return p;
}

// ================================================================== vertex formats / fixed function tables
static int attr_kind(uint32_t fmt) {
    switch (fmt) {
    case 0x03: case 0x08: case 0x0B: case 0x0F: case 0x14: case 0x17: case 0x1B: case 0x20: case 0x23:
    case 0x27: case 0x2C: case 0x2F: case 0x3E:
        return 2;
    case 0x04: case 0x09: case 0x0C: case 0x10: case 0x15: case 0x18: case 0x1C: case 0x21: case 0x24:
    case 0x28: case 0x2D: case 0x30:
        return 1;
    default: return 0;
    }
}

static VkFormat vertex_format(uint32_t f) {
    switch (f) {
    case 0x01: return VK_FORMAT_R8_UNORM;
    case 0x02: return VK_FORMAT_R8_SNORM;
    case 0x03: return VK_FORMAT_R8_UINT;
    case 0x04: return VK_FORMAT_R8_SINT;
    case 0x05: return VK_FORMAT_R16_SFLOAT;
    case 0x06: return VK_FORMAT_R16_UNORM;
    case 0x07: return VK_FORMAT_R16_SNORM;
    case 0x08: return VK_FORMAT_R16_UINT;
    case 0x09: return VK_FORMAT_R16_SINT;
    case 0x0A: return VK_FORMAT_R32_SFLOAT;
    case 0x0B: return VK_FORMAT_R32_UINT;
    case 0x0C: return VK_FORMAT_R32_SINT;
    case 0x0D: return VK_FORMAT_R8G8_UNORM;
    case 0x0E: return VK_FORMAT_R8G8_SNORM;
    case 0x0F: return VK_FORMAT_R8G8_UINT;
    case 0x10: return VK_FORMAT_R8G8_SINT;
    case 0x11: return VK_FORMAT_R16G16_SFLOAT;
    case 0x12: return VK_FORMAT_R16G16_UNORM;
    case 0x13: return VK_FORMAT_R16G16_SNORM;
    case 0x14: return VK_FORMAT_R16G16_UINT;
    case 0x15: return VK_FORMAT_R16G16_SINT;
    case 0x16: return VK_FORMAT_R32G32_SFLOAT;
    case 0x17: return VK_FORMAT_R32G32_UINT;
    case 0x18: return VK_FORMAT_R32G32_SINT;
    case 0x19: return VK_FORMAT_R8G8B8_UNORM;
    case 0x1A: return VK_FORMAT_R8G8B8_SNORM;
    case 0x1B: return VK_FORMAT_R8G8B8_UINT;
    case 0x1C: return VK_FORMAT_R8G8B8_SINT;
    case 0x1D: return VK_FORMAT_R16G16B16_SFLOAT;
    case 0x1E: return VK_FORMAT_R16G16B16_UNORM;
    case 0x1F: return VK_FORMAT_R16G16B16_SNORM;
    case 0x20: return VK_FORMAT_R16G16B16_UINT;
    case 0x21: return VK_FORMAT_R16G16B16_SINT;
    case 0x22: return VK_FORMAT_R32G32B32_SFLOAT;
    case 0x23: return VK_FORMAT_R32G32B32_UINT;
    case 0x24: return VK_FORMAT_R32G32B32_SINT;
    case 0x25: return VK_FORMAT_R8G8B8A8_UNORM;
    case 0x26: return VK_FORMAT_R8G8B8A8_SNORM;
    case 0x27: return VK_FORMAT_R8G8B8A8_UINT;
    case 0x28: return VK_FORMAT_R8G8B8A8_SINT;
    case 0x29: return VK_FORMAT_R16G16B16A16_SFLOAT;
    case 0x2A: return VK_FORMAT_R16G16B16A16_UNORM;
    case 0x2B: return VK_FORMAT_R16G16B16A16_SNORM;
    case 0x2C: return VK_FORMAT_R16G16B16A16_UINT;
    case 0x2D: return VK_FORMAT_R16G16B16A16_SINT;
    case 0x2E: return VK_FORMAT_R32G32B32A32_SFLOAT;
    case 0x2F: return VK_FORMAT_R32G32B32A32_UINT;
    case 0x30: return VK_FORMAT_R32G32B32A32_SINT;
    case 0x3D: return VK_FORMAT_A2B10G10R10_UNORM_PACK32;
    case 0x69: return VK_FORMAT_A2B10G10R10_SNORM_PACK32;
    case 0x3F: return VK_FORMAT_B10G11R11_UFLOAT_PACK32;
    case 0x40: return VK_FORMAT_E5B9G9R9_UFLOAT_PACK32;
    case 0x51: return VK_FORMAT_R8_UINT;
    default: return VK_FORMAT_R32G32B32A32_SFLOAT;
    }
}

// 3-component 8/16-bit vertex formats aren't universally supported: read 4 components instead.
static VkFormat vertex_format_supported(VkFormat f) {
    static uint8_t known[256];  // 1 ok, 2 not
    uint32_t i = f < 256 ? f : 0;
    if (!known[i]) {
        VkFormatProperties p;
        vkGetPhysicalDeviceFormatProperties(g_vk.phys, f, &p);
        known[i] = (p.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT) ? 1 : 2;
    }
    if (known[i] == 1) return f;
    { static uint8_t told[256]; if (!told[i]++) LOG("[vk] vertex format %d unsupported: read as 4 components\n", f); }
    switch (f) {
    case VK_FORMAT_R8G8B8_UNORM: return VK_FORMAT_R8G8B8A8_UNORM;
    case VK_FORMAT_R8G8B8_SNORM: return VK_FORMAT_R8G8B8A8_SNORM;
    case VK_FORMAT_R8G8B8_UINT: return VK_FORMAT_R8G8B8A8_UINT;
    case VK_FORMAT_R8G8B8_SINT: return VK_FORMAT_R8G8B8A8_SINT;
    case VK_FORMAT_R16G16B16_SFLOAT: return VK_FORMAT_R16G16B16A16_SFLOAT;
    case VK_FORMAT_R16G16B16_UNORM: return VK_FORMAT_R16G16B16A16_UNORM;
    case VK_FORMAT_R16G16B16_SNORM: return VK_FORMAT_R16G16B16A16_SNORM;
    case VK_FORMAT_R16G16B16_UINT: return VK_FORMAT_R16G16B16A16_UINT;
    case VK_FORMAT_R16G16B16_SINT: return VK_FORMAT_R16G16B16A16_SINT;
    default: return VK_FORMAT_R32G32B32A32_SFLOAT;
    }
}

static VkBlendFactor blend_factor(uint8_t f) {
    switch (f) {
    case 1: return VK_BLEND_FACTOR_ZERO;
    case 2: return VK_BLEND_FACTOR_ONE;
    case 3: return VK_BLEND_FACTOR_SRC_COLOR;
    case 4: return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
    case 5: return VK_BLEND_FACTOR_SRC_ALPHA;
    case 6: return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    case 7: return VK_BLEND_FACTOR_DST_ALPHA;
    case 8: return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
    case 9: return VK_BLEND_FACTOR_DST_COLOR;
    case 10: return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
    case 11: return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
    case 0x10: return VK_BLEND_FACTOR_SRC1_COLOR;
    case 0x11: return VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR;
    case 0x12: return VK_BLEND_FACTOR_SRC1_ALPHA;
    case 0x13: return VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA;
    case 0x61: return VK_BLEND_FACTOR_CONSTANT_COLOR;
    case 0x62: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
    case 0x63: return VK_BLEND_FACTOR_CONSTANT_ALPHA;
    case 0x64: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA;
    default: {
        static uint8_t warned[256];
        if (!warned[f]++) LOG("[vk] unknown blend factor %#x\n", f);
        return VK_BLEND_FACTOR_ONE;
    }
    }
}

static bool blend_dual(const uint8_t *b) {  // (a target's blend state, as blend_factor reads it: SRC1 factors)
    for (int i = 1; i <= 4; i++) if (b[i] >= 0x10 && b[i] <= 0x13) return true;
    return false;
}

static VkBlendOp blend_op(uint8_t e) {
    switch (e) {
    case 2: return VK_BLEND_OP_SUBTRACT;
    case 3: return VK_BLEND_OP_REVERSE_SUBTRACT;
    case 4: return VK_BLEND_OP_MIN;
    case 5: return VK_BLEND_OP_MAX;
    default: return VK_BLEND_OP_ADD;
    }
}

static VkCompareOp compare_fn(uint8_t f) {
    switch (f) {
    case 1: return VK_COMPARE_OP_NEVER;
    case 2: return VK_COMPARE_OP_LESS;
    case 3: return VK_COMPARE_OP_EQUAL;
    case 4: return VK_COMPARE_OP_LESS_OR_EQUAL;
    case 5: return VK_COMPARE_OP_GREATER;
    case 6: return VK_COMPARE_OP_NOT_EQUAL;
    case 7: return VK_COMPARE_OP_GREATER_OR_EQUAL;
    default: return VK_COMPARE_OP_ALWAYS;
    }
}

static VkStencilOp stencil_op(uint8_t o) {
    switch (o) {
    case 2: return VK_STENCIL_OP_ZERO;
    case 3: return VK_STENCIL_OP_REPLACE;
    case 4: return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
    case 5: return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
    case 6: return VK_STENCIL_OP_INVERT;
    case 7: return VK_STENCIL_OP_INCREMENT_AND_WRAP;
    case 8: return VK_STENCIL_OP_DECREMENT_AND_WRAP;
    default: return VK_STENCIL_OP_KEEP;
    }
}

static int rt_kind(uint32_t f) {
    switch (f) {
    case 0x03: case 0x08: case 0x0B: case 0x0F: case 0x14: case 0x17: case 0x27: case 0x2C: case 0x2F: case 0x3E: return 2;
    case 0x04: case 0x09: case 0x0C: case 0x10: case 0x15: case 0x18: case 0x28: case 0x2D: case 0x30: return 1;
    default: return 0;
    }
}

// ================================================================== graphics pipelines
// Everything a pipeline bakes in, captured by value so it can be built on a worker thread.
#define ZERO_BINDING 16
typedef struct {
    Prog *prog;
    VkFormat color[8], depth, stencil;
    uint32_t ncolor, samples;
    uint32_t attr_fmt[32], attr_off[32], attr_bind[32];
    uint32_t attr_mask;
    uint32_t stride[17], divisor[17], used_streams;
    uint8_t blend[8][8];
    uint8_t blend_on, a2c, topo_class, poly_fill;
    uint32_t write_mask[8];
} PipeKey;

// Devices without extended dynamic state (compat.c): the state draws otherwise set dynamically, made part of each
// pipeline (zero, and not hashed, where the device has it - pipelines and the shader record are as before there)
typedef struct {
    uint8_t dt, dw, dop, sten, cull, ff, topo, pre, rd, dbe, pad[2];
    uint8_t sop[2][4];  // per face: fail, pass, depth fail, compare
} DynKey;

typedef struct Pipe {
    PipeKey k;
    DynKey dk;
    uint64_t hash;
    VkPipeline pipe;
    _Atomic int state;  // 0 building, 1 ready, 2 failed, 3 freed (pipes_retire: built again when it's drawn with)
    bool pre;           // a pre-load's (from the shader record: not recorded again)
    uint64_t used;      // the last submission that draws with it
} Pipe;
// (32768: a pre-loaded program brings every pipeline recorded for it, from all sessions - 8192 could fill up)
#define PIPE_TAB 32768
static struct { uint64_t key; Pipe *pipe; } pipe_tab[PIPE_TAB];
static int pipe_n;  // pipe_tab's entries

// Adreno gives every pipeline whose shader runs out of registers 24 MB of its own to put them in: one in five here,
// 800 MB for two rooms, more with each room, until the phone ended the game. So there a pipeline out of use for some
// seconds is freed, and a pre-loaded one as soon as it's built: building it again takes it from the pipeline cache.
static void pipes_retire(void) {  // (after each submission, on the render thread)
    if (!g_vk.lean_pipes || submit_seq % 256) return;
    uint64_t done = vk_completed_seq();
    for (int i = 0; i < PIPE_TAB; i++) {
        Pipe *pp = pipe_tab[i].pipe;
        if (!pp || atomic_load(&pp->state) != 1 || pp->used > done || pp->used + 1200 > submit_seq) continue;
        atomic_store(&pp->state, 3);
        vkDestroyPipeline(g_vk.dev, pp->pipe, NULL);
        pp->pipe = VK_NULL_HANDLE, pp->pre = true;
    }
}
_Atomic uint64_t vk_last_build_ns;  // when a pipeline was last built (device.c pc_saver: saves once builds go quiet)
atomic_bool vk_save_soon;            // (device.c pc_saver: save at the next look - the pre-load is done)
static void record_pipeline(const Pipe *pp);

// 8 bytes a step (PipeKey is ~700 bytes, hashed per draw); in-memory tables and the shader record (its keys and
// checksums: a change here makes every record fail its check - the record starts over) - hmix values are compared with
// stored constants (fragment-shader hashes) and must not change.
static uint64_t hash_words(uint64_t h, const void *p, size_t n) {
    const uint8_t *b = p;
    for (; n >= 8; n -= 8, b += 8) { uint64_t w; memcpy(&w, b, 8); h = (h ^ w) * 0x9E3779B97F4A7C15ull; h ^= h >> 29; }
    for (; n; n--, b++) { h = (h ^ *b) * 0x100000001B3ull; }
    return h ^ (h >> 32);
}

static uint64_t hmix(uint64_t h, const void *p, size_t n) {
    const uint8_t *b = p;
    for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 0x100000001B3ull; }
    return h;
}

static VkPrimitiveTopology topo_class_base(uint8_t c) {
    return c == 0 ? VK_PRIMITIVE_TOPOLOGY_POINT_LIST : c == 1 ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
}

static void build_pipeline(void *arg) {
    Pipe *pp = arg;
    PipeKey *k = &pp->k;
    VkPipelineShaderStageCreateInfo stages[3] = {
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_VERTEX_BIT, .module = k->prog->vs, .pName = "main"},
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_FRAGMENT_BIT, .module = k->prog->fs, .pName = "main"},
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_GEOMETRY_BIT, .module = k->prog->gs, .pName = "main"}};
    VkVertexInputAttributeDescription va[32];
    VkVertexInputBindingDescription vb[17];
    VkVertexInputBindingDivisorDescriptionEXT vd[17];
    uint32_t na = 0, nb = 0, nd = 0;
    for (int i = 0; i < 32; i++)
        if (k->attr_mask & (1u << i)) va[na++] = (VkVertexInputAttributeDescription){(uint32_t)i, k->attr_bind[i], k->attr_fmt[i], k->attr_off[i]};
    for (uint32_t s = 0; s < 17; s++) {
        if (!(k->used_streams & (1u << s))) continue;
        bool inst = k->divisor[s] != 0;
        vb[nb++] = (VkVertexInputBindingDescription){s, k->stride[s], inst ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX};
        if (inst && k->divisor[s] > 1 && g_vk.divisor) vd[nd++] = (VkVertexInputBindingDivisorDescriptionEXT){s, k->divisor[s]};
    }
    VkPipelineVertexInputDivisorStateCreateInfoEXT dvi = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_DIVISOR_STATE_CREATE_INFO_EXT,
                                                          .vertexBindingDivisorCount = nd, .pVertexBindingDivisors = vd};
    VkPipelineVertexInputStateCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO, .pNext = nd ? &dvi : NULL,
                                               .vertexBindingDescriptionCount = nb, .pVertexBindingDescriptions = vb,
                                               .vertexAttributeDescriptionCount = na, .pVertexAttributeDescriptions = va};
    VkPipelineInputAssemblyStateCreateInfo ia = {.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                                                 .topology = topo_class_base(k->topo_class)};
    VkPipelineViewportStateCreateInfo vs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, .viewportCount = 1, .scissorCount = 1};
    VkPipelineRasterizationStateCreateInfo rs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
                                                 .polygonMode = k->poly_fill ? VK_POLYGON_MODE_FILL : VK_POLYGON_MODE_LINE, .lineWidth = 1};
    VkPipelineMultisampleStateCreateInfo ms = {.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                                               .rasterizationSamples = (VkSampleCountFlagBits)k->samples, .alphaToCoverageEnable = k->a2c};
    VkPipelineDepthStencilStateCreateInfo ds = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState cba[8] = {0};
    for (uint32_t i = 0; i < k->ncolor; i++) {
        cba[i].colorWriteMask = k->write_mask[i];
        if ((k->blend_on >> i) & 1) {
            const uint8_t *b = k->blend[i];
            cba[i].blendEnable = VK_TRUE;
            cba[i].srcColorBlendFactor = blend_factor(b[1]);
            cba[i].dstColorBlendFactor = blend_factor(b[2]);
            cba[i].srcAlphaBlendFactor = blend_factor(b[3]);
            cba[i].dstAlphaBlendFactor = blend_factor(b[4]);
            cba[i].colorBlendOp = blend_op(b[5]);
            cba[i].alphaBlendOp = blend_op(b[6]);
        }
    }
    VkPipelineColorBlendStateCreateInfo cb = {.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
                                              .attachmentCount = k->ncolor, .pAttachments = cba};
    VkPipelineDynamicStateCreateInfo dy = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
                                           .dynamicStateCount = NDYN, .pDynamicStates = DYN};
    if (!g_vk.eds) {  // (the draw's state, baked in: DynKey. compat.c leaves those states out of dy)
        const DynKey *d = &pp->dk;
        ia.topology = (VkPrimitiveTopology)d->topo;
        ia.primitiveRestartEnable = d->pre;
        rs.cullMode = d->cull, rs.frontFace = (VkFrontFace)d->ff;
        rs.rasterizerDiscardEnable = d->rd, rs.depthBiasEnable = d->dbe;
        ds.depthTestEnable = d->dt, ds.depthWriteEnable = d->dw, ds.depthCompareOp = (VkCompareOp)d->dop;
        ds.stencilTestEnable = d->sten;
        VkStencilOpState *face[2] = {&ds.front, &ds.back};
        for (int f = 0; f < 2; f++)
            *face[f] = (VkStencilOpState){(VkStencilOp)d->sop[f][0], (VkStencilOp)d->sop[f][1], (VkStencilOp)d->sop[f][2],
                                          (VkCompareOp)d->sop[f][3], 0xFF, 0xFF, 0};
    }
    VkPipelineRenderingCreateInfo ri = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO, .colorAttachmentCount = k->ncolor,
                                        .pColorAttachmentFormats = k->color, .depthAttachmentFormat = k->depth,
                                        .stencilAttachmentFormat = k->stencil};
    VkGraphicsPipelineCreateInfo pi = {.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, .pNext = &ri, .stageCount = k->prog->has_gs ? 3u : 2u,
                                       .pStages = stages, .pVertexInputState = &vi, .pInputAssemblyState = &ia, .pViewportState = &vs,
                                       .pRasterizationState = &rs, .pMultisampleState = &ms, .pDepthStencilState = &ds,
                                       .pColorBlendState = &cb, .pDynamicState = &dy, .layout = k->prog->layout};
    if (!g_vk.eds && pp->dk.rd) {  // (rasterizer discard baked in - transform feedback: no fragment stage allowed)
        stages[1] = stages[2];
        pi.stageCount--;
    }
    uint64_t t0 = plat_now_ns();
    VkResult r = vkCreateGraphicsPipelines(g_vk.dev, g_vk.pcache, 1, &pi, NULL, &pp->pipe);
    uint64_t took = plat_now_ns() - t0;
    if (r != VK_SUCCESS) {
        static int n;
        if (n++ < 10) LOG("[vk] pipeline creation failed: %d (vs %llx fs %llx)\n", r, (unsigned long long)k->prog->code[0],
                          (unsigned long long)k->prog->code[1]);
    }
    {   // the slow builds in play (a first visit's waits: issue #61's gallery models sat dark 15-35 s while theirs built)
        static _Atomic int nslow;
        if (took > 250000000ull && !pp->pre && atomic_fetch_add(&nslow, 1) < 40)
            LOG("[vk] slow pipeline build: %.2f s (vs %llx fs %llx)\n", took / 1e9, (unsigned long long)k->prog->code[0],
                (unsigned long long)k->prog->code[1]);
    }
    atomic_fetch_add(&stat_compiles, 1);
    atomic_store(&vk_last_build_ns, plat_now_ns());
    if (r == VK_SUCCESS) record_pipeline(pp);
    if (r == VK_SUCCESS && pp->pre && !pp->used && g_vk.lean_pipes) {  // (a pre-load's: in the pipeline cache now)
        vkDestroyPipeline(g_vk.dev, pp->pipe, NULL);
        pp->pipe = VK_NULL_HANDLE;
        atomic_store(&pp->state, 3);
        return;
    }
    atomic_store(&pp->state, r == VK_SUCCESS ? 1 : 2);
}

// ---- shader record: pipelines, reading it back, the pre-load
typedef struct { uint64_t ckey; PipeKey k; } RecPipe;  // a pipeline's record (k.prog NULL)
#define REC_PIPE_SEED 0x13198A2E03707344ull

static void record_pipeline(const Pipe *pp) {
    if (pp->pre || !pp->k.prog->ckey) return;
    RecPipe r;
    r.ckey = pp->k.prog->ckey;
    memcpy(&r.k, &pp->k, sizeof r.k);  // (with its padding: draw_ zeroes it)
    r.k.prog = NULL;
    uint64_t h = hash_words(REC_PIPE_SEED, &r, sizeof r);
    if (!h) h = 1;
    pthread_mutex_lock(&rec_lock);
    if (rec_file && !set_has(&rec_pipes, h)) {
        rec_write(REC_PIPE, &r, sizeof r, NULL);
        set_add(&rec_pipes, h);
    }
    pthread_mutex_unlock(&rec_lock);
}

static uint8_t *read_file(const char *path, size_t *n) {
    *n = 0;
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *b = sz > 0 ? malloc((size_t)sz) : NULL;
    if (b) *n = fread(b, 1, (size_t)sz, f);
    fclose(f);
    return b;
}

// a whole, undamaged record of this build's layout
static bool rec_valid(const RecHdr *h, const uint8_t *p) {
    if (h->type == REC_PIPE) return h->size == sizeof(RecPipe) && h->sum == hash_words(0, p, h->size);
    if (h->type != REC_PROG || h->size < sizeof(RecProg)) return false;
    RecProg r;
    memcpy(&r, p, sizeof r);
    if ((r.nstages != 2 && r.nstages != 3) || (r.nstages == 3) != (r.gs || r.emul) || !r.ckey) return false;
    size_t at = sizeof r;
    uint64_t sum = hash_words(0, p, sizeof r);
    for (int i = 0; i < r.nstages; i++) {
        if (r.len[i] <= 0x80 || r.len[i] > 0x80 + 65536 * 8 || r.len[i] > h->size - at) return false;
        sum = hash_words(sum, p + at, r.len[i]);
        at += r.len[i];
    }
    return at == h->size && sum == h->sum;
}

// The records of a record file, each to fn; returns how much of it is good (0: none, or another layout's)
typedef void (*RecFn)(void *ctx, uint32_t type, const uint8_t *p, uint32_t size);
static size_t rec_parse(const uint8_t *b, size_t n, RecFn fn, void *ctx) {
    RecFileHdr fh;
    if (n < sizeof fh) return 0;
    memcpy(&fh, b, sizeof fh);
    if (fh.magic != REC_MAGIC || fh.version != REC_VERSION || fh.key_size != sizeof(ShaderKey) || fh.pipe_size != sizeof(PipeKey))
        return 0;
    size_t at = sizeof fh;
    while (n - at >= sizeof(RecHdr)) {
        RecHdr h;
        memcpy(&h, b + at, sizeof h);
        if (h.size > n - at - sizeof h || !rec_valid(&h, b + at + sizeof h)) break;
        fn(ctx, h.type, b + at + sizeof h, h.size);
        at += sizeof h + h.size;
    }
    return at;
}

static void rec_note(void *ctx, uint32_t type, const uint8_t *p, uint32_t size) {
    (void)ctx;
    uint64_t k;
    memcpy(&k, p, 8);  // (a program's ckey)
    if (type == REC_PROG) set_add(&rec_progs, k);
    else { uint64_t h = hash_words(REC_PIPE_SEED, p, size); set_add(&rec_pipes, h ? h : 1); }
}

static bool rec_ready;  // vk_shader_record_init found or made the record

// At start (ui_window_init): what the record has, its file opened to append to. A cut-off end (the process ended
// in a write) is dropped, another build's layout starts a new record.
void vk_shader_record_init(void) {
    if (getenv("LARECOMP_NO_SHADER_RECORD")) return;
    mkdir("cache", 0755);
    struct stat sb;
    if (stat(REC_MARKER, &sb) == 0) {  // (the process ended inside the last pre-load: don't do that again)
        LOG("[shader] the last shader pre-load didn't finish: its record is put aside (%s) and a new one starts\n",
            REC_BAD_PATH);
        plat_replace_file(REC_PATH, REC_BAD_PATH);
        remove(REC_MARKER);
    }
    size_t n;
    uint8_t *b = read_file(REC_PATH, &n);
    size_t good = b ? rec_parse(b, n, rec_note, NULL) : 0;
    if (!good || good < n) {  // the good part (or a new header) again
        if (n) LOG("[shader] shader record: %zu of its %zu bytes dropped (cut off, or another version's)\n", n - good, n);
        FILE *f = fopen(REC_PATH ".tmp", "wb");
        RecFileHdr fh = {REC_MAGIC, REC_VERSION, sizeof(ShaderKey), sizeof(PipeKey)};
        bool ok = f && (good ? fwrite(b, good, 1, f) : fwrite(&fh, sizeof fh, 1, f)) == 1;
        if (f) ok = fclose(f) == 0 && ok;
        if (!ok || !plat_replace_file(REC_PATH ".tmp", REC_PATH)) {
            LOG("[shader] can't write %s: no shader record\n", REC_PATH);
            free(b);
            return;
        }
    }
    free(b);
    rec_file = fopen(REC_PATH, "ab");
    rec_ready = rec_file != NULL;
    LOG("[shader] shader record: %zu programs, %zu pipelines\n", rec_progs.n, rec_pipes.n);
}

void vk_shader_record_counts(int *progs, int *pipes) {
    pthread_mutex_lock(&rec_lock);
    *progs = (int)rec_progs.n, *pipes = (int)rec_pipes.n;
    pthread_mutex_unlock(&rec_lock);
}

// a recorded pipeline whose key draw_ can still make from this build's translation of its program (the vertex
// inputs and the targets written come from the translation)
static bool pipe_fits(const PipeKey *k, const Prog *p) {
    if (k->attr_mask != p->vi->attr_mask) return false;
    for (uint32_t i = 0; i < k->ncolor && i < 8; i++)
        if (k->write_mask[i] && !((p->fi->out_mask >> (i * 4)) & 0xF)) return false;
    return true;
}

// a pre-loaded program has compiled (ok) or failed: its pipelines are built (behind the game's own) or let go
static void preload_compiled(Prog *p, bool ok) {
    PreProg *pp = p->pre;
    for (int i = 0; i < pp->npipes; i++) {
        Pipe *q = pp->pipes[i];
        // (no extended dynamic state: a recorded key lacks the state its draws' pipelines bake in - compat.c)
        if (ok && g_vk.eds && pipe_fits(&q->k, p)) run_job_low(build_pipeline, q);
        else atomic_store(&q->state, 2);
    }
}

// get_program took a pre-loaded program: its pipelines into pipe_tab (where draw_ finds them by their keys)
static void preload_adopt(Prog *p) {
    PreProg *pp = p->pre;
    if (!pp || pp->adopted) return;
    pp->adopted = true;
    for (int i = 0; i < pp->npipes && pipe_n < PIPE_TAB * 3 / 4; i++) {
        Pipe *q = pp->pipes[i];
        if (atomic_load(&q->state) == 2) continue;
        uint32_t s = (uint32_t)(q->hash ^ (q->hash >> 29)) & (PIPE_TAB - 1);
        while (pipe_tab[s].key && pipe_tab[s].key != q->hash) s = (s + 1) & (PIPE_TAB - 1);
        if (pipe_tab[s].key) continue;
        pipe_tab[s].key = q->hash;
        pipe_tab[s].pipe = q;
        pipe_n++;
    }
    static int n;
    if (n++ % 100 == 0) LOG("[shader] pre-loaded programs in use: %d\n", n);
}

// A recorded key as draw_ makes it now: an earlier build put the formats an earlier pass left in the colour slots past
// the pass's count into it (draw_), so the same pipeline was recorded under many keys and none might match draw_'s
static void pipe_key_canon(PipeKey *k) {
    for (uint32_t i = k->ncolor < 8 ? k->ncolor : 8; i < 8; i++) k->color[i] = VK_FORMAT_UNDEFINED;
}

static bool pipe_key_sane(const PipeKey *k) {  // (the record's own checks passed: this is belt and braces)
    if (k->ncolor > 8 || !k->samples || k->samples > 64 || (k->samples & (k->samples - 1)) || k->topo_class > 2 ||
        (k->used_streams >> 17))
        return false;
    for (int i = 0; i < 32; i++)
        if (((k->attr_mask >> i) & 1) && k->attr_bind[i] > ZERO_BINDING) return false;
    return true;
}

typedef struct {
    PreProg **progs;
    int np, capp;
    RecPipe *pipes;
    int nl, capl;
} PreParse;
static void pre_note(void *ctx, uint32_t type, const uint8_t *p, uint32_t size) {
    (void)size;
    PreParse *pp = ctx;
    if (type == REC_PIPE) {
        if (pp->nl == pp->capl) pp->pipes = realloc(pp->pipes, (pp->capl = pp->capl ? pp->capl * 2 : 1024) * sizeof *pp->pipes);
        memcpy(&pp->pipes[pp->nl++], p, sizeof(RecPipe));
        return;
    }
    PreProg *o = calloc(1, sizeof *o);
    memcpy(&o->in.r, p, sizeof o->in.r);
    o->in.owned = true;
    size_t at = sizeof o->in.r;
    for (int i = 0; i < o->in.r.nstages; i++) {
        uint8_t *c = malloc(o->in.r.len[i]);  // (aligned)
        memcpy(c, p + at, o->in.r.len[i]);
        o->in.code[i] = c;
        at += o->in.r.len[i];
    }
    if (pp->np == pp->capp) pp->progs = realloc(pp->progs, (pp->capp = pp->capp ? pp->capp * 2 : 256) * sizeof *pp->progs);
    pp->progs[pp->np++] = o;
}

// A program recorded before its jump tables were read (issue #61; with_jump_tables): its key has no cb1_at, so the
// program get_program makes now isn't this one - translated, it would only build the slow way (15-35 s) for nothing.
static bool pre_old_tables(const ProgIn *in) {
    static const int stage[2] = {STAGE_VERTEX, STAGE_FRAGMENT};
    const ShaderKey *k[2] = {&in->r.vkey, &in->r.fkey};
    for (int i = 0; i < 2; i++)
        if (!k[i]->cb1_at && maxwell_jump_tables(in->code[i], in->r.len[i], stage[i])) return true;
    return false;
}

// A program get_program would make on this device: the record keeps its programs when the graphics card or the Graphics
// API changes, and the shipped list has them for every device. A geometry shader runs one way or the other, and only a
// device whose vertex shaders can pick the layer takes that kind (a GTX 700 in OpenGL can't: its driver refused them at
// each pre-load, issue #139).
static bool prog_for_device(const RecProg *r) {
    if (r->vkey.layer_attr && !g_vk.output_layer) return false;
    return r->nstages == 2 || (r->gs && g_vk.geometry) || (r->emul && !g_vk.geometry);
}

static atomic_bool pre_running;
static atomic_int pre_done, pre_total;  // its steps: programs translated and compiled, pipelines built

static int preload_count(void) {
    int d = 0;
    for (int i = 0; i < pre_n; i++) {
        d += atomic_load(&pre_all[i]->prog->state) != 0;
        for (int j = 0; j < pre_all[i]->npipes; j++) d += atomic_load(&pre_all[i]->pipes[j]->state) != 0;
    }
    return d;
}

// ---- the shipped shader list (runtime/nvn/shader_list.inc, made by tools/shader_list.py)
// The programs and pipelines of shader records from earlier runs, without the game's code: for each stage, where its
// code is in the game's own files instead. Metroid Prime Remastered's shader binaries are in its materials - zlib
// streams inside the zlib-packed MTRL assets of its .pak files, and in MaterialArchive.arc. At the pre-load's start the
// ones this player's record doesn't have are added to it, their code inflated from the player's files (the romfs
// folder) and checked against the program's hash, so the pre-load builds them too: a first visit
// anywhere the list covers draws at once, with no pop-in and no build hitch. Once per list (cache/shader_list.done
// holds its hash). Pipelines are made this device's: depth / stencil and vertex formats as draw_ picks them here (an
// AMD GPU, the Steam Deck's, has no D24S8: the list's pipelines come from an NVIDIA one), and each with an 8-bit sRGB
// or 16-bit float target also gets its twin with the other one (HDR on or off: textures.c hdr_target). A program with
// a geometry shader is taken only by a device that runs it the same way (g_vk.geometry: gs or emul).
// (test) LARECOMP_NO_SHADER_LIST=1: not used; LARECOMP_SHADER_LIST_AGAIN=1: used again though done.
static const char shader_list_b64[] =
#include "../shader_list.inc"
    ;
#define LIST_MAGIC 0x4C535250u  // "PRSL"
#define LIST_VERSION 1
#define LIST_DONE "cache/shader_list.done"
typedef struct { uint32_t magic, version, key_size, prog_size, pipe_size, nfiles, nprogs, npipes; } ListHdr;
typedef struct { uint16_t file, kind; uint32_t outer_size; uint64_t outer_off; uint32_t inner_off, code_off; } ListLoc;
static atomic_int seed_done, seed_total;  // (the start screen's progress: programs looked at / to look at)

typedef struct GameFiles GameFiles;  // (services/fs.c)
GameFiles *game_files_open(void);
bool game_files_read(GameFiles *g, const char *path, uint64_t off, void *dst, uint64_t n);
int64_t game_files_size(GameFiles *g, const char *path);
void game_files_close(GameFiles *g);

static uint8_t *b64_decode(const char *s, size_t *n) {
    size_t len = strlen(s), k = 0;
    uint8_t *out = malloc(len / 4 * 3 + 3);
    uint32_t acc = 0;
    int bits = 0;
    for (size_t i = 0; i < len; i++) {
        char c = s[i];
        int v = c >= 'A' && c <= 'Z' ? c - 'A' : c >= 'a' && c <= 'z' ? c - 'a' + 26 : c >= '0' && c <= '9' ? c - '0' + 52
              : c == '+' ? 62 : c == '/' ? 63 : -1;
        if (v < 0) continue;  // ('=' padding)
        acc = acc << 6 | (uint32_t)v, bits += 6;
        if (bits >= 8) bits -= 8, out[k++] = (uint8_t)(acc >> bits);
    }
    *n = k;
    return out;
}

static bool format_has(VkFormat f, VkFormatFeatureFlags want, bool buffer) {
    VkFormatProperties p;
    vkGetPhysicalDeviceFormatProperties(g_vk.phys, f, &p);
    return ((buffer ? p.bufferFeatures : p.optimalTilingFeatures) & want) == want;
}

// a list pipeline as this device's draw_ would key it; false if this device can't build it
static bool list_pipe_here(RecPipe *r) {
    PipeKey *k = &r->k;
    pipe_key_canon(k);
    if (k->depth == VK_FORMAT_D24_UNORM_S8_UINT) k->depth = vk_depth24_stencil8();
    if (k->stencil == VK_FORMAT_D24_UNORM_S8_UINT) k->stencil = vk_depth24_stencil8();
    for (int i = 0; i < 32; i++)
        if (((k->attr_mask >> i) & 1) && k->attr_bind[i] != ZERO_BINDING) k->attr_fmt[i] = vertex_format_supported(k->attr_fmt[i]);
    for (uint32_t i = 0; i < k->ncolor && i < 8; i++)
        if (k->color[i] && !format_has(k->color[i], VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT, false)) return false;
    if (k->depth && !format_has(k->depth, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT, false)) return false;
    for (int i = 0; i < 32; i++)
        if (((k->attr_mask >> i) & 1) && !format_has(k->attr_fmt[i], VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT, true)) return false;
    return true;
}

static bool list_pipe_add(const RecPipe *r) {  // (into the record, once; rec_lock held)
    uint64_t h = hash_words(REC_PIPE_SEED, r, sizeof *r);
    if (!h) h = 1;
    if (!rec_file || set_has(&rec_pipes, h)) return false;
    rec_write(REC_PIPE, r, sizeof *r, NULL);
    set_add(&rec_pipes, h);
    return true;
}

typedef struct { int prog, stage; const ListLoc *loc; } ListRef;
static int list_ref_cmp(const void *a, const void *b) {
    const ListLoc *x = ((const ListRef *)a)->loc, *y = ((const ListRef *)b)->loc;
    if (x->file != y->file) return x->file < y->file ? -1 : 1;
    if (x->outer_off != y->outer_off) return x->outer_off < y->outer_off ? -1 : 1;
    return x->inner_off < y->inner_off ? -1 : x->inner_off > y->inner_off;
}

static void shader_list_seed(void) {
    if (getenv("LARECOMP_NO_SHADER_LIST") || !rec_ready) return;
    uint64_t t0 = plat_now_ns();
    size_t zn, n;
    char *text = NULL;  // (test) LARECOMP_SHADER_LIST=<file>: another list (tools/shader_list.py -o <file>), not the shipped one
    if (getenv("LARECOMP_SHADER_LIST")) {
        size_t tn;
        uint8_t *t = read_file(getenv("LARECOMP_SHADER_LIST"), &tn);
        text = calloc(1, tn + 1);
        for (size_t i = 0, k = 0, comment = 0, start = 1; t && i < tn; i++) {  // (the base64 in its quotes; lines
            if (start && t[i] == '/') comment = 1;                            // starting with // skipped - base64
            start = t[i] == '\n';                                              // has '/' in it)
            if (start) comment = 0;
            if (!comment && t[i] != '"' && t[i] > ' ') text[k++] = (char)t[i];
        }
        free(t);
        LOG("[shader] shader list from %s\n", getenv("LARECOMP_SHADER_LIST"));
    }
    uint8_t *z = b64_decode(text ? text : shader_list_b64, &zn), *b = z ? rt_inflate(z, zn, &n) : NULL;
    free(z), free(text);
    ListHdr lh;
    if (!b || n < sizeof lh || (memcpy(&lh, b, sizeof lh), lh.magic != LIST_MAGIC) || lh.version != LIST_VERSION ||
        lh.key_size != sizeof(ShaderKey) || lh.prog_size != sizeof(RecProg) || lh.pipe_size != sizeof(RecPipe)) {
        LOG("[shader] shipped shader list: not this build's layout - not used\n");
        free(b);
        return;
    }
    uint64_t sum = hash_words(LIST_MAGIC, b, n);
    char want[32], have[32] = "";
    snprintf(want, sizeof want, "%016llx", (unsigned long long)sum);
    FILE *f = fopen(LIST_DONE, "rb");
    if (f) { if (!fgets(have, sizeof have, f)) have[0] = 0; fclose(f); }
    if (!strcmp(have, want) && !getenv("LARECOMP_SHADER_LIST_AGAIN")) { free(b); return; }
    GameFiles *gf = game_files_open();
    if (!gf) {  // (not set up yet: next time)
        LOG("[shader] shipped shader list: the game files can't be read - not used this time\n");
        free(b);
        return;
    }
    if ((f = fopen(LIST_DONE, "wb"))) fprintf(f, "%s\n", want), fclose(f);  // (tried once: never again, even if it crashes)
    // the files, then the programs (each its record and its stages' locations), then the pipelines
    size_t at = sizeof lh;
    char **files = calloc(lh.nfiles + 1, sizeof *files);
    for (uint32_t i = 0; i < lh.nfiles && at + 2 <= n; i++) {
        uint16_t l;
        memcpy(&l, b + at, 2);
        files[i] = calloc(1, l + 1u);
        if (at + 2 + l <= n) memcpy(files[i], b + at + 2, l);
        at += 2 + l;
    }
    typedef struct { RecProg r; ListLoc loc[3]; uint8_t *code[3]; bool want; } ListProg;
    ListProg *lp = calloc(lh.nprogs + 1, sizeof *lp);
    int nwant = 0, have_already = 0, other_device = 0;
    for (uint32_t i = 0; i < lh.nprogs && at + sizeof(RecProg) <= n; i++) {
        memcpy(&lp[i].r, b + at, sizeof(RecProg));
        at += sizeof(RecProg);
        int ns = lp[i].r.nstages == 3 ? 3 : 2;
        if (at + ns * sizeof(ListLoc) > n) break;
        memcpy(lp[i].loc, b + at, ns * sizeof(ListLoc));
        at += ns * sizeof(ListLoc);
        bool fits = prog_for_device(&lp[i].r);
        pthread_mutex_lock(&rec_lock);
        bool had = set_has(&rec_progs, lp[i].r.ckey);
        pthread_mutex_unlock(&rec_lock);
        lp[i].want = fits && !had;
        nwant += lp[i].want, have_already += had, other_device += !fits;
    }
    atomic_store(&seed_total, nwant);
    // the code of the programs to add, by location: each asset inflated once, each stream in it once
    ListRef *refs = malloc((size_t)(nwant * 3 + 1) * sizeof *refs);
    int nrefs = 0;
    for (uint32_t i = 0; i < lh.nprogs; i++)
        for (int s = 0; lp[i].want && s < lp[i].r.nstages; s++) refs[nrefs++] = (ListRef){(int)i, s, &lp[i].loc[s]};
    qsort(refs, nrefs, sizeof *refs, list_ref_cmp);
    uint8_t *outer = NULL, *inner = NULL;
    size_t outer_n = 0, inner_n = 0;
    const ListLoc *outer_of = NULL, *inner_of = NULL;
    uint64_t inflated = 0;
    for (int i = 0; i < nrefs; i++) {
        const ListLoc *L = refs[i].loc;
        if (L->file >= lh.nfiles) continue;
        if (!outer_of || outer_of->file != L->file || outer_of->outer_off != L->outer_off || outer_of->kind != L->kind) {
            free(outer), free(inner);
            outer = inner = NULL, outer_n = inner_n = 0, outer_of = L, inner_of = NULL;
            int64_t fsz = L->kind == 1 ? (int64_t)L->outer_size : game_files_size(gf, files[L->file]);
            uint8_t *raw = fsz > 0x20 ? malloc((size_t)fsz) : NULL;
            if (raw && game_files_read(gf, files[L->file], L->kind == 1 ? L->outer_off : 0, raw, (uint64_t)fsz)) {
                if (L->kind == 1) outer = rt_inflate(raw + 0x20, (size_t)fsz - 0x20, &outer_n), free(raw);  // (RFRM > MTRL)
                else outer = raw, outer_n = (size_t)fsz;
                inflated += outer_n;
            } else free(raw);
        }
        if (!outer) continue;
        if (!inner_of || inner_of->inner_off != L->inner_off) {
            free(inner);
            inner = L->inner_off < outer_n ? rt_inflate(outer + L->inner_off, outer_n - L->inner_off, &inner_n) : NULL;
            inner_of = L;
        }
        ListProg *p = &lp[refs[i].prog];
        uint32_t len = p->r.len[refs[i].stage];
        if (inner && L->code_off <= inner_n && len <= inner_n - L->code_off && len > 0x80) {
            p->code[refs[i].stage] = malloc(len);
            memcpy(p->code[refs[i].stage], inner + L->code_off, len);
        }
    }
    free(outer), free(inner), free(refs);
    // each program whose code was all found and has its hash: into the record, then the pipelines of those it has
    int added = 0, missing = 0, pipes_added = 0, pipes_skipped = 0;
    for (uint32_t i = 0; i < lh.nprogs; i++) {
        ListProg *p = &lp[i];
        if (!p->want) continue;
        bool all = true;
        for (int s = 0; s < p->r.nstages; s++) all = all && p->code[s];
        if (all && prog_ckey(&p->r, (const uint8_t *const *)p->code) == p->r.ckey) {
            ProgIn in = {.r = p->r, .owned = false};
            for (int s = 0; s < 3; s++) in.code[s] = p->code[s];
            pthread_mutex_lock(&rec_lock);
            if (rec_file && !set_has(&rec_progs, in.r.ckey)) rec_write(REC_PROG, &in.r, sizeof in.r, &in), set_add(&rec_progs, in.r.ckey);
            pthread_mutex_unlock(&rec_lock);
            added++;
        } else missing++;
        for (int s = 0; s < 3; s++) free(p->code[s]);
        if ((added + missing) % 32 == 0) atomic_store(&seed_done, added + missing);
    }
    atomic_store(&seed_done, added + missing);
    for (uint32_t i = 0; i < lh.npipes && at + sizeof(RecPipe) <= n; i++, at += sizeof(RecPipe)) {
        RecPipe r;
        memcpy(&r, b + at, sizeof r);
        pthread_mutex_lock(&rec_lock);
        bool ours = set_has(&rec_progs, r.ckey);
        pthread_mutex_unlock(&rec_lock);
        if (!ours) continue;
        if (!list_pipe_here(&r)) { pipes_skipped++; continue; }
        RecPipe twin = r;  // (the HDR / SDR twin: an 8-bit sRGB target made 16-bit float, or back)
        bool has_twin = false;
        for (uint32_t c = 0; c < r.k.ncolor && c < 8; c++) {
            if (r.k.color[c] == VK_FORMAT_R8G8B8A8_SRGB) twin.k.color[c] = VK_FORMAT_R16G16B16A16_SFLOAT, has_twin = true;
            else if (r.k.color[c] == VK_FORMAT_R16G16B16A16_SFLOAT) twin.k.color[c] = VK_FORMAT_R8G8B8A8_SRGB, has_twin = true;
        }
        pthread_mutex_lock(&rec_lock);
        pipes_added += list_pipe_add(&r);
        if (has_twin) pipes_added += list_pipe_add(&twin);
        pthread_mutex_unlock(&rec_lock);
    }
    for (uint32_t i = 0; i < lh.nfiles; i++) free(files[i]);
    free(files), free(lp), free(b);
    game_files_close(gf);
    LOG("[shader] shipped shader list: %d programs added from the game files (%d recorded already, %d for another kind "
        "of device, %d not found), %d pipelines added (%d this device can't build); %.0f MB inflated in %.1f s\n",
        added, have_already, other_device, missing, pipes_added, pipes_skipped, inflated / 1e6, (plat_now_ns() - t0) / 1e9);
}

void vk_preload_seed_progress(int *done, int *total) { *done = atomic_load(&seed_done), *total = atomic_load(&seed_total); }

static void *preload_thread(void *arg) {
    (void)arg;
    uint64_t t0 = plat_now_ns();
    FILE *m = fopen(REC_MARKER, "wb");
    if (m) fclose(m);
    shader_list_seed();  // (the shipped list's programs this player hasn't seen, into the record: built below too)
    PreParse pp = {0};
    pthread_mutex_lock(&rec_lock);  // (the record as it is now: appends wait for the read)
    if (rec_file) fflush(rec_file);
    size_t n;
    uint8_t *b = read_file(REC_PATH, &n);
    if (b) rec_parse(b, n, pre_note, &pp);
    pthread_mutex_unlock(&rec_lock);
    free(b);
    // the programs by their inputs' hash, each as get_program would make it (its code: the record's copies)
    for (pre_cap = 16; pre_cap < (size_t)pp.np * 2; pre_cap *= 2) {}
    pre_tab = calloc(pre_cap, sizeof *pre_tab);
    pre_all = malloc((pp.np ? pp.np : 1) * sizeof *pre_all);
    int nold = 0, nother = 0;
    for (int i = 0; i < pp.np; i++) {
        PreProg *o = pp.progs[i];
        bool other = !prog_for_device(&o->in.r), old = !other && pre_old_tables(&o->in);
        nold += old, nother += other;
        if (old || other || pre_lookup(o->in.r.ckey)) {  // (or recorded twice: two processes at once)
            for (int k = 0; k < 3; k++) free((void *)o->in.code[k]);
            free(o);
            continue;
        }
        size_t s = (o->in.r.ckey ^ (o->in.r.ckey >> 31)) & (pre_cap - 1);
        while (pre_tab[s]) s = (s + 1) & (pre_cap - 1);
        pre_tab[s] = o;
        pre_all[pre_n++] = o;
        uint64_t code[3], cmax[3];
        for (int k = 0; k < 3; k++) code[k] = (uintptr_t)o->in.code[k], cmax[k] = o->in.r.len[k];
        Prog *t = calloc(1, sizeof *t);
        prog_init(t, code, cmax, &o->in.r.vkey, &o->in.r.fkey, o->in.r.gs, o->in.r.emul, o->in.r.gs_in);
        t->ckey = o->in.r.ckey;
        t->pre = o;
        o->prog = t;
    }
    free(pp.progs);
    if (nother) LOG("[shader] pre-load: %d recorded programs for another kind of device left out\n", nother);
    if (nold) LOG("[shader] pre-load: %d recorded programs from before jump tables were read left out\n", nold);
    int npipes = 0;
    U64Set seen = {0};
    for (int i = 0; i < pp.nl; i++) {
        RecPipe *r = &pp.pipes[i];
        pipe_key_canon(&r->k);  // (an earlier build's keys: as draw_ makes them now; the same ones once each)
        PreProg *o = pre_lookup(r->ckey);
        uint64_t h = hash_words(REC_PIPE_SEED, r, sizeof *r);
        if (!o || !pipe_key_sane(&r->k) || set_has(&seen, h ? h : 1)) continue;
        set_add(&seen, h ? h : 1);
        Pipe *q = calloc(1, sizeof *q);
        memcpy(&q->k, &r->k, sizeof q->k);
        q->k.prog = o->prog;
        q->hash = hash_words(0xcbf29ce484222325ull, &q->k, sizeof q->k);  // (as draw_ hashes its key)
        if (!q->hash) q->hash = 1;
        q->pre = true;
        if (o->npipes == o->cap) o->pipes = realloc(o->pipes, (o->cap = o->cap ? o->cap * 2 : 8) * sizeof *o->pipes);
        o->pipes[o->npipes++] = q;
        npipes++;
    }
    free(seen.v);
    free(pp.pipes);
    atomic_store(&pre_total, pre_n + npipes);
    atomic_store(&pre_published, true);
    LOG("[shader] pre-loading %d programs, %d pipelines\n", pre_n, npipes);
    // translated here one by one (the translator isn't re-entrant), compiled and built on the workers
    for (int i = 0; i < pre_n; i++) {
        Prog *t = pre_all[i]->prog;
        translate_program(t);
        if (atomic_load(&t->state) == 2)  // (translation failed: no compile, its pipelines go too)
            for (int j = 0; j < pre_all[i]->npipes; j++) atomic_store(&pre_all[i]->pipes[j]->state, 2);
        if (i % 16 == 0) atomic_store(&pre_done, preload_count());
    }
    uint64_t t1 = plat_now_ns();
    int d;
    while ((d = preload_count()) < pre_n + npipes) {
        atomic_store(&pre_done, d);
        plat_sleep_until_ns(plat_now_ns() + 10000000);
    }
    atomic_store(&pre_done, d);
    int bad_progs = 0, built = 0;
    for (int i = 0; i < pre_n; i++) {
        bad_progs += atomic_load(&pre_all[i]->prog->state) != 1;
        for (int j = 0; j < pre_all[i]->npipes; j++) built += atomic_load(&pre_all[i]->pipes[j]->state) == 1;
    }
    LOG("[shader] pre-loaded in %.1f s (translated in %.1f s): %d programs (%d failed), %d of %d pipelines built\n",
        (plat_now_ns() - t0) / 1e9, (t1 - t0) / 1e9, pre_n, bad_progs, built, npipes);
    remove(REC_MARKER);
    atomic_store(&pre_running, false);
    atomic_store(&vk_save_soon, true);  // (device.c pc_saver: what it built into the pipeline cache's file)
    return NULL;
}

// Video > Pre-load shaders on and not done yet in this process: start (from the start screen, once the game is set up;
// or at the game's start without one - then beside it, the game taking what's ready). Off with debug options that
// change translations.
bool g_cli_preload_shaders;  // --preload-shaders (runtime/main.c): this run's pre-load, whatever the setting

void vk_preload_start(void) {
    static bool started;
    if (started || !(g_settings.preload_shaders || g_cli_preload_shaders) || !rec_ready ||
        getenv("LARECOMP_GLSL_OVERRIDE") || getenv("LARECOMP_SAVE_MSL"))
        return;
    started = true;
    atomic_store(&pre_running, true);
    pthread_t t;
    pthread_create(&t, NULL, preload_thread, NULL);
    pthread_detach(t);
}

// true while the pre-load runs; its steps done / all so far (0 / 0 until it has read the record)
bool vk_preload_progress(int *done, int *total) {
    *done = atomic_load(&pre_done), *total = atomic_load(&pre_total);
    return atomic_load(&pre_running);
}

void vk_preload_exit(void) {  // (exit: the game closed during the pre-load - not a crash in it)
    if (atomic_load(&pre_running)) remove(REC_MARKER);
}

// ================================================================== feedback snapshots
static NvnTexture *feedback_tex[4];
static VkImageView feedback_view[4];
static bool feedback_small[4];  // (at the game's size, not the render resolution's: shrink_inputs)
static int nfeedback;
static uint64_t g_cur_fs_hash, g_cur_fs_addr;  // (the fragment shader of the current draw: hash of its code, code address)
static NvnTexture *snap_tex[8];
static bool snap_ok[8];
static const char *snap_why[8];
static const char *snap_reason = "?";
static NvnTexture *small_tex[4];  // (shrink_inputs: these have a copy as they are now)
static void snapshots_invalidate(NvnTexture *t) {
    for (int i = 0; i < 4; i++) if (!t || small_tex[i] == t) small_tex[i] = NULL;
    for (int i = 0; i < 8; i++) if ((!t || snap_tex[i] == t) && snap_ok[i]) { snap_ok[i] = false; snap_why[i] = snap_reason; }
}

typedef struct { NvnTexture *key; TexBackend copy; } Snap;
static Snap snaps[32];
static int nsnaps;

// A bindless handle (TEX.B, SUST): the constant buffer word the shader read it from. Hardware cbuf c >= 3 is the game's
// uniform buffer c - 3 (cbuf_info); cbuf 2 is the driver's handle table (bound textures at 0x20 + 8 * slot, then bound
// images at 0x120 + 8 * slot) - the volumetric fog writer reads its image's handle there. (Indexing the game's buffers
// with c itself read the game's buffer 2 once it bound one: no image in the first corridor of the frigate, the fog
// volume empty, the screen black.)
static uint64_t bindless_handle(int stage, uint32_t cb, uint32_t off) {
    Range u = cb >= 3 && cb - 3 < 18 ? st.ubuf[stage][cb - 3] : (Range){0, 0};
    if (u.addr && off + 4 <= u.size) return *(const uint32_t *)(uintptr_t)(u.addr + off);
    if (cb == 2 && off >= 0x20 && off < 0x160) return off < 0x120 ? st.tex[stage][(off - 0x20) / 8] : st.img[stage][(off - 0x120) / 8];
    return 0;
}

// A shader texture's handle: from the texture bindings (64-bit handles from offset 0x20 of the bound texture cbuf) or,
// bindless (TEX.B: the character gallery's lighting, issue #61), from a constant buffer word. The low 20 bits index
// the texture pool, the next 12 the sampler pool.
static uint64_t shader_tex_handle(int stage, const ShaderTexture *st_) {
    if (st_->bindless) return bindless_handle(stage, st_->bindless_cbuf, st_->bindless_offset);
    int slot = ((int)st_->handle_offset - 0x20) / 8;
    return slot >= 0 && slot < 32 ? st.tex[stage][slot] : 0;
}

static NvnTexture *shader_texture_object(int stage, ShaderTexture *st_) {
    uint64_t h = shader_tex_handle(stage, st_);
    uint32_t tic = h & 0xFFFFF;
    if (!h || !st.tpool || tic >= (uint32_t)st.tpool->count) return NULL;
    return ((NvnTexEntry *)st.tpool->entries)[tic].tex;
}

static bool is_attachment(NvnTexture *t) {
    if (!t) return false;
    if (t == st.rt.depth) return true;
    for (int i = 0; i < st.rt.ncolor; i++) if (t == st.rt.color[i]) return true;
    return false;
}

static TexBackend *snapshot_image(NvnTexture *t, TexBackend *src) {
    Snap *s = NULL;
    for (int i = 0; i < nsnaps; i++) if (snaps[i].key == t) s = &snaps[i];
    if (!s) {
        if (nsnaps == 32) { static int rr; s = &snaps[rr++ & 31]; } else s = &snaps[nsnaps++];
        s->key = t;
    }
    TexBackend *d = &s->copy;
    if (d->image && (d->width != src->width || d->height != src->height || d->format != src->format)) {
        vk_views_forget(d);  // (resolution change)
        vk_defer_image(d->image, d->mem);
        d->image = VK_NULL_HANDLE;
        d->mem = VK_NULL_HANDLE;
    }
    if (!d->image) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = src->format,
                                .extent = {src->width, src->height, 1}, .mipLevels = 1, .arrayLayers = 1,
                                .samples = (VkSampleCountFlagBits)src->samples, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = src->format; d->width = src->width; d->height = src->height; d->depth = 1; d->layers = 1; d->levels = 1;
        d->samples = src->samples; d->aspect = src->aspect; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        vk_image_init_layout(vk_cmd(), d->image, d->aspect);
    }
    return d;
}

// (debug frames) a depth image's depth values as a greyscale PGM, stretched over its own min..max
static void debug_save_depth(TexBackend *b, const char *path) {
    if (!b || !b->image || !(b->aspect & VK_IMAGE_ASPECT_DEPTH_BIT) || b->format != VK_FORMAT_D32_SFLOAT_S8_UINT) return;
    uint64_t n = (uint64_t)b->width * b->height;
    VkSpan out = vk_readback(n * 4);
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    VkBufferImageCopy c = {.bufferOffset = out.off, .imageSubresource = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 0, 1},
                           .imageExtent = {b->width, b->height, 1}};
    vkCmdCopyImageToBuffer(cb, b->image, VK_IMAGE_LAYOUT_GENERAL, out.buf, 1, &c);
    renderer_flush();
    const float *d = out.ptr;
    float lo = 1e30f, hi = -1e30f;
    for (uint64_t i = 0; i < n; i++) { if (d[i] < lo) lo = d[i]; if (d[i] > hi) hi = d[i]; }
    FILE *f = fopen(path, "wb");
    if (!f) return;
    fprintf(f, "P5 %u %u 255\n", b->width, b->height);
    for (uint64_t i = 0; i < n; i++) fputc(hi > lo ? (int)((d[i] - lo) / (hi - lo) * 255.0f) : 0, f);
    fclose(f);
    LOG("[vk] saved %s (%ux%u depth %.6f..%.6f)\n", path, b->width, b->height, lo, hi);
}

// (debug) LARECOMP_COPY_TRACE=<frame>: draws' attachments / sampled textures, copies and snapshots of that frame ("[ct]")
static bool ct_on(void) {
    static const char *e = (const char *)1;
    if (e == (const char *)1) e = getenv("LARECOMP_COPY_TRACE");
    if (!e) return false;
    static uint64_t memo_f = ~0ull;
    static bool memo;
    uint64_t f = renderer_present_count();
    if (f == memo_f) return memo;
    memo_f = f;
    memo = false;
    for (const char *p = e; *p;) {
        if ((uint64_t)strtoll(p, (char **)&p, 10) == f) { memo = true; break; }
        if (*p == ',') p++; else break;
    }
    if (memo) LOG("[ct] ===== frame %llu\n", (unsigned long long)f);
    return memo;
}
static void ct_draw(Prog *pr, const char *what) {
    LOG("[ct] %s fs %016llx rt", what, (unsigned long long)g_cur_fs_hash);
    for (int i = 0; i < st.rt.ncolor; i++) if (st.rt.color[i]) LOG(" c%d=%p/%#x", i, (void *)st.rt.color[i], st.rt.color[i]->format);
    if (st.rt.depth) LOG(" d=%p/%#x%s", (void *)st.rt.depth, st.rt.depth->format, st.ds[0] && st.ds[1] ? "W" : "");
    LOG(" cm %08x vp %.0f %.0f %.0f %.0f sc %d %d %d %d | tex", st.channel_mask, st.viewport[0][0], st.viewport[0][1], st.viewport[0][2],
        st.viewport[0][3], st.scissor[0][0], st.scissor[0][1], st.scissor[0][2], st.scissor[0][3]);
    ShaderInfo *infos[2] = {pr->vi, pr->fi};
    for (int sg = 0; sg < 2; sg++)
        for (int i = 0; i < (infos[sg] ? infos[sg]->ntex : 0); i++) {
            NvnTexture *t = shader_texture_object(sg, &infos[sg]->tex[i]);
            if (t) LOG(" %s%p/%#x", sg ? "" : "v:", (void *)t, t->format);
        }
    LOG("\n");
}

// ================================================================== copy elision (depth copies)
// The game copies its main depth buffer whole, every frame, into textures that are then only sampled while the
// source keeps its depth (the water / transparency depth input), or that get their depth cleared right away
// (stencil kept). At 3x internal resolution each such copy is ~0.15 ms of pure bandwidth. Instead of copying, the
// destination becomes an alias: sampling it (and copying from it) reads the source's image. The alias ends before
// anything changes either side:
//   - the source is about to be overwritten whole (both aspects cleared): the two images swap - the destination
//     keeps the contents without a copy, the source is cleared in the destination's old image;
//   - the destination is about to be overwritten in some aspects (its depth cleared): only the other aspects are
//     copied (stencil, a quarter of the bytes);
//   - anything else (a draw writing depth / stencil, a partial clear, a copy or upload into either, the
//     destination bound as an attachment, a texture freed or reallocated): the real copy is made first.
// Only same-size, same-format, single-level, single-sample depth/stencil images, whole-image copies.
// LARECOMP_VK_COPY_OPT=0: always copy (the old behaviour).
typedef struct { NvnTexture *src, *dst; VkImage simg, dimg; } CopyAlias;
extern uint32_t vk_view_gen;
static CopyAlias aliases[8];
static int naliases;
static uint64_t stat_alias_made, stat_alias_renamed, stat_alias_partial, stat_alias_copied;

static int copy_opt(void) {
    static int on = -1;
    if (on < 0) { const char *e = getenv("LARECOMP_VK_COPY_OPT"); on = e && *e ? atoi(e) : 1; }
    return on;
}

// still valid: both textures keep the images the alias was made with (a resolution change reallocates them)
static bool alias_valid(const CopyAlias *a) {
    const TexBackend *s = a->src->backend, *d = a->dst->backend;
    return s && d && s->image == a->simg && d->image == a->dimg;
}

static void alias_drop(int i) {
    aliases[i] = aliases[--naliases];
    vk_view_gen++;  // (exec.c's per-frame view memo: the destination's views change)
}

// the real copy of the aspects asked for, into the destination's own image
static void alias_copy(CopyAlias *a, VkImageAspectFlags aspects, const char *why) {
    TexBackend *s = a->src->backend, *d = a->dst->backend;
    aspects &= d->aspect;
    if (!aspects) return;
    vk_end_pass();
    st.rt_dirty = true;
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    gp_mark(cb, "copy texture (deferred, %s%s) %ux%u", why, aspects == d->aspect ? "" : ", stencil only", a->dst->width, a->dst->height);
    VkImageCopy c = {.srcSubresource = {aspects, 0, 0, 1}, .dstSubresource = {aspects, 0, 0, 1}, .extent = {d->width, d->height, 1}};
    vkCmdCopyImage(cb, s->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &c);
    if (aspects == d->aspect) stat_alias_copied++; else stat_alias_partial++;
    if (ct_on()) LOG("[ct] alias copy %p -> %p aspects %#x (%s)\n", (void *)a->src, (void *)a->dst, aspects, why);
}

// t is about to be written; full: the aspects of it the write overwrites whole (0: unknown / partial)
static void alias_before_write(NvnTexture *t, VkImageAspectFlags full, const char *why) {
    if (!naliases || !t) return;
    for (int i = naliases - 1; i >= 0; i--) {
        CopyAlias *a = &aliases[i];
        if (!alias_valid(a)) { alias_drop(i); continue; }
        if (a->dst != t) continue;
        // (LARECOMP_VK_COPY_OPT=2: all aspects even then - for comparing the stencil-only copy's cost)
        alias_copy(a, ((TexBackend *)t->backend)->aspect & (copy_opt() == 2 ? ~0u : ~full), why);
        alias_drop(i);
    }
    NvnTexture *heir = NULL;  // t overwritten whole: one destination can take its image instead of a copy
    if (t->backend && (((TexBackend *)t->backend)->aspect & ~full) == 0)
        for (int i = 0; i < naliases && !heir; i++) if (aliases[i].src == t) heir = aliases[i].dst;
    for (int i = naliases - 1; i >= 0; i--) {
        CopyAlias *a = &aliases[i];
        if (a->src != t || a->dst == heir) continue;
        alias_copy(a, ((TexBackend *)a->dst->backend)->aspect, why);
        alias_drop(i);
    }
    int rename = -1;
    for (int i = 0; i < naliases; i++) if (heir && aliases[i].src == t && aliases[i].dst == heir) rename = i;
    if (rename >= 0) {
        CopyAlias *a = &aliases[rename];
        TexBackend *s = a->src->backend, *d = a->dst->backend;
        vk_end_pass();
        st.rt_dirty = true;
        VkImage im = s->image; s->image = d->image; d->image = im;
        VmaAllocation m = s->mem; s->mem = d->mem; d->mem = m;
        vk_views_forget(s);
        vk_views_forget(d);
        stat_alias_renamed++;
        if (ct_on()) LOG("[ct] alias rename %p -> %p (%s)\n", (void *)a->src, (void *)a->dst, why);
        alias_drop(rename);
    }
}

// the texture whose image holds t's contents (t itself unless it is an alias)
static NvnTexture *alias_read(NvnTexture *t) {
    for (int i = 0; i < naliases; i++)
        if (aliases[i].dst == t) {
            if (alias_valid(&aliases[i])) return aliases[i].src;
            alias_drop(i);
            return t;
        }
    return t;
}

// copy_texture: a whole-image copy that can be an alias instead (true: done)
static bool alias_make(NvnTexture *src, NvnTexture *dst, TexBackend *s, TexBackend *d) {
    if (!copy_opt() || src == dst) return false;
    if (s == d && s->image) return true;  // (two texture objects over one image, textures.c: nothing to copy)
    if (!(s->aspect & (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT))) return false;
    if (s->format != d->format || s->width != d->width || s->height != d->height || s->aspect != d->aspect || s->levels != 1 ||
        d->levels != 1 || s->layers != 1 || d->layers != 1 || s->depth != 1 || d->depth != 1 || s->samples != 1 || d->samples != 1 ||
        s->base_type != d->base_type || s->presented || d->presented || !s->image || !d->image || !s->gpu_owned || !d->gpu_owned)
        return false;
    // the destination's previous contents (or alias) are replaced whole; a destination that is itself the source of
    // aliases gets those resolved first
    alias_before_write(dst, d->aspect, "copy dst");
    src = alias_read(src);  // (a copy of an alias: of its source)
    s = src->backend;
    if (src == dst) return true;  // (copied back onto itself)
    if (naliases == (int)(sizeof aliases / sizeof aliases[0])) return false;
    aliases[naliases++] = (CopyAlias){src, dst, s->image, d->image};
    vk_view_gen++;
    stat_alias_made++;
    return true;
}

// textures.c: t is being freed - an alias source hands its contents over first
void vk_alias_texture_destroyed(NvnTexture *t) {
    if (naliases) alias_before_write(t, 0, "freed");
}
void vk_alias_reset(void) { naliases = 0; }  // (reboot: every texture goes)

// (renderer_stats, once per stats interval) copies made aliases / renamed / partly or fully copied later
void vk_alias_stats(void) {
    static int n;
    if (!stat_alias_made || (n++ > 5 && n % 30)) return;
    LOG("[vk] copy alias: %llu made, %llu renamed, %llu stencil-only, %llu copied later (live %d)\n",
        (unsigned long long)stat_alias_made, (unsigned long long)stat_alias_renamed, (unsigned long long)stat_alias_partial,
        (unsigned long long)stat_alias_copied, naliases);
    stat_alias_made = stat_alias_renamed = stat_alias_partial = stat_alias_copied = 0;
}

// draws: attachments written (or a destination bound at all) end the aliases involved
static void alias_draw_check(void) {
    if (!naliases) return;
    for (int i = 0; i < st.rt.ncolor; i++)
        if (st.rt.color[i]) alias_before_write(st.rt.color[i], 0, "color target");
    NvnTexture *d = st.rt.depth;
    if (!d) return;
    bool writes = (st.ds[0] && st.ds[1]) || (st.ds[3] && ((st.stencil_mask[0] | st.stencil_mask[1]) & 0xFF));
    bool is_dst = false;
    for (int i = 0; i < naliases; i++) is_dst |= aliases[i].dst == d;
    if (writes || is_dst) alias_before_write(d, 0, writes ? "depth write" : "dst bound");
}

static void resolve_feedback(Prog *pr) {
    nfeedback = 0;
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_NO_FEEDBACK") != NULL;
    if (off) return;
    ShaderInfo *infos[2] = {pr->vi, pr->fi};
    for (int sg = 0; sg < 2; sg++)
        for (int i = 0; i < infos[sg]->ntex; i++) {
            NvnTexture *t = shader_texture_object(sg, &infos[sg]->tex[i]);
            if (!is_attachment(t)) continue;
            bool have = false;
            for (int k = 0; k < nfeedback; k++) have |= feedback_tex[k] == t;
            if (have || nfeedback == 4) continue;
            static int nosnap = -1;
            if (nosnap < 0) nosnap = getenv("LARECOMP_NO_SNAPSHOT_REUSE") != NULL;
            int si = -1;
            for (int k = 0; k < 8; k++) if (snap_tex[k] == t) si = k;
            bool self_write = t == st.rt.depth && st.ds[0] && st.ds[1];
            TexBackend *src = vk_tex(t, true);
            Snap *existing = NULL;
            for (int k = 0; k < nsnaps; k++) if (snaps[k].key == t && snaps[k].copy.image) existing = &snaps[k];
            VkImageAspectFlags sa = src->aspect & VK_IMAGE_ASPECT_DEPTH_BIT ? VK_IMAGE_ASPECT_DEPTH_BIT : src->aspect;
            static const VkComponentMapping id = {0};
            if (!nosnap && si >= 0 && (snap_ok[si] || self_write) && existing) {
                feedback_tex[nfeedback] = t;
                feedback_small[nfeedback] = false;
                feedback_view[nfeedback++] = vk_image_view(&existing->copy, VK_IMAGE_VIEW_TYPE_2D, src->format, 0, 1, 0, 1, id, sa);
                continue;
            }
            stat_feedback_copies++;
            if (ct_on()) LOG("[ct] snapshot %p %ux%u (was %s, si %d)\n", (void *)t, src->width, src->height, si >= 0 ? snap_why[si] : "new", si);
            vk_end_pass();
            TexBackend *dst = snapshot_image(t, src);
            VkCommandBuffer cb = vk_cmd();
            vk_full_barrier(cb);
            gp_mark(cb, "feedback snapshot %ux%u fmt %d", src->width, src->height, src->format);
            VkImageCopy rg = {.srcSubresource = {src->aspect, 0, 0, 1}, .dstSubresource = {src->aspect, 0, 0, 1},
                              .extent = {src->width, src->height, 1}};
            vkCmdCopyImage(cb, src->image, VK_IMAGE_LAYOUT_GENERAL, dst->image, VK_IMAGE_LAYOUT_GENERAL, 1, &rg);
            if (g_debug_frame && (src->aspect & VK_IMAGE_ASPECT_DEPTH_BIT)) {
                static int nd;
                char path[128];
                snprintf(path, sizeof path, "build/fbdepth_%03d_src.pgm", nd);
                debug_save_depth(src, path);
                snprintf(path, sizeof path, "build/fbdepth_%03d_snap.pgm", nd++);
                debug_save_depth(dst, path);
                cb = vk_cmd();
            }
            feedback_tex[nfeedback] = t;
            feedback_small[nfeedback] = false;
            feedback_view[nfeedback++] = vk_image_view(dst, VK_IMAGE_VIEW_TYPE_2D, src->format, 0, 1, 0, 1, id, sa);
            if (si < 0) { static int rr; si = rr++ & 7; snap_tex[si] = t; }
            snap_ok[si] = true;
            st.rt_dirty = true;
        }
}

// The glow and the exposure start from the lit picture drawn small: 400x225, and 1024x512 (each then halved further).
// Those stay at the game's size (textures.c tex_scalable) while the picture is as large as the display, so with samples
// placed for a 1600x900 one that first step skipped texels: it shrank the picture 6.4 times at 1440p and 12.8 at 200% of
// it, not 4. Small lights fell between the samples in one frame and not in the next, and their glow flickered (issue
// #155, the light strings at the frigate's start). So a pass at the game's size reads the lit picture at the game's size
// too: averaged down, halved at most at a time. LARECOMP_NO_SMALL_INPUTS=1: as it is.
#define FMT_LIT 0x3f  // (R11G11B10F)
#define SMALL_KEY 1   // (the finished copy; the halved ones on the way follow)
static void shrink_inputs(Prog *pr) {
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_NO_SMALL_INPUTS") != NULL;
    NvnTexture *rt = st.rt.ncolor > 0 ? st.rt.color[0] : NULL;
    if (off || !rt || rt->target != 1 || rt->format != FMT_LIT) return;
    if (vk_tex(rt, true)->scalable) return;
    for (int i = 0; i < pr->fi->ntex; i++) {
        NvnTexture *t = shader_texture_object(1, &pr->fi->tex[i]);
        if (!t || nfeedback == 4 || t->target != 1 || t->format != FMT_LIT || t->width <= rt->width || is_attachment(t)) continue;
        TexBackend *src = vk_tex(naliases ? alias_read(t) : t, false);
        if (!src->scalable || src->samples > 1 || src->aspect != VK_IMAGE_ASPECT_COLOR_BIT || src->sx < 1.05f) continue;
        bool have = false;
        for (int k = 0; k < nfeedback; k++) have |= feedback_tex[k] == t;
        if (have) continue;
        static const VkComponentMapping id = {0};
        NvnTexture *key = t;  // (each step's image is kept under a key of its own, past the texture's)
        TexBackend *d = NULL;
        for (int k = 0; k < 4; k++)
            if (small_tex[k] == t)
                for (int n = 0; n < nsnaps; n++)
                    if (snaps[n].key == (NvnTexture *)((char *)t + SMALL_KEY) && snaps[n].copy.image) d = &snaps[n].copy;
        if (!d) {
            vk_end_pass();  // (first: a new image's layout barrier can't go inside a pass)
            if (ct_on()) LOG("[ct] %p %ux%u averaged down to %ux%u\n", (void *)t, src->width, src->height, t->width, t->height);
            TexBackend *from = src;
            for (int step = 1; from->width > t->width; step++, from = d) {
                TexBackend like = *src;
                bool last = from->width <= 2 * t->width;
                like.width = last ? t->width : from->width / 2;
                like.height = last ? t->height : from->height / 2;
                key = (NvnTexture *)((char *)t + (last ? SMALL_KEY : SMALL_KEY + step));
                d = snapshot_image(key, &like);
                VkCommandBuffer cb = vk_cmd();
                vk_full_barrier(cb);
                gp_mark(cb, "averaged %ux%u to %ux%u", from->width, from->height, d->width, d->height);
                VkImageBlit bl = {.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                                  .srcOffsets = {{0}, {(int32_t)from->width, (int32_t)from->height, 1}},
                                  .dstOffsets = {{0}, {(int32_t)d->width, (int32_t)d->height, 1}}};
                vkCmdBlitImage(cb, from->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &bl, VK_FILTER_LINEAR);
            }
            if (!d) continue;
            st.rt_dirty = true;
            static int rr;
            small_tex[rr++ & 3] = t;
        }
        feedback_tex[nfeedback] = t;
        feedback_small[nfeedback] = true;
        feedback_view[nfeedback++] = vk_image_view(d, VK_IMAGE_VIEW_TYPE_2D, d->format, 0, 1, 0, 1, id, VK_IMAGE_ASPECT_COLOR_BIT);
    }
}

// ================================================================== resource binding
static VkDescriptorBufferInfo ubo_span(VkSpan s, uint64_t size) {
    uint64_t max = g_vk.props.limits.maxUniformBufferRange;
    return (VkDescriptorBufferInfo){s.buf, s.off, size > max ? max : size};
}

// ---- Stereoscopic 3D (Display tab "Stereoscopic 3D", discussion #171): each frame drawn once for each eye, side by side.
// The game draws one picture. Its command lists are run as they're submitted, for the left eye, and once more at the
// present, for the right one (vk_stereo_frame): their memory is the game's until it's told the frame is done. The second
// time leaves out what isn't drawing - copies in from memory and back out, timers, queries, fences, compute that writes
// no image.
// The eyes: every draw through a camera has the camera's block in vertex cbuf 3 (and the fragment stage's, to look up
// light, shadows and reflections), 544 bytes, taken from the game's own matrices - the clip matrix (+0, column-major,
// of the model where it has one), the model-view rows (+64 without, +112 with the translation), the model's and its
// inverse (+160, +208), the view rows (+256, +304), the projection (+352), its inverse (+416), the world projection's
// inverse (+480). Each eye's draws read a copy of it (stereo_block) with the eye moved to its side and the picture
// shifted back so that what's stereo_screen meters away lands in the same place for both: at the screen. A true
// off-axis camera, no shader changed. The sky (no translation) is endlessly far away. The arm cannon, half a meter from
// the eyes, would stick out of the screen and strain them: as if STEREO_GUN times as big and as far (the same picture,
// with less depth). The reticles and scan icons, drawn 1.25 m away whatever they're over: at the target's distance
// (runtime/hle/game.c stereo_aim_frame). The helmet, the HUD, the pause screens and everything flat stay as they are, at the screen.
#define STEREO_GUN 3.0f
#define STEREO_EYES 0.064f  // (meters between the eyes at 100%)
#define STEREO_LISTS 512
static struct {
    int mode;        // this frame's STEREO_* (latched at the last present: a frame has both eyes or one)
    bool second;     // the second run, for the right eye
    bool over;       // more lists than fit: this frame has one picture
    int n;
    uint32_t w, h;   // the presented image, in the game's units
    struct { uint64_t handle; __typeof__(st) at; } *l;  // each list and the state it started from
    TexBackend left; // the left eye's picture
} sv;
int vk_stereo_mode(void) { return sv.mode; }

// The camera block of the draw being made is for the eyes: 0 no, 1 the world, 2 the arm cannon, 3 the reticles
static int stereo_draw(void) {
    if (!sv.mode || !sv.w) return 0;
    float zn = st.depth_range[0][0], zf = st.depth_range[0][1];
    int kind = zf < 0.0391f ? (zn > 0.0097f && zn < 0.0098f ? 2 : zn == 0 && zf > 0.0385f ? 3 : 0) : zn > 0.0385f ? 1 : 0;
    if (!kind) return 0;
    const NvnTexture *t = st.rt.ncolor && st.rt.color[0] ? st.rt.color[0] : st.rt.depth;
    // (the screen's shape, down to a quarter of it: not shadow maps, reflections, probes)
    return t && t->width * 4u >= sv.w && fabsf((float)t->width * sv.h - (float)t->height * sv.w) < 0.02f * t->width * sv.h ? kind : 0;
}

static bool stereo_block(float *f, int kind) {
    const float *p = f + 88;
    if (!(p[0] > 0.1f && fabsf(p[5]) > 0.1f && p[11] == -1.0f && p[15] == 0.0f && p[1] == 0 && p[2] == 0 && p[3] == 0 &&
          p[4] == 0 && p[8] == 0 && p[12] == 0 && isfinite(f[12]) && isfinite(f[15])))
        return false;
    static int flat = -1;  // (debug) LARECOMP_STEREO_FLAT=1: both eyes in one place - the two pictures have to be the same
    if (flat < 0) flat = getenv("LARECOMP_STEREO_FLAT") != NULL;
    if (flat) return true;
    float eye = STEREO_EYES * 0.5f * g_settings.stereo_depth / 100.0f * (sv.second ? 1 : -1), m = p[0];
    float k = m * eye / g_settings.stereo_screen;
    bool sky = fabsf(f[31]) < 1e-6f && fabsf(f[35]) < 1e-6f && fabsf(f[39]) < 1e-6f;
    if (kind == 2) eye /= STEREO_GUN;
    if (kind == 3) {
        extern float stereo_aim_distance(void);
        if (sky || !(f[39] < -1.2f && f[39] > -1.3f)) return false;
        eye *= -f[39] / stereo_aim_distance();
    }
    if (sky) eye = 0;
    for (int c = 0; c < 4; c++) f[c * 4] += k * f[c * 4 + 3];
    f[12] -= m * eye;
    f[31] -= eye, f[67] -= eye, f[79] -= eye;
    f[96] -= k;
    f[116] -= k / m, f[132] -= k / m;
    return true;
}

// (debug) LARECOMP_STEREO_LOG=<frame>,...: every camera block that frame's draws read, and what it's taken for
static void stereo_log(uint64_t addr, int kind) {
    static const char *e = (const char *)1;
    static uint64_t frame = ~0ull, seen[1024];
    static int n;
    static bool on;
    if (e == (const char *)1) e = getenv("LARECOMP_STEREO_LOG");
    if (!e || sv.second) return;
    if (frame != renderer_present_count()) {
        frame = renderer_present_count(), n = 0, on = false;
        for (const char *p = e; *p;) { if (strtoull(p, (char **)&p, 10) == frame) on = true; if (*p) p++; }
    }
    if (!on) return;
    for (int i = 0; i < n; i++) if (seen[i] == addr) return;
    if (n < 1024) seen[n++] = addr;
    const float *f = (const float *)(uintptr_t)addr;
    extern float stereo_aim_distance(void);
    if (kind == 3) LOG("[stereo] aiming %.2f m away\n", stereo_aim_distance());
    LOG("[stereo] frame %llu %llx kind %d depth %g-%g target %u fs %016llx | m00 %.4f | at %.3f %.3f %.3f scale %.4f | view %.2f %.2f %.2f\n",
        (unsigned long long)frame, (unsigned long long)addr, kind, st.depth_range[0][0], st.depth_range[0][1],
        st.rt.ncolor && st.rt.color[0] ? st.rt.color[0]->width : 0, (unsigned long long)g_cur_fs_hash, f[88], f[31], f[35], f[39],
        sqrtf(f[28] * f[28] + f[32] * f[32] + f[36] * f[36]), f[67], f[71], f[75]);
}

static bool stereo_cbuf(uint64_t addr, VkSpan *out) {
    int kind = stereo_draw();
    stereo_log(addr, kind);
    if (!kind) return false;
    static struct { uint64_t addr, seq; int kind; bool second, ok; VkSpan span; } tab[256];
    uint64_t seq = vk_pending_seq() + (gcopy_gen << 40), h = (addr >> 8) * 0x9E3779B97F4A7C15ull;
    uint32_t slot = (uint32_t)(h >> 40) & 255;
    if (tab[slot].seq != seq || tab[slot].addr != addr || tab[slot].kind != kind || tab[slot].second != sv.second) {
        float f[136];
        memcpy(f, (const void *)(uintptr_t)addr, sizeof f);
        tab[slot].ok = stereo_block(f, kind);
        if (tab[slot].ok) tab[slot].span = vk_transient_copy(f, sizeof f, 256);
        tab[slot].addr = addr, tab[slot].seq = seq, tab[slot].kind = kind, tab[slot].second = sv.second;
    }
    *out = tab[slot].span;
    return tab[slot].ok;
}

// Constant buffer k of a stage, copied into transient memory.
static VkDescriptorBufferInfo cbuf_info(int stage, ShaderInfo *si, int k, uint32_t gx, uint32_t gy, uint32_t gz) {
    static const uint8_t zeros[0x10000];
    if (k == 0) {
        uint32_t drv[0x800 / 4] = {0};
        if (stage == 5) {
            drv[0x200 / 4] = gx; drv[0x204 / 4] = gy; drv[0x208 / 4] = gz;
            for (int i = 0; i < 16; i++) {
                uint32_t *u = &drv[(0x210 + 16 * i) / 4];
                u[0] = (uint32_t)st.ubuf[5][i].addr; u[1] = (uint32_t)(st.ubuf[5][i].addr >> 32); u[2] = (uint32_t)st.ubuf[5][i].size;
                uint32_t *e = &drv[(0x310 + 16 * i) / 4];
                e[0] = (uint32_t)st.sbuf[5][i].addr; e[1] = (uint32_t)(st.sbuf[5][i].addr >> 32); e[2] = (uint32_t)st.sbuf[5][i].size;
            }
        } else {
            uint32_t base = 0x110 + 0x100 * (stage == 1 ? 4 : 0);
            for (int i = 0; i < 16; i++) {
                uint32_t *e = &drv[(base + 16 * i) / 4];
                e[0] = (uint32_t)st.sbuf[stage][i].addr;
                e[1] = (uint32_t)(st.sbuf[stage][i].addr >> 32);
                e[2] = (uint32_t)st.sbuf[stage][i].size;
            }
        }
        uint64_t size = si->cbuf_size[0] > sizeof drv ? sizeof drv : (si->cbuf_size[0] ? si->cbuf_size[0] : 256);
        if (size < 0x500 && stage == 5) size = 0x500;
        return ubo_span(copy_dedupe(stage == 5 ? DEDUPE_DRV_C : stage == 1 ? DEDUPE_DRV_F : DEDUPE_DRV_V, drv, size, 256), size);
    }
    if (k == 1) {  // compiler constants stored after the shader code
        NvnShaderStage *ss = &st.program->stages[stage];
        uint64_t size = ss->const_size ? ss->const_size : 16;
        if (size < si->cbuf_size[1]) size = si->cbuf_size[1];
        return ubo_span(guest_copy(ss->code_addr + ss->const_offset, size), size);  // (constant: shared per submission)
    }
    int idx = k - 3;  // cbuf_base
    Range r = (idx >= 0 && idx < 18) ? st.ubuf[stage][idx] : (Range){0, 0};
    uint64_t size = si->cbuf_size[k] ? si->cbuf_size[k] : 256;
    if (!r.addr) return ubo_span(vk_transient_copy(zeros, size, 256), size);
    if ((si->cbuf_dynamic & (1u << k)) && r.size) size = r.size > 0x10000 ? 0x10000 : r.size;
    if (size > r.size && r.size) size = r.size;
    if (size < 16) size = 16;
    VkSpan eye;
    if (sv.mode && r.size == 544 && size <= 544 && stage <= 1 && stereo_cbuf(r.addr, &eye)) return ubo_span(eye, size);
    // snapshot: later CPU writes must not leak in. Shared by the draws of one submission binding the same range:
    // within a command list nothing writes guest memory (no inline UpdateUniformBuffer: that writes through below
    // and drops the shared copies).
    return ubo_span(guest_copy(r.addr, size), size);
}

// Global memory (shader LDG/STG, maxwell_gmem_base = HEAP_BASE): a window onto the guest heap imported as a GPU buffer
// (VK_EXT_external_memory_host), zero-copy, so compute results land in guest memory. Shaders find the window through
// gbase (translate.c: its heap offset and size); vertex / index data outside it is copied. The import pins its pages,
// so it covers only the heap the game set up (SetHeapSize), made on first use - and on macOS only the part holding the
// game's memory pools, all the GPU can address on the Switch (a pool's GPU address is its CPU address: objects.c).
// There the GPU's memory is the Mac's own and pinned pages count against what the GPU may use at once: the whole
// 3.3 GB heap left an 8 GB MacBook (5.4 GB for the GPU) out of memory - "Insufficient Memory", device lost - wherever
// a new effect's resources came on top (issue #66); the pools take ~1.8 GB of it in the first rooms. The window grows
// in GMEM_PIECE steps as pools appear (the game makes them from the top of the heap down while loading). On macOS it
// grows only before a command list runs, the old window freed first (gmem_grow); elsewhere a window replaced by a
// larger one stays alive until the submissions that may use it are done (gmem_dead).
// It stops at the device's largest allocation (g_vk.max_alloc: 2 GB on Mesa's llvmpipe, whose vertex fetches from a
// larger import came out empty - the title screen's logo and movie; 2 GB on AMD's Windows driver too). There shaders
// find it through gbase as on macOS (gmem_windowed) and it is the 2 GB ending at the top of the game's memory pools:
// the bottom 2 GB, as before, left out every pool above it - Samus' shadow (transform feedback into a buffer ~2.9 GB
// into the heap: xfb_layout) was missing on AMD cards (issue #40). Vertex / index data outside the window is copied.
// A grown window stays within that size too (gmem_clamp): it kept all it had covered, so a pool made above it took it
// past the device's 4 GB with Game memory at 6 GB - 4094 then 4222 MB on NVIDIA's Linux driver, where Samus and the
// enemies turned black after a while and a restart cleared it (issue #149), 4095 then 4223 MB on RADV, whose next
// submission failed ("not enough memory for command submission", device lost - issue #180). Now its bottom goes.
// Several windows (gmem_nwin > 1: wherever one buffer can't hold the whole heap, but on macOS): the pools don't stay
// within one. AMD's Windows driver has 2 GB: after ~33 minutes, an elevator from the Phazon Mines made a pool at +1147 MB,
// 5 MB below the window, and Samus, the enemies and the gunship were black from there on - their lights read as zero
// (issue #207). Intel's UHD 620 has 1 GB, and the pools span 1.5 GB at the title screen: black from the start (issue
// #208; v0.1.4 bound the whole heap there, past the device's limit). So the first window ends at the heap's top and never
// moves, and gmem_low[i] are the ones below it, each ending where the one above it may reach down to and made as far
// down as the pools go, with some room (gmem_lower): 0.5 GB, so that none is made in play (0.1 to 0.4 s for that much).
// LARECOMP_VK_NO_GMEM=1: no import, reads return zero.
// Where the heap is shareable memory (Linux with udmabuf, platform.h plat_guest_shared) it is imported as dma-bufs
// instead, 64 MB pieces bound into one sparse buffer: a host-pointer import is an amdgpu userptr buffer, whose every
// page the kernel walks again at each submission that uses it (~5 ms a submission for the 3.3 GB heap on a Steam Deck,
// ~15 ms a frame - the frame rate's largest cost there); a dma-buf is ordinary GPU memory. LARECOMP_VK_NO_DMABUF=1: the
// host-pointer import.
#define GMEM_USAGE (VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT | \
                    VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT)
static VkBuffer gmem_buf;
static VkDeviceMemory gmem_mem;                              // (host-pointer import)
static VkDeviceMemory gmem_piece[HEAP_MAX_LIMIT / GMEM_PIECE + 1];  // (dma-buf import) bound into gmem_buf
static int gmem_npiece;
static VmaAllocation gmem_alloc;  // (mirror: gmem_mirror) its device-local memory
static bool gmem_mirror;     // gmem_buf is a device-local copy of the window, not the heap itself (gmem_mirror_make)
static bool gmem_untracked;  // (Linux) a host-pointer import: no write tracking, no vertex cache
static uint64_t gmem_base, gmem_size;  // the window: heap offsets [gmem_base, gmem_base + gmem_size)
typedef struct { VkBuffer buf; VkDeviceMemory mem, pieces[HEAP_MAX_LIMIT / GMEM_PIECE + 1]; int npieces; VmaAllocation alloc;
                 uint64_t base, size; uint64_t tried; } GmemWin;  // (tried: 1 + the base last attempted)
static GmemWin gmem_low[GMEM_WINDOWS_MAX - 1];  // the windows below it, from the top down (gmem_nwin() - 1 of them)
static uint64_t gmem_addr[GMEM_WINDOWS_MAX];  // (vk_heap_share) each window's device address, the first's first

// Android: Adreno's driver can't take the guest heap as it is (no VK_EXT_external_memory_host, no dma-bufs), and an app
// has no page write tracking to keep a mirror of it current, so shaders read zeros: black models. There the heap is made
// of the GPU's memory instead: pieces of cached, coherent device memory, mapped by the driver, and the mappings moved to
// where the guest has its heap (mremap) before the game starts. Nothing is copied either way. The pieces are never
// unmapped or freed: the driver doesn't know where its mappings went. Shaders read them by their device addresses (a
// storage buffer reaches 128 MB there). LARECOMP_VK_HEAP_SHARE=0: off.
// Only the part that holds the game's memory pools (gmem_want, below: +1024 to +3072 MB): that memory is taken at once
// and can't be swapped out, and with all 3.3 GB of it a phone with 8 GB ended the game for lack of memory. The rest is
// ordinary memory, there when it's used.
#define GMEM_SHARE_TOP (256ull << 20)   // (left out at the heap's top)
#define GMEM_SHARE_SIZE (2048ull << 20)
// Called before the game's first start, with nothing in the heap yet; a later start in this process finds the heap wiped
// (plat_reset_guest leaves the pieces in place: platform/linux.c).
void vk_heap_share(void) {
#ifdef __ANDROID__
    const char *e = getenv("LARECOMP_VK_HEAP_SHARE");
    if (gmem_nshared || g_vk.host_import || g_vk.dmabuf_import || !g_vk.address || (e && !atoi(e))) return;
    uint64_t t0 = SDL_GetTicksNS(), most = 0;
    {
        VkPhysicalDeviceMaintenance4Properties m4 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_PROPERTIES};
        VkPhysicalDeviceMaintenance3Properties m3 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_3_PROPERTIES, .pNext = &m4};
        VkPhysicalDeviceProperties2 p2 = {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2, .pNext = &m3};
        vkGetPhysicalDeviceProperties2(g_vk.phys, &p2);
        most = (m3.maxMemoryAllocationSize < m4.maxBufferSize ? m3.maxMemoryAllocationSize : m4.maxBufferSize) & ~(GMEM_PIECE - 1);
    }
    const uint64_t hi = HEAP_MAX - GMEM_SHARE_TOP, lo = hi - GMEM_SHARE_SIZE;
    int n = most ? (int)((hi - lo + most - 1) / most) : 0;
    const char *why = n < 1 || n > GMEM_WINDOWS_MAX ? "too many pieces" : NULL;
    const VkPhysicalDeviceMemoryProperties *mp;
    vmaGetMemoryProperties(g_vk.vma, &mp);
    int done = 0;
    for (uint64_t off = lo; off < hi && !why; off += most, done++) {
        uint64_t size = hi - off < most ? hi - off : most;
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = size,
                                 .usage = GMEM_USAGE | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT};
        VkBuffer buf;
        if (vkCreateBuffer(g_vk.dev, &bi, NULL, &buf) != VK_SUCCESS) { why = "no buffer"; break; }
        VkMemoryRequirements req;
        vkGetBufferMemoryRequirements(g_vk.dev, buf, &req);
        const VkMemoryPropertyFlags want = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT |
                                           VK_MEMORY_PROPERTY_HOST_CACHED_BIT;
        int type = -1;
        for (uint32_t i = 0; i < mp->memoryTypeCount && type < 0; i++)
            if ((req.memoryTypeBits >> i & 1) && (mp->memoryTypes[i].propertyFlags & want) == want) type = (int)i;
        VkMemoryAllocateFlagsInfo fl = {.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO, .flags = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT};
        VkMemoryAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .pNext = &fl, .allocationSize = req.size,
                                   .memoryTypeIndex = (uint32_t)type};
        VkDeviceMemory mem;
        void *at;
        if (type < 0) why = "no cached, coherent memory type";
        else if (req.size != size) why = "a piece isn't its size";
        else if (vkAllocateMemory(g_vk.dev, &ai, NULL, &mem) != VK_SUCCESS) why = "no memory";
        else if (vkBindBufferMemory(g_vk.dev, buf, mem, 0) != VK_SUCCESS || vkMapMemory(g_vk.dev, mem, 0, VK_WHOLE_SIZE, 0, &at) != VK_SUCCESS)
            why = "not mapped";
        else if (!plat_guest_move(HEAP_BASE + off, at, size)) why = "the mapping can't be moved";
        if (why) break;
        VkBufferDeviceAddressInfo da = {.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO, .buffer = buf};
        int w = n - 1 - done;  // (the top piece is the first window)
        gmem_addr[w] = vkGetBufferDeviceAddress(g_vk.dev, &da);
        if (w) gmem_low[w - 1] = (GmemWin){.buf = buf, .mem = mem, .base = off, .size = size};
        else gmem_buf = buf, gmem_mem = mem, gmem_base = off, gmem_size = size;
    }
    if (why) {  // (pieces already moved stay the heap's memory, unknown to the shaders)
        LOG("[vk] guest heap as the GPU's memory: %s (piece %d of %d)\n", why, done + 1, n);
        memset(gmem_low, 0, sizeof gmem_low);
        return;
    }
    gmem_nshared = n;
    gmem_untracked = true;
    LOG("[vk] guest heap made of the GPU's memory: +%llu to +%llu MB in %d pieces, %.1f ms\n", (unsigned long long)(lo >> 20),
        (unsigned long long)(hi >> 20), n, (SDL_GetTicksNS() - t0) / 1e6);
#endif
}

// The window that holds heap offsets [off, off + size) whole: its buffer and where it starts. False: none does.
static bool gmem_find(uint64_t off, uint64_t size, VkBuffer *buf, uint64_t *base) {
    if (!gmem_buf) return false;
    if (off >= gmem_base && off + size <= gmem_base + gmem_size) { *buf = gmem_buf, *base = gmem_base; return true; }
    for (int i = 0; i < gmem_nwin() - 1; i++) {
        const GmemWin *w = &gmem_low[i];
        if (w->buf && off >= w->base && off + size <= w->base + w->size) { *buf = w->buf, *base = w->base; return true; }
    }
    return false;
}
static bool gmem_edge(uint64_t off) {  // (does a window start there?)
    if (off == gmem_base) return true;
    for (int i = 0; i < gmem_nwin() - 1; i++) if (gmem_low[i].buf && gmem_low[i].base == off) return true;
    return false;
}
// The heap span of the game's memory pools (nvnMemoryPoolInitialize on the game's threads; heap offsets)
static _Atomic uint64_t pool_lo = UINT64_MAX, pool_hi;

void backend_pool_created(uint64_t addr, uint64_t size, uint32_t flags) {
    if ((flags & NVN_POOL_VIRTUAL) || !size || addr < HEAP_BASE || addr - HEAP_BASE >= HEAP_MAX) return;  // (virtual:
    uint64_t lo = addr - HEAP_BASE, hi = lo + size, v;                                                       // other pools' pages)
    for (v = atomic_load(&pool_lo); lo < v && !atomic_compare_exchange_weak(&pool_lo, &v, lo);) {}
    for (v = atomic_load(&pool_hi); hi > v && !atomic_compare_exchange_weak(&pool_hi, &v, hi);) {}
    static _Atomic bool said;
    if (gmem_nshared && (hi > HEAP_MAX - GMEM_SHARE_TOP || lo < HEAP_MAX - GMEM_SHARE_TOP - GMEM_SHARE_SIZE) && !atomic_exchange(&said, true))
        LOG("[vk] a memory pool outside the GPU's part of the heap: +%.1f MB, %.1f MB (shaders read zeros there)\n", lo / 1048576.0,
            size / 1048576.0);
}

// Windows replaced by a larger one: freed once the submissions that may still use them are done.
#define GMEM_DEAD 16
static struct { VkBuffer buf; VkDeviceMemory mem, pieces[HEAP_MAX_LIMIT / GMEM_PIECE + 1]; int npieces; uint64_t seq;
                VmaAllocation alloc; } gmem_dead[GMEM_DEAD];
static int gmem_ndead;

static void gmem_free(VkBuffer buf, VkDeviceMemory mem, const VkDeviceMemory *pieces, int npieces, VmaAllocation alloc) {
    if (alloc) vmaDestroyBuffer(g_vk.vma, buf, alloc);
    else if (buf) vkDestroyBuffer(g_vk.dev, buf, NULL);
    if (mem) vkFreeMemory(g_vk.dev, mem, NULL);
    for (int i = 0; i < npieces; i++) vkFreeMemory(g_vk.dev, pieces[i], NULL);
}

static void gmem_free_dead(bool all) {
    uint64_t done = all ? ~0ull : vk_completed_seq();
    int k = 0;
    for (int i = 0; i < gmem_ndead; i++) {
        if (gmem_dead[i].seq > done) { gmem_dead[k++] = gmem_dead[i]; continue; }
        gmem_free(gmem_dead[i].buf, gmem_dead[i].mem, gmem_dead[i].pieces, gmem_dead[i].npieces, gmem_dead[i].alloc);
    }
    gmem_ndead = k;
}

static void gmem_release(void) {  // (nothing submitted may still use it)
    gmem_free(gmem_buf, gmem_mem, gmem_piece, gmem_npiece, gmem_alloc);
    gmem_buf = VK_NULL_HANDLE;
    gmem_mem = VK_NULL_HANDLE;
    gmem_alloc = VK_NULL_HANDLE;
    gmem_npiece = 0;
    for (int i = 0; i < GMEM_WINDOWS_MAX - 1; i++) {
        GmemWin *w = &gmem_low[i];
        gmem_free(w->buf, w->mem, w->pieces, w->npieces, w->alloc);
        memset(w, 0, sizeof *w);
    }
}

// The current window, replaced: freed after the pending submission (draws recorded into it may use it). The caller
// has made room (gmem_import: no waiting here - the pending submission isn't submitted yet).
static void gmem_retire(void) {
    gmem_dead[gmem_ndead].buf = gmem_buf;
    gmem_dead[gmem_ndead].mem = gmem_mem;
    memcpy(gmem_dead[gmem_ndead].pieces, gmem_piece, sizeof gmem_piece[0] * (size_t)gmem_npiece);
    gmem_dead[gmem_ndead].npieces = gmem_npiece;
    gmem_dead[gmem_ndead].alloc = gmem_alloc;
    gmem_dead[gmem_ndead++].seq = vk_pending_seq();
    gmem_buf = VK_NULL_HANDLE;
    gmem_mem = VK_NULL_HANDLE;
    gmem_alloc = VK_NULL_HANDLE;
    gmem_npiece = 0;
}

static void gmem_retire_low(GmemWin *w) {  // (as gmem_retire: the caller has made room)
    gmem_dead[gmem_ndead].buf = w->buf;
    gmem_dead[gmem_ndead].mem = w->mem;
    memcpy(gmem_dead[gmem_ndead].pieces, w->pieces, sizeof w->pieces[0] * (size_t)w->npieces);
    gmem_dead[gmem_ndead].npieces = w->npieces;
    gmem_dead[gmem_ndead].alloc = w->alloc;
    gmem_dead[gmem_ndead++].seq = vk_pending_seq();
    memset(w, 0, sizeof *w);
}

static bool gmem_import_dmabuf(uint64_t base, uint64_t size, VkBuffer *pbuf, VkDeviceMemory *pieces, int *npieces) {
#ifndef __linux__
    (void)base; (void)size; (void)pbuf; (void)pieces; (void)npieces;
    return false;
#else
    static int no = -1;
    if (no < 0) no = getenv("LARECOMP_VK_NO_DMABUF") != NULL;
    if (no || !g_vk.dmabuf_import) return false;
    PFN_vkGetMemoryFdPropertiesKHR fdprops = (PFN_vkGetMemoryFdPropertiesKHR)vkGetDeviceProcAddr(g_vk.dev, "vkGetMemoryFdPropertiesKHR");
    if (!fdprops) return false;
    VkExternalMemoryBufferCreateInfo eb = {.sType = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO,
                                           .handleTypes = VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT};
    VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .pNext = &eb, .flags = VK_BUFFER_CREATE_SPARSE_BINDING_BIT,
                             .size = size, .usage = GMEM_USAGE};
    VkBuffer buf;
    if (vkCreateBuffer(g_vk.dev, &bi, NULL, &buf) != VK_SUCCESS) return false;
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(g_vk.dev, buf, &req);
    VkSparseMemoryBind binds[HEAP_MAX_LIMIT / GMEM_PIECE + 1];
    int n = 0;
    const char *why = NULL;
    if (GMEM_PIECE % req.alignment) why = "piece alignment";
    for (uint64_t off = 0; off < size && !why; off += GMEM_PIECE, n++) {
        uint64_t len = size - off < GMEM_PIECE ? size - off : GMEM_PIECE;
        int fd = plat_guest_dmabuf(HEAP_BASE + base + off, len);
        if (fd < 0) { why = "no dma-buf (udmabuf)"; break; }
        VkMemoryFdPropertiesKHR fp = {.sType = VK_STRUCTURE_TYPE_MEMORY_FD_PROPERTIES_KHR};
        uint32_t types = fdprops(g_vk.dev, VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT, fd, &fp) == VK_SUCCESS
                             ? fp.memoryTypeBits & req.memoryTypeBits : 0;
        VkImportMemoryFdInfoKHR imp = {.sType = VK_STRUCTURE_TYPE_IMPORT_MEMORY_FD_INFO_KHR,
                                       .handleType = VK_EXTERNAL_MEMORY_HANDLE_TYPE_DMA_BUF_BIT_EXT, .fd = fd};
        VkMemoryAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .pNext = &imp, .allocationSize = len,
                                   .memoryTypeIndex = types ? (uint32_t)__builtin_ctz(types) : 0};
        if (!types || vkAllocateMemory(g_vk.dev, &ai, NULL, &pieces[n]) != VK_SUCCESS) {  // (imported: the fd is the driver's)
            close(fd);
            why = types ? "import failed" : "no memory type";
            break;
        }
        binds[n] = (VkSparseMemoryBind){.resourceOffset = off, .size = len, .memory = pieces[n]};
    }
    if (!why) {
        VkSparseBufferMemoryBindInfo bb = {.buffer = buf, .bindCount = (uint32_t)n, .pBinds = binds};
        VkBindSparseInfo bs = {.sType = VK_STRUCTURE_TYPE_BIND_SPARSE_INFO, .bufferBindCount = 1, .pBufferBinds = &bb};
        VkFenceCreateInfo fi = {.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        VkFence fence;
        // (bound before any submission uses it: sparse binds aren't ordered with submissions)
        if (vkCreateFence(g_vk.dev, &fi, NULL, &fence) != VK_SUCCESS) why = "fence";
        else {
            if (vkQueueBindSparse(g_vk.queue, 1, &bs, fence) != VK_SUCCESS ||
                vkWaitForFences(g_vk.dev, 1, &fence, VK_TRUE, UINT64_MAX) != VK_SUCCESS)
                why = "sparse bind failed";
            vkDestroyFence(g_vk.dev, fence, NULL);
        }
    }
    if (why) {
        LOG("[vk] guest heap as dma-bufs: %s (piece %d): host-pointer import instead\n", why, n);
        for (int i = 0; i < n; i++) vkFreeMemory(g_vk.dev, pieces[i], NULL);
        vkDestroyBuffer(g_vk.dev, buf, NULL);
        return false;
    }
    *pbuf = buf;
    *npieces = n;
    return true;
#endif
}

static uint64_t gmem_idle_ns;  // (gmem_grow) the wait for the GPU before this import, for its log line

// The heap at host as a buffer through VK_EXT_external_memory_host.
static bool gmem_import_host(void *host, uint64_t size, VkBuffer *pbuf, VkDeviceMemory *pmem) {
    PFN_vkGetMemoryHostPointerPropertiesEXT props =
        (PFN_vkGetMemoryHostPointerPropertiesEXT)vkGetDeviceProcAddr(g_vk.dev, "vkGetMemoryHostPointerPropertiesEXT");
    VkMemoryHostPointerPropertiesEXT mp = {.sType = VK_STRUCTURE_TYPE_MEMORY_HOST_POINTER_PROPERTIES_EXT};
    if (!g_vk.host_import || !props ||
        props(g_vk.dev, VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT, host, &mp) != VK_SUCCESS ||
        !mp.memoryTypeBits)
        return false;
    VkImportMemoryHostPointerInfoEXT imp = {.sType = VK_STRUCTURE_TYPE_IMPORT_MEMORY_HOST_POINTER_INFO_EXT,
                                            .handleType = VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT,
                                            .pHostPointer = host};
    VkMemoryAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, .pNext = &imp, .allocationSize = size,
                               .memoryTypeIndex = (uint32_t)__builtin_ctz(mp.memoryTypeBits)};
    if (vkAllocateMemory(g_vk.dev, &ai, NULL, pmem) != VK_SUCCESS) return false;
    VkExternalMemoryBufferCreateInfo eb = {.sType = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_BUFFER_CREATE_INFO,
                                           .handleTypes = VK_EXTERNAL_MEMORY_HANDLE_TYPE_HOST_ALLOCATION_BIT_EXT};
    VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .pNext = &eb, .size = size, .usage = GMEM_USAGE};
    if (vkCreateBuffer(g_vk.dev, &bi, NULL, pbuf) != VK_SUCCESS) { vkFreeMemory(g_vk.dev, *pmem, NULL); *pmem = VK_NULL_HANDLE; return false; }
    vkBindBufferMemory(g_vk.dev, *pbuf, *pmem, 0);
#ifdef __linux__
    plat_guest_untrack();  // (write tracking would stall on the userptr import: platform/linux.c)
    gmem_untracked = true;
#endif
    return true;
}

// LARECOMP_VK_GMEM_MIRROR=1: the heap mirrored even where it can be imported (a test of gmem_mirror_make); =0: never
// mirrored (shader reads of the heap return zero where it can't be imported, as before the mirror)
static int gmem_mirror_mode(void) {  // 1 always, 0 where it can't be imported, -1 never
    static int m = -2;
    if (m == -2) { const char *e = getenv("LARECOMP_VK_GMEM_MIRROR"); m = !e ? 0 : atoi(e) ? 1 : -1; }
    return m;
}
static bool gmem_mirror_make(uint64_t base, uint64_t size, VkBuffer *pbuf, VmaAllocation *palloc, VkBuffer obuf, uint64_t obase,
                             uint64_t osize);
static void gmem_mirror_writeback(VkCommandBuffer cb, VkBuffer src, uint64_t src_off, uint64_t off, uint64_t size);
static bool pt_init(void);

// The window [base, base + size) (heap offsets, GMEM_PIECE-aligned base) imported - or mirrored where it can't be
// (gmem_mirror_make) - replacing the current one.
static bool gmem_import(uint64_t base, uint64_t size) {
    if (gmem_buf && gmem_ndead == GMEM_DEAD) gmem_free_dead(false);
    if (gmem_buf && gmem_ndead == GMEM_DEAD) return false;  // (old windows still in use: the current one meanwhile)
    VkBuffer buf = VK_NULL_HANDLE;
    VkDeviceMemory mem = VK_NULL_HANDLE, pieces[HEAP_MAX_LIMIT / GMEM_PIECE + 1];
    VmaAllocation alloc = VK_NULL_HANDLE;
    int npieces = 0, mm = gmem_mirror_mode();
    bool mirror = false;
    void *host = (void *)(uintptr_t)(HEAP_BASE + base);
    uint64_t t0 = SDL_GetTicksNS();
    if (mm == 1 || (!gmem_import_dmabuf(base, size, &buf, pieces, &npieces) && !gmem_import_host(host, size, &buf, &mem))) {
        if (mm < 0 || !gmem_mirror_make(base, size, &buf, &alloc, gmem_mirror ? gmem_buf : VK_NULL_HANDLE, gmem_base, gmem_size)) return false;
        mirror = true;
    }
    if (gmem_buf) gmem_retire();  // (the window grew: draws recorded since the last submission may use the old one)
    gmem_buf = buf;
    gmem_mem = mem;
    gmem_alloc = alloc;
    gmem_mirror = mirror;
    memcpy(gmem_piece, pieces, sizeof pieces[0] * (size_t)npieces);
    gmem_npiece = npieces;
    gmem_base = base;
    gmem_size = size;
    LOG("[vk] guest heap %s for shader global memory: %llu MB", mirror ? "mirrored (CPU writes copied in at each submission)"
        : "imported", (unsigned long long)(size >> 20));
    if (base || size < kernel_heap_size()) LOG(" at heap +%llu MB (the game's memory pools)", (unsigned long long)(base >> 20));
    LOG(", %.1f ms", (SDL_GetTicksNS() - t0) / 1e6);
    if (npieces) LOG(", %d dma-bufs", npieces);
    if (gmem_idle_ns) LOG(", the old one freed first (%.1f ms waiting for the GPU)", gmem_idle_ns / 1e6), gmem_idle_ns = 0;
    LOG("\n");
    return true;
}

// The window wanted now: the heap the game set up; on macOS the span of its memory pools (in GMEM_PIECE steps); on
// another windowed device (gmem_windowed: the heap is larger than its largest allocation) as much as it allows, ending
// a little above the pools' top - made once (no imports while loading: ~330 ms for 2 GB on an RX 9070). The game makes
// its pools from the top of the heap down (LARECOMP_LOG_POOLS): when the window is first made they end at +3017 MB of
// the 3328 MB heap, small ones go on up to +3027 MB over the next ~80 frames, and the rooms' pools are made lower and
// lower, nearly back to back: down to +1276 MB after the intro, +1260 MB in Tallon Overworld (1.77 GB in all), and the
// macOS window was 2 GB in the Chozo Ruins (issue #75: +1024 to +3072 MB in its 64 MB steps). So the top is the pools'
// top + 16 MB rounded up to 64 MB: +3072 MB, the window +1024 to +3072 MB. Ending at the heap's top (+1280 MB up)
// would leave pools out already after the intro.
// A window [*lo, *hi) kept within the device's most (g_vk.max_alloc): where it is larger, (windowed, not macOS) its
// top - the pools -, else its bottom (shaders address the heap from its start; macOS as before)
static void gmem_clamp(uint64_t *lo, uint64_t *hi) {
    uint64_t cap = g_vk.max_alloc & ~0xFFFFull;
    if (!cap || *hi - *lo <= cap) return;
    if (gmem_windowed() && !GMEM_WINDOW) *lo = *hi - cap;
    else *hi = *lo + cap;
    static bool said;
    if (!said) said = true, LOG("[vk] guest heap import limited to %llu MB (the most the device takes in one buffer): heap "
                                "+%llu MB to +%llu MB\n", (unsigned long long)((*hi - *lo) >> 20),
                                (unsigned long long)(*lo >> 20), (unsigned long long)(*hi >> 20));
}

static bool gmem_want(uint64_t *lo, uint64_t *hi) {
    uint64_t l = 0, h = (kernel_heap_size() + 0xFFFF) & ~0xFFFFull;
    if (h > HEAP_MAX) h = HEAP_MAX;
    if (gmem_nwin() > 1) {  // (the first of several: the heap's top, wherever the pools are - gmem_lower)
        if (atomic_load(&pool_lo) >= atomic_load(&pool_hi) || !h) return false;
        uint64_t w = gmem_wsize();
        *lo = h > w ? (h - w + GMEM_PIECE - 1) & ~(GMEM_PIECE - 1) : 0, *hi = h;
        return true;
    }
    if (gmem_windowed()) {
        uint64_t pl = atomic_load(&pool_lo), ph = atomic_load(&pool_hi);
        if (pl >= ph) return false;  // (no pools yet: nothing the GPU can address)
        uint64_t top = (ph + (GMEM_WINDOW ? 0 : 16ull << 20) + GMEM_PIECE - 1) / GMEM_PIECE * GMEM_PIECE;
        if (top < h) h = top;
        if (GMEM_WINDOW) l = pl & ~(GMEM_PIECE - 1);
    }
    if (h <= l) return false;  // (no heap yet, or pools past it)
    gmem_clamp(&l, &h);
    *lo = l, *hi = h;
    return h > l;
}

// The window to grow to from the current one: it keeps what it covered, as far as the device's most allows (gmem_clamp).
// False: no change.
static bool gmem_grown(uint64_t *lo, uint64_t *hi) {
    if (gmem_base < *lo) *lo = gmem_base;
    if (gmem_base + gmem_size > *hi) *hi = gmem_base + gmem_size;
    gmem_clamp(lo, hi);
    return *lo != gmem_base || *hi != gmem_base + gmem_size;
}

static uint64_t gmem_tried_lo, gmem_tried_hi;  // the window last attempted (gmem_info: not again and again)

// One of the windows below the first, over [base, base + size), replacing what it was.
static bool gmem_low_make(GmemWin *w, uint64_t base, uint64_t size) {
    VkBuffer buf = VK_NULL_HANDLE;
    VkDeviceMemory mem = VK_NULL_HANDLE, pieces[HEAP_MAX_LIMIT / GMEM_PIECE + 1];
    VmaAllocation alloc = VK_NULL_HANDLE;
    int npieces = 0;
    uint64_t t0 = SDL_GetTicksNS();
    if (gmem_mirror ? !gmem_mirror_make(base, size, &buf, &alloc, w->buf, w->base, w->size)
                    : !gmem_import_dmabuf(base, size, &buf, pieces, &npieces) &&
                          !gmem_import_host((void *)(uintptr_t)(HEAP_BASE + base), size, &buf, &mem))
        return false;
    uint64_t tried = w->tried;
    if (w->buf) gmem_retire_low(w);
    w->buf = buf, w->mem = mem, w->alloc = alloc, w->base = base, w->size = size, w->tried = tried;
    memcpy(w->pieces, pieces, sizeof pieces[0] * (size_t)npieces);
    w->npieces = npieces;
    LOG("[vk] guest heap window %d: heap +%llu MB to +%llu MB %s, %.1f ms\n", (int)(w - gmem_low) + 2, (unsigned long long)(base >> 20),
        (unsigned long long)((base + size) >> 20), gmem_mirror ? "mirrored" : "imported", (SDL_GetTicksNS() - t0) / 1e6);
    return true;
}

// The windows below the first, as far down as the pools go: made with the first one, 512 MB below the lowest pool then
// (a mirror is video memory: 256 MB), so that the pools of later rooms are in reach already (the first room's are ~200 MB
// lower than the title screen's); a pool below that makes its window again, larger (a mirror: a freeze of seconds).
// (test) LARECOMP_VK_GMEM_ROOM_MB: that room.
static void gmem_lower(void) {
    static int mb = -1;
    if (mb < 0) { const char *e = getenv("LARECOMP_VK_GMEM_ROOM_MB"); mb = e ? atoi(e) : gmem_mirror ? 256 : 512; }
    uint64_t pl = atomic_load(&pool_lo), room = (uint64_t)mb << 20, top = gmem_base, w = gmem_wsize();
    uint64_t want = pl > room ? (pl - room) & ~(GMEM_PIECE - 1) : 0;
    for (int i = 0; i < gmem_nwin() - 1 && top && want < top; i++) {
        GmemWin *g = &gmem_low[i];
        uint64_t end = top > w ? top - w : 0, lo = want > end ? want : end;  // (end: as far down as this one goes)
        if ((!g->buf || (pl < g->base && g->base > end)) && g->tried != lo + 1) {
            if (g->buf && gmem_ndead == GMEM_DEAD) return;  // (old windows still in use: later)
            g->tried = lo + 1;
            if (!gmem_low_make(g, lo, top - lo))
                LOG("[vk] guest heap window %d (heap +%llu MB to +%llu MB) failed: shaders read zero there\n", i + 2,
                    (unsigned long long)(lo >> 20), (unsigned long long)(top >> 20));
        }
        top = end;
    }
}

static uint64_t gmem_reach(void) {  // (the lowest heap offset the windows cover, without a gap)
    uint64_t lo = gmem_base;
    for (int i = 0; i < gmem_nwin() - 1 && gmem_low[i].buf && gmem_low[i].base + gmem_low[i].size == lo; i++) lo = gmem_low[i].base;
    return lo;
}

static bool gmem_touched;  // (a mirror) work recorded since the last gmem_mirror_sync reads or writes it
static VkDescriptorBufferInfo gmem_info(void) {
    if (gmem_nshared) return (VkDescriptorBufferInfo){gmem_buf, 0, gmem_size};
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_VK_NO_GMEM") != NULL ||
                       (!g_vk.host_import && !g_vk.dmabuf_import && (gmem_mirror_mode() < 0 || !pt_init()));
    gmem_touched = true;
    if (gmem_ndead) gmem_free_dead(false);
    uint64_t lo, hi;
    // (macOS: only the first window is made here, with draws recorded - gmem_grow grows it, between command lists)
    if (!off && !(GMEM_WINDOW && gmem_buf) && gmem_want(&lo, &hi) && (!gmem_buf || lo < gmem_base || hi > gmem_base + gmem_size) &&
        (!gmem_buf || gmem_nwin() > 1 || gmem_grown(&lo, &hi))) {
        if (gmem_buf && gmem_nwin() > 1) {  // (the heap grew: all of them anew, the old ones freed once unused)
            if (gmem_ndead + gmem_nwin() > GMEM_DEAD) goto made;
            for (int i = 0; i < gmem_nwin() - 1; i++) if (gmem_low[i].buf) gmem_retire_low(&gmem_low[i]);
            memset(gmem_low, 0, sizeof gmem_low);
        }
        if ((lo != gmem_tried_lo || hi != gmem_tried_hi) && (gmem_tried_lo = lo, gmem_tried_hi = hi, !gmem_import(lo, hi - lo))) {
            if (!gmem_buf) {
                LOG("[vk] guest heap import failed (%llu MB): shader global memory reads return zero\n", (unsigned long long)((hi - lo) >> 20));
                off = 1;
            } else if (gmem_ndead < GMEM_DEAD) {  // (else: old windows still in use - tried again later)
                LOG("[vk] guest heap window not grown to %llu MB (heap +%llu MB): the current one kept\n",
                    (unsigned long long)((hi - lo) >> 20), (unsigned long long)(lo >> 20));
            } else {
                gmem_tried_lo = gmem_tried_hi = 0;
            }
        }
    }
made:
    if (gmem_buf && gmem_nwin() > 1) gmem_lower();
    if (gmem_buf) {
        // (said once) pools the windows miss: shaders read zero there, transform feedback into them isn't captured
        // (issue #40: Samus' shadow on AMD's Windows driver), vertex data there is copied. (macOS: the window catches
        // up with new pools before the next command list - gmem_grow)
        static bool said;
        uint64_t pl = atomic_load(&pool_lo), ph = atomic_load(&pool_hi);
        if (!GMEM_WINDOW && !said && pl < ph && (pl < gmem_reach() || ph > gmem_base + gmem_size))
            said = true, LOG("[vk] the game's memory pools (heap +%llu MB to +%llu MB) reach outside the heap window "
                             "(+%llu MB to +%llu MB): models may be black\n", (unsigned long long)(pl >> 20),
                             (unsigned long long)(ph >> 20), (unsigned long long)(gmem_reach() >> 20),
                             (unsigned long long)((gmem_base + gmem_size) >> 20));
        return (VkDescriptorBufferInfo){gmem_buf, 0, gmem_size};
    }
    static uint32_t zero[1024];
    VkSpan s = vk_transient_copy(zero, sizeof zero, 256);
    return (VkDescriptorBufferInfo){s.buf, s.off, sizeof zero};
}

// Window i + 2, as gmem_info left it (not there: anything, its size in GBase is 0)
static VkDescriptorBufferInfo gmem_low_info(int i) {
    if (i >= 0 && i < GMEM_WINDOWS_MAX - 1 && gmem_low[i].buf) return (VkDescriptorBufferInfo){gmem_low[i].buf, 0, gmem_low[i].size};
    static uint32_t zero[64];
    VkSpan s = vk_transient_copy(zero, sizeof zero, 256);
    return (VkDescriptorBufferInfo){s.buf, s.off, sizeof zero};
}

// (macOS) The window grown where nothing recorded uses the current one: before a command list runs (the game makes
// the pools a list uses before recording it). The GPU finishes everything submitted and the current window is freed
// before the larger one is imported: Metal counts each import whole, pages shared with another included, and MoltenVK
// keeps every allocation resident for every command buffer, so the replaced window kept alive beside the new one
// doubled what was pinned - ~4 GB when it grew to 2048 MB in the Chozo Ruins, and an 8 GB Mac (5.4 GB for the GPU)
// ran out of GPU memory, device lost (issue #75). Costs one wait on the GPU each time the window grows (a few times a
// session, mostly while loading).
static void gmem_grow(void) {
#if GMEM_WINDOW
    uint64_t lo, hi;
    if (!gmem_buf || !gmem_want(&lo, &hi) || (lo >= gmem_base && hi <= gmem_base + gmem_size) || !gmem_grown(&lo, &hi)) return;
    if (lo == gmem_tried_lo && hi == gmem_tried_hi) return;  // (that one failed: not again and again)
    gmem_tried_lo = lo, gmem_tried_hi = hi;
    uint64_t t0 = SDL_GetTicksNS(), base = gmem_base, size = gmem_size;
    wait_why = "heap window";
    renderer_flush();  // (what was recorded since the last submission, submitted; every submission done)
    gmem_idle_ns = SDL_GetTicksNS() - t0;
    gmem_release();
    gmem_free_dead(true);
    if (gmem_import(lo, hi - lo)) return;
    gmem_idle_ns = 0;
    if (gmem_import(base, size))
        LOG("[vk] guest heap window not grown to %llu MB (heap +%llu MB): the current one made again\n",
            (unsigned long long)((hi - lo) >> 20), (unsigned long long)(lo >> 20));
    else
        LOG("[vk] guest heap import failed (%llu MB): shader global memory reads return zero\n", (unsigned long long)(size >> 20));
#endif
}

// Compute dispatches that use global memory: the imported heap is host memory across PCIe on a discrete GPU, and a
// shader storing to it in a loop crawls (the little chain chomps in Madam MeowMeow's house: ~8 ms a frame on a GTX 1660
// Super and on an RTX 3080 Ti alike, which the game then waits for on its fence - 49-53 fps there on the 1660). Before
// such a dispatch its bound storage buffers (sorted, merged) are copied into a device-local buffer, the address table
// (binding GMAP_BUFFER_INDEX) tells the shader (translate.c, GLSL compute) where each range sits, loads and stores
// inside them use that copy, and a shader that stores gets the ranges copied back to the heap right after it (the
// game alternates its buffer sets per frame: the CPU isn't writing them meanwhile). Accesses outside the table use
// the heap as before. LARECOMP_VK_GMEM_FAST=0: no copy (empty table: everything goes to the heap, the old behaviour).
#define GFAST_SIZE (32ull << 20)
static VkBuffer gfast_buf;
static VmaAllocation gfast_mem;
static uint32_t gmap_tab[(GMAP_MAX + 1) * 4];  // this dispatch's table (stage_set copies it into binding 20)
static VkBufferCopy gfast_cp[GMAP_MAX];       // its copies heap -> gfast_buf (reversed after a storing dispatch)
static VkBuffer gfast_src[GMAP_MAX];          // the heap window each was made from (its offsets; kept alive: gmem_retire)
static uint64_t gfast_off[GMAP_MAX];          // ... and the heap offset
static int gfast_n;

static VkDescriptorBufferInfo gfast_info(void) {
    if (!gfast_buf) {
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = GFAST_SIZE,
                                 .usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                                          VK_BUFFER_USAGE_TRANSFER_SRC_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateBuffer(g_vk.vma, &bi, &ai, &gfast_buf, &gfast_mem, NULL));
    }
    return (VkDescriptorBufferInfo){gfast_buf, 0, GFAST_SIZE};
}

static void gfast_prepare(VkCommandBuffer cb) {
    static int on = -1;
    if (on < 0) { const char *e = getenv("LARECOMP_VK_GMEM_FAST"); on = !e || atoi(e) != 0; }
    memset(gmap_tab, 0, sizeof gmap_tab);
    gfast_n = 0;
    gmem_info();  // (the heap import, made on first use)
    gfast_info();
    if (!on || !gmem_buf) return;
    struct { uint64_t lo, hi, base; VkBuffer buf; } r[16];
    int n = 0;
    for (int i = 0; i < 16; i++) {  // heap offsets of the bound storage buffers, 256-aligned
        uint64_t a = st.sbuf[5][i].addr, sz = st.sbuf[5][i].size;
        VkBuffer wb;
        uint64_t base;
        if (!a || !sz || a < HEAP_BASE || !gmem_find(a - HEAP_BASE, sz, &wb, &base)) continue;
        uint64_t lo = (a - HEAP_BASE) & ~255ull, hi = (a - HEAP_BASE + sz + 255) & ~255ull;  // (windows: 64 KB-aligned)
        int k = n++;
        while (k > 0 && r[k - 1].lo > lo) { r[k] = r[k - 1]; k--; }  // (insertion sort by start)
        r[k].lo = lo; r[k].hi = hi; r[k].buf = wb; r[k].base = base;
    }
    int m = 0;
    for (int i = 0; i < n; i++) {  // merge overlapping / nearby ranges (a small gap costs less than another table entry)
        if (m && r[i].buf == r[m - 1].buf && r[i].lo <= r[m - 1].hi + 4096) { if (r[i].hi > r[m - 1].hi) r[m - 1].hi = r[i].hi; }
        else r[m++] = r[i];
    }
    VkBufferCopy cp[16];
    uint64_t off = 0;
    for (int i = 0; i < m; i++) {
        uint64_t len = r[i].hi - r[i].lo;
        if (m > GMAP_MAX || off + len > GFAST_SIZE) return;  // (too much: the heap as before)
        cp[i] = (VkBufferCopy){r[i].lo - r[i].base, off, len};
        gmap_tab[i * 4 + 0] = (uint32_t)r[i].lo;
        gmap_tab[i * 4 + 1] = (uint32_t)len;
        gmap_tab[i * 4 + 2] = (uint32_t)(off >> 2);
        off += (len + 255) & ~255ull;
    }
    if (!m) return;
    if (getenv("LARECOMP_LOG_GFAST")) {  // (debug) =<shader code address hex>: that shader's first tables
        static int nlog;
        if (st.program->stages[5].code_addr == strtoull(getenv("LARECOMP_LOG_GFAST"), NULL, 16) && nlog++ < 40) {
            LOG("[gfast] cs %llx: %d ranges, %llu KB:", (unsigned long long)st.program->stages[5].code_addr, m, (unsigned long long)(off >> 10));
            for (int i = 0; i < m; i++) LOG(" %llx+%llx", (unsigned long long)(r[i].lo + HEAP_BASE), (unsigned long long)(r[i].hi - r[i].lo));
            LOG("\n");
        }
    }
    for (int i = 0, j; i < m; i = j) {  // (the ranges of each window together)
        for (j = i + 1; j < m && r[j].buf == r[i].buf;) j++;
        vkCmdCopyBuffer(cb, r[i].buf, gfast_buf, (uint32_t)(j - i), &cp[i]);
    }
    vk_full_barrier(cb);
    gmap_tab[GMAP_MAX * 4] = (uint32_t)m;
    memcpy(gfast_cp, cp, (size_t)m * sizeof cp[0]);
    for (int i = 0; i < m; i++) gfast_src[i] = r[i].buf, gfast_off[i] = r[i].lo;
    gfast_n = m;
}

// After a storing dispatch: its ranges back to the heap (before anything else reads them: draws, the CPU after the fence).
static void gfast_finish(VkCommandBuffer cb) {
    if (!gfast_n) return;
    VkBufferCopy back[GMAP_MAX];
    for (int i = 0; i < gfast_n; i++) back[i] = (VkBufferCopy){gfast_cp[i].dstOffset, gfast_cp[i].srcOffset, gfast_cp[i].size};
    vk_full_barrier(cb);
    for (int i = 0, j; i < gfast_n; i = j) {
        for (j = i + 1; j < gfast_n && gfast_src[j] == gfast_src[i];) j++;
        vkCmdCopyBuffer(cb, gfast_buf, gfast_src[i], (uint32_t)(j - i), &back[i]);
    }
    vk_full_barrier(cb);
    for (int i = 0; i < gfast_n; i++)  // (a mirror: the results to the heap too, for the CPU)
        gmem_mirror_writeback(cb, gfast_buf, gfast_cp[i].dstOffset, gfast_off[i], gfast_cp[i].size);
    gfast_n = 0;
}

// ---- vertex / index cache
// Reading vertex / index data in place from the imported heap crosses PCIe for every vertex fetched on a discrete GPU
// (outdoors at 3x internal resolution on an RTX 3080 Ti: ~0.7-1.9 ms of GPU a frame; more on PCIe 3.0), and copying it
// per draw instead moves about as much onto the CPU. So each range bound for drawing gets a device-local copy, refreshed
// only where the CPU wrote since (the OS's page write tracking, plat_written_pages, asked at submission: vc_flush): one
// sequential GPU copy of the written pages in the submission's upload buffer (which completes before its draws) instead
// of fetches across the bus. Overlapping ranges are separate entries; the per-page generation keeps them all current.
// Pages the GPU writes itself (a compute dispatch's copy-back, gfast_finish) are never cached: draws over them read the
// heap in place as before, and so does everything when the OS gives no write tracking. LARECOMP_VK_VCACHE=0: off.
#define VC_PAGE 4096ull
#define VC_TAB 8192                   // entries (open addressing)
#define VC_MAX_RANGE (64ull << 20)    // larger bound ranges: read in place
// Device-local bytes kept (the least recently used go first): 768 MB at most, a quarter of the card's video memory on
// a smaller one, and on a discrete GPU only while a quarter of the video memory budget stays free (vc_room): textures
// and render targets come first. (An integrated GPU's one heap may count the game's own memory in it - RADV on a
// Steam Deck: 5461 MB, the cache as before.) A 3 GB card ran out in the frigate with the cache at 768 MB (#201), and a 512 MB integrated GPU
// took its system memory (#202). A texture that finds no room empties the cache (vk_vcache_trim, textures.c).
#define VC_BUDGET_MAX (768ull << 20)
static uint64_t vc_budget = VC_BUDGET_MAX;
static uint32_t vc_heap;  // the largest device-local heap (the one its buffers are in)
static bool vc_discrete;
typedef struct { uint64_t lo, hi, used_seq; uint32_t gen, epoch; VkBuffer buf; VmaAllocation mem; bool gpu; } VcEnt;
static VcEnt vc_tab[VC_TAB];
static uint32_t vc_pend[VC_TAB];  // entries the pending submission draws from (vc_flush brings them up to date)
static int vc_npend;
static uint32_t *vc_page_gen;  // per heap page: the generation of its last CPU write seen (vc_gen when observed)
static uint8_t *vc_page_gpu;   // per heap page: written by the GPU
static uint32_t vc_gen = 1, vc_epoch = 1;  // (epoch: bumped when pages turn GPU-written: entries check again)
static uint64_t vc_bytes;
#define VC_DEAD 1024
static struct { VkBuffer b; VmaAllocation m; uint64_t seq; } vc_dead[VC_DEAD];
static int vc_ndead;
static int vc_on = -1;
// (profiler: draws served / read in place, bytes refreshed, write tracking queries, written pages seen, query time)
uint64_t prof_vc_hits, prof_vc_bypass, prof_vc_copied, prof_vc_queries, prof_vc_scan_pages, prof_vc_scan_ns;

static void vc_free_dead(bool all) {
    uint64_t done = vk_completed_seq();
    int k = 0;
    for (int i = 0; i < vc_ndead; i++) {
        if (!all && vc_dead[i].seq > done) { vc_dead[k++] = vc_dead[i]; continue; }
        vmaDestroyBuffer(g_vk.vma, vc_dead[i].b, vc_dead[i].m);
    }
    vc_ndead = k;
}

static bool vc_drop(VcEnt *e) {  // (freed once the submissions that may read it are done)
    if (vc_ndead == VC_DEAD) { vk_wait_seq(vk_pending_seq() - 1); vc_free_dead(false); }
    if (vc_ndead == VC_DEAD) return false;  // (all read by the pending submission: keep it)
    vc_dead[vc_ndead].b = e->buf; vc_dead[vc_ndead].m = e->mem; vc_dead[vc_ndead++].seq = e->used_seq;
    vc_bytes -= e->hi - e->lo;
    memset(e, 0, sizeof *e);
    return true;
}

static int vc_lru(uint64_t pend) {  // (the least recently used entry the pending submission doesn't read; -1: none)
    int lru = -1;
    for (int i = 0; i < VC_TAB; i++)
        if (vc_tab[i].buf && vc_tab[i].used_seq < pend && (lru < 0 || vc_tab[i].used_seq < vc_tab[lru].used_seq)) lru = i;
    return lru;
}

static void vc_sizes(void) {  // (once: the budget for this card)
    const VkPhysicalDeviceMemoryProperties *mp;
    vmaGetMemoryProperties(g_vk.vma, &mp);
    uint64_t big = 0;
    for (uint32_t i = 0; i < mp->memoryHeapCount; i++)
        if (mp->memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT && mp->memoryHeaps[i].size > big)
            big = mp->memoryHeaps[i].size, vc_heap = i;
    vc_budget = big / 4 < VC_BUDGET_MAX ? big / 4 : VC_BUDGET_MAX;
    vc_discrete = g_vk.props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;
    LOG("[vk] vertex cache: up to %llu MB of video memory%s\n", (unsigned long long)(vc_budget >> 20),
        vc_discrete ? ", while an eighth of its budget is free" : "");
}

// Entries not drawn from for age submissions go, up to bytes of them.
static void vc_give_back(uint64_t bytes, uint64_t age, uint64_t pend) {
    for (int i = 0; i < VC_TAB && bytes; i++) {
        VcEnt *e = &vc_tab[i];
        if (!e->buf || e->used_seq + age > pend) continue;
        uint64_t n = e->hi - e->lo;
        if (!vc_drop(e)) return;
        bytes -= n < bytes ? n : bytes;
    }
}

// Room for size more bytes: the video memory in use leaves an eighth of the budget free after it. In use: the driver's
// count where it gives one, less what is free inside the allocator's own blocks (up to 2 GB after a change of world, and
// where the next buffers go). Looked at once a submission, with what is added until the next one taken off.
// v0.2.3 asked for every draw, counted that free space as used, wanted a quarter free, and without it dropped the least
// recently used entry, a search of the whole table: that emptied the cache and took 20 to 40 ms of every frame on the
// render thread until the memory in use fell again (issues #205, #209). Short of memory now, the entries of rooms left
// behind go (not drawn from for ~2 s) and the ones in use stay; only with less than a sixteenth free do those go too, a
// little at a time.
#define VC_OLD 240  // (submissions: two a frame)
static uint64_t vc_room_seq, vc_room_left, vc_room_no;  // (_no: bytes refused since the last look)
static bool vc_room(uint64_t size) {
    if (!vc_discrete) return true;
    uint64_t pend = vk_pending_seq();
    if (vc_room_seq != pend) {
        vc_room_seq = pend;
        VmaBudget h[VK_MAX_MEMORY_HEAPS];
        vmaGetHeapBudgets(g_vk.vma, h);
        const VmaBudget *b = &h[vc_heap];
        uint64_t in_blocks = b->statistics.blockBytes - b->statistics.allocationBytes, all = b->budget, most = all - all / 8;
        uint64_t used = b->usage > in_blocks ? b->usage - in_blocks : 0;
        vc_room_left = used < most ? most - used : 0;
        static uint64_t next;  // (a look through the table every 16 submissions at most)
        bool low = used > all - all / 16;
        if (pend >= next && (low || vc_room_no > vc_room_left)) {
            next = pend + 16;
            if (vc_ndead) vc_free_dead(false);
            if (vc_room_no > vc_room_left) vc_give_back(vc_room_no - vc_room_left, VC_OLD, pend);
            if (low) vc_give_back(32ull << 20, 1, pend);
        }
        vc_room_no = 0;
    }
    if (size > vc_room_left) { vc_room_no += size; return false; }
    vc_room_left -= size;
    return true;
}

// No room for a texture (textures.c): everything the pending submission doesn't read goes, and the GPU is waited
// for so the memory is free when this returns. Its bytes in MB.
uint64_t vk_vcache_trim(void) {
    uint64_t was = vc_bytes, pend = vk_pending_seq();
    for (int i = 0; i < VC_TAB; i++)
        if (vc_tab[i].buf && vc_tab[i].used_seq < pend && !vc_drop(&vc_tab[i])) break;
    if (pend > 1) vk_wait_seq(pend - 1);
    vc_free_dead(false);
    return (was - vc_bytes) >> 20;
}
uint64_t vk_vcache_bytes(void) { return vc_bytes; }

// The page tables (vc_page_gen / vc_page_gpu) exist whenever the OS gives write tracking: the vertex cache and the
// texture upload checks (vk_pages_changed) share them. Each write tracking query resets the OS bits, so every query
// stamps the pages it saw written with a new generation, and each user compares against the generation it last saw.
static int pt_state = -1;  // 1: tracking, 0: none
static bool pt_init(void) {
    if (pt_state >= 0) return pt_state;
    uint64_t pg = VC_PAGE, one;
    int n = plat_written_pages(HEAP_BASE, VC_PAGE, &one, 1, &pg);  // (is there write tracking?)
    pt_state = n >= 0 && pg == VC_PAGE;
    if (!pt_state) { LOG("[vk] no page write tracking (%d, page %llu)\n", n, (unsigned long long)pg); return false; }
    vc_page_gen = calloc(HEAP_MAX / VC_PAGE, sizeof *vc_page_gen);
    vc_page_gpu = calloc(HEAP_MAX / VC_PAGE, 1);
    vc_page_gen[0] = ++vc_gen;  // (the probe took page 0's tracking)
    return true;
}

bool vk_write_tracking(void) { return pt_init(); }  // (textures.c: sparse textures without it)

// Texture upload checks (textures.c): may guest memory [addr, addr + size) have changed since generation `since`?
// 0: no CPU write since, 1: written, -1: unknown (no tracking, outside the heap, or pages the GPU writes).
// *now: the generation to pass next time.
int vk_pages_changed(uint64_t addr, uint64_t size, uint32_t since, uint32_t *now) {
    if (!size || addr < HEAP_BASE || addr - HEAP_BASE + size > HEAP_MAX || !pt_init()) return -1;
    uint64_t lo = (addr - HEAP_BASE) & ~(VC_PAGE - 1), hi = (addr - HEAP_BASE + size + VC_PAGE - 1) & ~(VC_PAGE - 1);
    static uint64_t pages[4096];
    uint64_t pg = VC_PAGE;
    int n = plat_written_pages(HEAP_BASE + lo, hi - lo, pages, 4096, &pg);
    if (n < 0) return -1;
    uint32_t g = ++vc_gen;
    if (n >= 4096) for (uint64_t p = lo / VC_PAGE; p < hi / VC_PAGE; p++) vc_page_gen[p] = g;
    else for (int k = 0; k < n; k++) vc_page_gen[(pages[k] - HEAP_BASE) / VC_PAGE] = g;
    *now = g;
    int changed = 0;
    for (uint64_t p = lo / VC_PAGE; p < hi / VC_PAGE; p++) {
        if (vc_page_gpu[p]) return -1;
        if (vc_page_gen[p] > since) changed = 1;
    }
    return changed;
}

// ---- the heap mirrored: where it can't be imported (the OpenGL renderer; a Vulkan driver without
// VK_EXT_external_memory_host or dma-bufs), gmem_buf is device-local memory over the window instead of the heap itself.
// Shaders' global memory, vertex / index data read in place and transform feedback all use it as they would the heap.
// Kept current at each submission (gmem_mirror_sync): the pages the CPU wrote since - the OS's write tracking, whose
// generations the vertex cache and the texture checks share (vc_page_gen) - are copied in ahead of the work. GPU writes
// the CPU reads go back to the heap once their submission is done (gmem_mirror_writeback: transform feedback counts,
// compute results); the triangles transform feedback writes stay in the mirror (only the GPU reads them). Without write
// tracking (macOS, Linux without dma-bufs) there's no mirror: shader reads of the heap return zero, as before.
static uint32_t *mirror_gen;  // per heap page: the vc_page_gen it was copied at (0: not since the window was made)

// (obuf: the window it replaces - a mirror too - over [obase, obase + osize); none: VK_NULL_HANDLE)
static bool gmem_mirror_make(uint64_t base, uint64_t size, VkBuffer *pbuf, VmaAllocation *palloc, VkBuffer obuf, uint64_t obase,
                             uint64_t osize) {
    if (!pt_init()) return false;
    VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = size, .usage = GMEM_USAGE};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    if (vmaCreateBuffer(g_vk.vma, &bi, &ai, pbuf, palloc, NULL) != VK_SUCCESS) {
        LOG("[vk] no memory for a %llu MB mirror of the guest heap\n", (unsigned long long)(size >> 20));
        return false;
    }
    if (!mirror_gen) mirror_gen = calloc(HEAP_MAX / VC_PAGE, sizeof *mirror_gen);
    // zero (as untouched heap pages are), then the old window's contents - what the GPU wrote there too - and every
    // other page the CPU has written comes from the heap at the submission
    VkCommandBuffer cb = vk_upload_cmd();
    vkCmdFillBuffer(cb, *pbuf, 0, VK_WHOLE_SIZE, 0);
    uint64_t olo = obuf ? obase : 0, ohi = obuf ? obase + osize : 0;
    if (olo < base) olo = base;
    if (ohi > base + size) ohi = base + size;
    if (ohi > olo) {
        vk_full_barrier(cb);
        VkBufferCopy cp = {olo - obase, olo - base, ohi - olo};
        vkCmdCopyBuffer(cb, obuf, *pbuf, 1, &cp);
    }
    vk_full_barrier(cb);
    for (uint64_t p = base / VC_PAGE; p < (base + size) / VC_PAGE; p++)
        if (p * VC_PAGE < olo || p * VC_PAGE >= ohi) mirror_gen[p] = 0;
    return true;
}

// At submission (vk_submit_extra, before the upload buffer closes): the window's pages the CPU wrote since they were
// last copied, into the mirror ahead of the submission's work. Only the game's memory pools - all the GPU may read, in
// NVN - are kept: one write tracking query over their span, then the runs of pages newer than their copy, through
// staging spans of at most 16 MB.
uint64_t prof_mirror_bytes, prof_mirror_ns, prof_mirror_query_ns;  // (stats: bytes copied in, time spent, of it querying)
void gmem_mirror_sync(void) {
    // (a submission that doesn't use it - the window image's - leaves it for the next one: the CPU's writes wait there)
    if (!gmem_mirror || !gmem_buf || !gmem_touched) return;
    gmem_touched = false;
    uint64_t t0 = SDL_GetTicksNS();
    uint64_t plo = atomic_load(&pool_lo), phi = atomic_load(&pool_hi);
    if (plo < gmem_reach()) plo = gmem_reach();
    if (phi > gmem_base + gmem_size) phi = gmem_base + gmem_size;
    if (phi <= plo) return;  // (no pools yet)
    uint64_t lo = plo / VC_PAGE, hi = (phi + VC_PAGE - 1) / VC_PAGE;
    static uint64_t *pages;
    static int cap;
    if (cap < (int)(hi - lo)) { cap = (int)(hi - lo); pages = realloc(pages, (size_t)cap * sizeof *pages); }
    uint32_t g = ++vc_gen;
    uint64_t pg = VC_PAGE;
    int n = plat_written_pages(HEAP_BASE + lo * VC_PAGE, (hi - lo) * VC_PAGE, pages, cap, &pg);
    prof_mirror_query_ns += SDL_GetTicksNS() - t0;
    if (n < 0 || n >= cap) for (uint64_t p = lo; p < hi; p++) vc_page_gen[p] = g;  // (unknown: all of it)
    else for (int k = 0; k < n; k++) vc_page_gen[(pages[k] - HEAP_BASE) / VC_PAGE] = g;
#define MIRROR_SPAN (16ull << 20)
    static struct { uint64_t p, n; } *run;  // the runs of pages to copy (at most MIRROR_SPAN each)
    static int run_cap;
    int nrun = 0;
    uint64_t total = 0;
    for (uint64_t p = lo; p < hi;) {
        if (vc_page_gen[p] <= mirror_gen[p]) { p++; continue; }
        uint64_t q = p;
        while (q < hi && vc_page_gen[q] > mirror_gen[q] && (q - p + 1) * VC_PAGE <= MIRROR_SPAN && (q == p || !gmem_edge(q * VC_PAGE)))
            mirror_gen[q++] = g;  // (a run stays within one window)
        if (nrun == run_cap) { run_cap = run_cap ? run_cap * 2 : 1024; run = realloc(run, (size_t)run_cap * sizeof *run); }
        run[nrun].p = p, run[nrun++].n = q - p;
        total += (q - p) * VC_PAGE;
        p = q;
    }
    VkCommandBuffer cb = nrun ? vk_upload_cmd() : VK_NULL_HANDLE;
    VkBufferCopy cp[256];
    int nc = 0;
    VkSpan span = {0};
    uint64_t used = 0, cap_left = 0;
    VkBuffer to = gmem_buf;  // (the window the copies gathered go to)
    for (int i = 0; i < nrun; i++) {
        uint64_t len = run[i].n * VC_PAGE, base = gmem_base;
        VkBuffer wb = gmem_buf;
        if (!gmem_find(run[i].p * VC_PAGE, len, &wb, &base)) continue;
        if (nc && (nc == 256 || wb != to)) { vkCmdCopyBuffer(cb, span.buf, to, (uint32_t)nc, cp); nc = 0; }  // (the span goes on)
        to = wb;
        if (len > cap_left) {  // (this span full: its copies, then the next one)
            if (nc) vkCmdCopyBuffer(cb, span.buf, to, (uint32_t)nc, cp);
            uint64_t want = total < MIRROR_SPAN ? total : MIRROR_SPAN;
            span = vk_transient(want, 256);
            used = 0, nc = 0, cap_left = want;
        }
        memcpy((uint8_t *)span.ptr + used, (const void *)(uintptr_t)(HEAP_BASE + run[i].p * VC_PAGE), len);
        cp[nc++] = (VkBufferCopy){span.off + used, run[i].p * VC_PAGE - base, len};
        used += len, cap_left -= len, total -= len;
        prof_mirror_bytes += len;
    }
#undef MIRROR_SPAN
    if (nc) vkCmdCopyBuffer(cb, span.buf, to, (uint32_t)nc, cp);
    prof_mirror_ns += SDL_GetTicksNS() - t0;
}

// A GPU write into the mirror [off, off + size) (heap offsets) the CPU will read: copied back to the heap once the
// submission is done (rb_q), from src at src_off - where the write came from - after the commands recorded so far.
static void rb_to_guest(VkCommandBuffer cb, VkBuffer src, uint64_t src_off, uint64_t dst, uint64_t size);
static void gmem_mirror_writeback(VkCommandBuffer cb, VkBuffer src, uint64_t src_off, uint64_t off, uint64_t size) {
    if (gmem_mirror) rb_to_guest(cb, src, src_off, HEAP_BASE + off, size);
}

// Heap pages [lo, hi) (offsets) written by the GPU: never cached from now on.
static void vc_mark_gpu(uint64_t lo, uint64_t hi) {
    if (!pt_init()) return;
    for (uint64_t p = lo / VC_PAGE; p < (hi + VC_PAGE - 1) / VC_PAGE && p < HEAP_MAX / VC_PAGE; p++) vc_page_gpu[p] = 1;
    vc_epoch++;
}

// A storing shader (stage 0 / 1 / 5) may write any of its bound storage buffers.
static void vc_mark_sbufs(int stage) {
    for (int i = 0; i < 16; i++) {
        uint64_t a = st.sbuf[stage][i].addr, sz = st.sbuf[stage][i].size;
        if (a >= HEAP_BASE && sz && a - HEAP_BASE < HEAP_MAX) vc_mark_gpu(a - HEAP_BASE, a - HEAP_BASE + sz);
    }
}

// ---- transform feedback (nvnCommandBufferBegin / EndTransformFeedback): Samus' shadow and the others drawn as decals
// (NRenderDecal::CShadowDecalManager, EShadowDecalMode 0 / 1) take the triangles they fall on from the world's meshes
// streamed out through a geometry shader that keeps those facing the light (v0..v3, 44 bytes a vertex), count them
// (counters 13 / 14: primitives made / written) and build the decal from them. Not done, the counts read 0 and every
// such shadow was missing (a player's report, 2026-11-13: none under Samus as she lands on the frigate). Here the geometry
// shader's variant with ShaderKey.xfb writes each triangle into the bound buffer through the heap (gmem_), a slot at a
// time from XfbCount (xfb_cnt: made, written, bytes), the words XfbMap gives - the layout from the geometry shader's
// control section: its outputs (generic 0x20 + i) at +0xdc, their component counts at +0x4dc, how many at +0x6e8, the
// stride at +0x6dc. A counter report copies the count into the game's report on the GPU. Buffer 0 only; no
// DrawTransformFeedback; nothing captured without geometry shaders (gs_emul: the vertex shader runs them).
// (test) LARECOMP_NO_XFB=1: off.
static struct { uint64_t addr, size; } xfb_buf[4];
static bool xfb_active, xfb_counted;  // (counted: a capture began - counter reports 13 / 14 take its counts)
static uint32_t xfb_cur[4 + XFB_WORDS];  // (the draw's layout, xfb_layout: XfbMap when its set is written)
static VkBuffer xfb_cnt;
static VmaAllocation xfb_cnt_mem;

// The draw's capture layout: hdr (base word in gmem_, words a vertex, primitives that fit) and the word map. False: no
// capture (no geometry shader, a layout not understood, the buffer outside the heap window).
static bool xfb_layout(const NvnProgram *np, uint32_t out[4 + XFB_WORDS]) {
    static int off = -1;
    if (off < 0) {  // (the geometry shader stores: vertexPipelineStoresAndAtomics, enabled where the device has it)
        VkPhysicalDeviceFeatures f;
        vkGetPhysicalDeviceFeatures(g_vk.phys, &f);
        off = getenv("LARECOMP_NO_XFB") != NULL || !f.vertexPipelineStoresAndAtomics;
        if (!f.vertexPipelineStoresAndAtomics) LOG("[xfb] no stores from geometry shaders on this device: not captured\n");
    }
    if (off || !g_vk.geometry || !(np->stage_mask & 4) || !np->stages[2].control || !gmem_buf) return false;
    const uint8_t *ctl = np->stages[2].control;
    uint32_t n = *(const uint32_t *)(ctl + 0x6e8), stride = *(const uint32_t *)(ctl + 0x6dc);
    uint64_t a = xfb_buf[0].addr, sz = xfb_buf[0].size;
    static int nlog;
    if (!n || n > 32 || !stride || stride % 4 || stride / 4 > XFB_WORDS) {
        if (nlog++ < 3) LOG("[xfb] geometry shader %llx: layout not understood (%u outputs, stride %u): not captured\n",
                            (unsigned long long)np->stages[2].code_addr, n, stride);
        return false;
    }
    VkBuffer wb;
    uint64_t base;
    if (a < HEAP_BASE || !gmem_find(a - HEAP_BASE, sz, &wb, &base) || (a & 3)) {
        if (nlog++ < 3) LOG("[xfb] buffer %llx+%llx outside the heap window: not captured\n", (unsigned long long)a,
                            (unsigned long long)sz);
        return false;
    }
    uint32_t k = 0, words = stride / 4;
    for (uint32_t j = 0; j < n; j++) {
        uint32_t attr = ctl[0xdc + j], comps = ctl[0x4dc + j];
        if (comps < 1 || comps > 4 || k + comps > words) {
            if (nlog++ < 3) LOG("[xfb] geometry shader %llx: output %u (attribute %#x, %u components) past the stride %u\n",
                                (unsigned long long)np->stages[2].code_addr, j, attr, comps, stride);
            return false;
        }
        for (uint32_t cc = 0; cc < comps; cc++) out[4 + k++] = attr << 2 | cc;
    }
    while (k < XFB_WORDS) out[4 + k++] = 0xFFFFFFFFu;
    out[0] = (uint32_t)((a - HEAP_BASE - (gmem_nwin() > 1 || gmem_nshared ? 0 : gmem_base)) / 4);  // (several windows: gm_st takes the heap's words)
    out[1] = words;
    out[2] = (uint32_t)(sz / (3ull * stride));
    out[3] = 0;
    return true;
}

static VkDescriptorBufferInfo xfb_cnt_info(void) {
    if (!xfb_cnt) {
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = 256,
                                 .usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT |
                                          VK_BUFFER_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateBuffer(g_vk.vma, &bi, &ai, &xfb_cnt, &xfb_cnt_mem, NULL));
    }
    return (VkDescriptorBufferInfo){xfb_cnt, 0, 16};
}

// CMD_XFB_BEGIN (not a resume): the counts from zero; the buffer's pages GPU-written from now on (the vertex cache)
static void xfb_begin(bool resume) {
    xfb_active = true;
    if (resume) return;
    xfb_cnt_info();
    vk_end_pass();
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    vkCmdFillBuffer(cb, xfb_cnt, 0, 16, 0);
    vk_full_barrier(cb);
    xfb_counted = true;
    uint64_t a = xfb_buf[0].addr;
    if (a >= HEAP_BASE && a - HEAP_BASE < HEAP_MAX && xfb_buf[0].size)
        vc_mark_gpu(a - HEAP_BASE, a - HEAP_BASE + xfb_buf[0].size);
}

// A counter report of type 13 (primitives made) or 14 (written): the capture's count into the report's low word (the
// caller wrote it 0), on the GPU after the draws. False: no capture to count.
static bool xfb_report(uint32_t type, uint64_t *out) {
    uint64_t a = (uint64_t)(uintptr_t)out;
    VkBuffer wb;
    uint64_t base;
    if (!xfb_counted || !xfb_cnt || a < HEAP_BASE || !gmem_find(a - HEAP_BASE, 8, &wb, &base)) return false;
    vk_end_pass();
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    VkBufferCopy cp = {type == 13 ? 0 : 4, a - HEAP_BASE - base, 4};
    gmem_touched = true;
    vkCmdCopyBuffer(cb, xfb_cnt, wb, 1, &cp);
    vk_full_barrier(cb);
    gmem_mirror_writeback(cb, xfb_cnt, cp.srcOffset, a - HEAP_BASE, 4);  // (the CPU reads the count)
    return true;
}

static bool vcache_lookup(uint64_t addr, uint64_t size, VkBuffer *buf, VkDeviceSize *off) {
    if (vc_on < 0) {
        const char *e = getenv("LARECOMP_VK_VCACHE");
        vc_on = !e || atoi(e) != 0;
        if (vc_on && !pt_init()) {
            LOG("[vk] vertex cache off: no page write tracking\n");
            vc_on = 0;
        }
        if (vc_on) vc_sizes();
    }
    if (!vc_on || gmem_untracked || gmem_mirror || !gmem_buf || size > VC_MAX_RANGE) return false;  // (a mirror: read in place)
    uint64_t lo = (addr - HEAP_BASE) & ~(VC_PAGE - 1), hi = (addr - HEAP_BASE + size + VC_PAGE - 1) & ~(VC_PAGE - 1);
    VkBuffer wb;
    uint64_t base;
    if (!gmem_find(lo, hi - lo, &wb, &base)) return false;  // (windows only grow: still inside at vc_flush)
    uint64_t pend = vk_pending_seq();
    uint64_t h = (lo * 0x9E3779B97F4A7C15ull) ^ (hi * 0xC2B2AE3D27D4EB4Full);
    uint32_t slot = (uint32_t)(h ^ (h >> 32)) & (VC_TAB - 1), free_slot = ~0u, old_slot = ~0u;
    VcEnt *e = NULL;
    for (int probe = 0; probe < 16; probe++, slot = (slot + 1) & (VC_TAB - 1)) {
        VcEnt *c = &vc_tab[slot];
        if (c->buf && c->lo == lo && c->hi == hi) { e = c; break; }
        if (!c->buf && free_slot == ~0u) free_slot = slot;
        if (c->buf && c->used_seq < pend && (old_slot == ~0u || c->used_seq < vc_tab[old_slot].used_seq)) old_slot = slot;
    }
    if (!e) {  // a new range: its own device-local buffer (gen 0: copied whole at the submission)
        if (vc_npend == VC_TAB) return false;
        if (vc_ndead) vc_free_dead(false);
        if (free_slot == ~0u) {
            if (old_slot == ~0u || !vc_drop(&vc_tab[old_slot])) return false;
            free_slot = old_slot;
        }
        while (vc_bytes + (hi - lo) > vc_budget) {  // over budget: the least recently used entry goes
            int lru = vc_lru(pend);
            if (lru < 0 || !vc_drop(&vc_tab[lru])) return false;
        }
        if (!vc_room(hi - lo)) return false;  // (video memory short: read in place)
        e = &vc_tab[free_slot];
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = hi - lo,
                                 .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT};
        // (video memory only: a copy in system memory of what's in system memory already is no use)
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE, .requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
                                      .flags = vc_discrete ? VMA_ALLOCATION_CREATE_WITHIN_BUDGET_BIT : 0};
        if (vmaCreateBuffer(g_vk.vma, &bi, &ai, &e->buf, &e->mem, NULL) != VK_SUCCESS) {
            memset(e, 0, sizeof *e);
            vc_room_left = 0;  // (nor for the next ones, this submission)
            return false;
        }
        e->lo = lo; e->hi = hi;
        vc_bytes += hi - lo;
    }
    if (e->epoch != vc_epoch) {  // (pages turned GPU-written since: is this range one of them?)
        e->gpu = false;
        for (uint64_t p = lo / VC_PAGE; p < hi / VC_PAGE && !e->gpu; p++) e->gpu = vc_page_gpu[p];
        e->epoch = vc_epoch;
    }
    if (e->gpu) { prof_vc_bypass++; return false; }
    if (e->used_seq != pend) {  // first use in this submission: brought up to date by vc_flush before it runs
        e->used_seq = pend;
        vc_pend[vc_npend++] = (uint32_t)(e - vc_tab);
    }
    prof_vc_hits++;
    *buf = e->buf;
    *off = addr - HEAP_BASE - lo;
    return true;
}

static int vc_pend_cmp(const void *a, const void *b) {
    uint64_t x = vc_tab[*(const uint32_t *)a].lo, y = vc_tab[*(const uint32_t *)b].lo;
    return x < y ? -1 : x > y;
}

// At submission (vk_submit_extra, before the upload buffer closes): the pages the CPU wrote in the ranges this
// submission draws from - one write tracking query per run of nearby ranges (a query costs about as much as scanning
// ~64 pages: ranges closer than that share one) - and their copies into the cache, ahead of the draws.
void vc_flush(void) {
    if (!vc_npend) return;
    qsort(vc_pend, (size_t)vc_npend, sizeof vc_pend[0], vc_pend_cmp);
    uint32_t g = ++vc_gen;
    static uint64_t pages[4096];
    uint64_t t0 = SDL_GetTicksNS();
    for (int i = 0; i < vc_npend;) {
        uint64_t lo = vc_tab[vc_pend[i]].lo, hi = vc_tab[vc_pend[i]].hi;
        int j = i + 1;
        for (; j < vc_npend && vc_tab[vc_pend[j]].lo <= hi + 64 * VC_PAGE; j++)
            if (vc_tab[vc_pend[j]].hi > hi) hi = vc_tab[vc_pend[j]].hi;
        uint64_t pg = VC_PAGE;
        int n = plat_written_pages(HEAP_BASE + lo, hi - lo, pages, 4096, &pg);
        prof_vc_queries++;
        if (n < 0 || n >= 4096) for (uint64_t p = lo / VC_PAGE; p < hi / VC_PAGE; p++) vc_page_gen[p] = g;  // (all)
        else for (int k = 0; k < n; k++) vc_page_gen[(pages[k] - HEAP_BASE) / VC_PAGE] = g;
        if (n > 0) prof_vc_scan_pages += (uint64_t)n;
        i = j;
    }
    prof_vc_scan_ns += SDL_GetTicksNS() - t0;
    VkCommandBuffer cb = vk_upload_cmd();
    for (int i = 0; i < vc_npend; i++) {
        VcEnt *e = &vc_tab[vc_pend[i]];
        VkBufferCopy cp[64];
        int nc = 0;
        VkBuffer wb;
        uint64_t base;
        if (!gmem_find(e->lo, e->hi - e->lo, &wb, &base)) continue;
        for (uint64_t p = e->lo / VC_PAGE; p < e->hi / VC_PAGE; p++) {
            if (e->gen && vc_page_gen[p] <= e->gen) continue;
            uint64_t o = p * VC_PAGE;
            if (nc && cp[nc - 1].srcOffset + cp[nc - 1].size == o - base) { cp[nc - 1].size += VC_PAGE; continue; }
            if (nc == 64) { nc = 1; cp[0] = (VkBufferCopy){e->lo - base, 0, e->hi - e->lo}; break; }  // (scattered: the whole range)
            cp[nc++] = (VkBufferCopy){o - base, o - e->lo, VC_PAGE};
        }
        if (nc) {
            vkCmdCopyBuffer(cb, wb, e->buf, (uint32_t)nc, cp);
            for (int k = 0; k < nc; k++) prof_vc_copied += cp[k].size;
        }
        e->gen = g;
    }
    vc_npend = 0;
}

// Vertex / index data from the imported guest heap: the
// device-local cache above, else read in place - no per-draw copy, no index scan for the copy size. The game fences its
// CPU writes as on the Switch. Falls back to copies outside the heap or without the import; LARECOMP_VK_COPY_VERTICES=1
// forces copies.
static bool guest_direct(uint64_t addr, uint64_t size, VkBuffer *buf, VkDeviceSize *off) {
    static int copy = -1;
    if (copy < 0) copy = getenv("LARECOMP_VK_COPY_VERTICES") != NULL;
    if (copy || addr < HEAP_BASE) return false;
    VkBuffer wb;
    uint64_t base;
    if (!gmem_find(addr - HEAP_BASE, size, &wb, &base)) {  // (the window made / grown: a new pool's data)
        gmem_info();
        if (!gmem_find(addr - HEAP_BASE, size, &wb, &base)) return false;
    }
    if (vcache_lookup(addr, size, buf, off)) return true;
    gmem_touched = true;
    *buf = wb;
    *off = addr - HEAP_BASE - base;
    return true;
}

static int g_cs_n;  // (compute program table below)

// In-place reboot (device.c backend_reset; GPU idle): drop what is keyed by guest addresses - programs by code
// address (the old Prog / Pipe objects are leaked, so pipeline keys holding their pointers can't collide), compute
// programs, shared copies - and the heap import: its pages are replaced (re-imported on first use).
void vk_exec_reset(void) {
    rb_complete(~0ull);
    memset(prog_tab, 0, sizeof prog_tab);
    memset(prog_code, 0, sizeof prog_code);
    prog_n = 0;
    memset(pipe_tab, 0, sizeof pipe_tab);
    pipe_n = 0;
    for (int i = 0; atomic_load(&pre_published) && i < pre_n; i++) pre_all[i]->adopted = false;  // (kept: by content)
    g_cs_n = 0;
    gcopy_gen++;
    if (!gmem_nshared) {  // (vk_heap_share: the heap stays what it is)
        gmem_release();
        gmem_free_dead(true);
        gmem_base = gmem_size = gmem_tried_lo = gmem_tried_hi = 0;
    }
    atomic_store(&pool_lo, UINT64_MAX), atomic_store(&pool_hi, 0);  // (guest threads stopped: the next boot's pools)
    gmem_untracked = gmem_nshared > 0;
    for (int i = 0; i < VC_TAB; i++)  // (the vertex cache: copies of the old pages)
        if (vc_tab[i].buf) vmaDestroyBuffer(g_vk.vma, vc_tab[i].buf, vc_tab[i].mem);
    memset(vc_tab, 0, sizeof vc_tab);
    vc_npend = 0;
    vc_free_dead(true);
    vc_bytes = 0;
    if (vc_page_gpu) memset(vc_page_gpu, 0, HEAP_MAX / VC_PAGE);
    vc_epoch++;
    st_defaults();
}

// A shader texture's descriptor (elem: an element of a bindless texture array, ShaderTexture.count > 1 - its handle
// bindless_stride further on per element)
static void texture_info_elem(int stage, const ShaderTexture *st_, uint32_t elem, VkDescriptorImageInfo *out, float sc[2],
                              uint32_t wh[2]) {
    uint64_t h = elem ? bindless_handle(stage, st_->bindless_cbuf, st_->bindless_offset + elem * st_->bindless_stride)
                      : shader_tex_handle(stage, st_);
    VkImageView view = VK_NULL_HANDLE;
    VkSampler smp = VK_NULL_HANDLE;
    uint32_t tic = h & 0xFFFFF, tsc = (uint32_t)(h >> 20) & 0xFFF;
    sc[0] = sc[1] = 1;
    wh[0] = wh[1] = 0;
    if (h && st.tpool && tic < (uint32_t)st.tpool->count) {
        NvnTexEntry *e = &((NvnTexEntry *)st.tpool->entries)[tic];
        if (e->tex) {
            // Per-frame memo: ~2400 lookups per overworld frame recomputed the view (format / range math, cache
            // probe). The first lookup of a frame still runs vk_view (upload check); a view that may have been
            // destroyed (eviction, image re-created) bumps vk_view_gen. LARECOMP_VK_NO_TEX_MEMO=1 disables.
            extern uint32_t vk_view_gen;
            extern uint64_t vk_frame_counter(void);
            static int nomemo = -1;
            if (nomemo < 0) nomemo = getenv("LARECOMP_VK_NO_TEX_MEMO") != NULL;
            static struct { NvnTexture *tex; uint64_t vh, frame; uint32_t gen; uint8_t type, has_view; VkImageView view; } memo[1024];
            uint64_t vh = e->has_view ? hash_words(0, &e->view, sizeof e->view) : 0, frame = vk_frame_counter();
            uint32_t ms = (uint32_t)((((uintptr_t)e->tex >> 4) ^ vh ^ (uint64_t)st_->type * 0x9E3779B97F4A7C15ull) & 1023);
            if (!nomemo && memo[ms].tex == e->tex && memo[ms].vh == vh && memo[ms].frame == frame && memo[ms].gen == vk_view_gen &&
                memo[ms].type == st_->type && memo[ms].has_view == e->has_view) {
                view = memo[ms].view;
            } else {
                view = vk_view(naliases ? alias_read(e->tex) : e->tex, &e->view, e->has_view, false, st_->type);
                memo[ms].tex = e->tex; memo[ms].vh = vh; memo[ms].frame = frame; memo[ms].gen = vk_view_gen;
                memo[ms].type = (uint8_t)st_->type; memo[ms].has_view = e->has_view; memo[ms].view = view;
            }
            renderer_texture_scale(e->tex, &sc[0], &sc[1]);
            {   // a texture mod's image: its size over the game's, for texel lookups (texmods.c)
                TexBackend *tb = (TexBackend *)e->tex->backend;
                if (tb && tb->mod) sc[0] *= tb->mod_sx, sc[1] *= tb->mod_sy;
            }
            wh[0] = e->tex->width; wh[1] = e->tex->height;
            for (int k = 0; k < nfeedback; k++)
                if (e->tex == feedback_tex[k] && (st_->type == TEXTYPE_2D || st_->type == TEXTYPE_2D_ARRAY)) {
                    view = feedback_view[k];
                    if (feedback_small[k]) sc[0] = sc[1] = 1;
                    if (st_->type == TEXTYPE_2D_ARRAY) view = vk_dummy_view(TEXTYPE_2D_ARRAY);  // (2D snapshot as array: rare)
                }
        }
    }
    if (h && st.spool && tsc < (uint32_t)st.spool->count) smp = vk_sampler(&((NvnSamplerDesc *)st.spool->entries)[tsc]);
    if (!view) view = vk_dummy_view(st_->type);
    if (!smp) smp = vk_default_sampler(true);
    *out = (VkDescriptorImageInfo){smp, view, VK_IMAGE_LAYOUT_GENERAL};
}

static void texture_info(int stage, ShaderInfo *si, int i, VkDescriptorImageInfo *out, float sc[2], uint32_t wh[2]) {
    texture_info_elem(stage, &si->tex[i], 0, out, sc, wh);
}

// A storage image (SUST): its handle from the image bindings or (bindless) from a constant buffer word; the handle's
// low 20 bits index the texture pool, as for textures. Written by the GPU from now on (no uploads over it).
static VkImageView image_view(int stage, const ShaderTexture *im) {
    uint64_t h = 0;
    if (im->bindless) {
        h = bindless_handle(stage, im->bindless_cbuf, im->bindless_offset);
    } else {
        int slot = ((int)im->handle_offset - 0x20) / 8;
        if (slot >= 0 && slot < 8) h = st.img[stage][slot];
    }
    uint32_t tic = h & 0xFFFFF;
    if (g_debug_frame && (!h || !st.tpool || tic >= (uint32_t)st.tpool->count || !((NvnTexEntry *)st.tpool->entries)[tic].tex))
        LOG("[draw]   image (stage %d) not found: bindless %d cbuf %d off %#x slot %d handle %llx pool %p | cbuf %llx size %llu"
            " | images %llx %llx\n", stage, im->bindless, im->bindless_cbuf, im->bindless_offset, ((int)im->handle_offset - 0x20) / 8,
            (unsigned long long)h, (void *)st.tpool, (unsigned long long)(im->bindless_cbuf >= 3 ? st.ubuf[stage][im->bindless_cbuf - 3].addr : 0),
            (unsigned long long)(im->bindless_cbuf >= 3 ? st.ubuf[stage][im->bindless_cbuf - 3].size : 0), (unsigned long long)st.img[stage][0],
            (unsigned long long)st.img[stage][1]);
    if (!h || !st.tpool || tic >= (uint32_t)st.tpool->count) return VK_NULL_HANDLE;
    NvnTexEntry *e = &((NvnTexEntry *)st.tpool->entries)[tic];
    if (!e->tex) return VK_NULL_HANDLE;
    if (g_debug_frame)
        LOG("[draw]   image (stage %d): %p %ux%ux%u f%#x target %u addr %llx type %d\n", stage, (void *)e->tex, e->tex->width,
            e->tex->height, e->tex->depth, e->tex->format, e->tex->target, (unsigned long long)e->tex->addr, im->type);
    renderer_mark_gpu_owned(e->tex);
    return vk_view(e->tex, &e->view, e->has_view, true, im->type);
}

// Writes the descriptor set of one stage. gx..gz: compute group counts (driver constants).
// pre_ii: texture descriptors already resolved by the caller (draw: fragment textures, needed earlier for the
// viewport decision), or NULL.
static float g_mirror_w;  // mirror mode's composite: its render target width (rscale[65].x; 0 otherwise)

static VkDescriptorSet stage_set(Prog *p, VkDescriptorSetLayout layout, uint32_t set, int stage, ShaderInfo *si, const float *rscale_row0,
                                 uint32_t gx, uint32_t gy, uint32_t gz, const VkDescriptorImageInfo *pre_ii) {
    VkDescriptorSet ds = vk_alloc_set(layout);
    VkWriteDescriptorSet w[MAX_BIND];
    VkDescriptorBufferInfo bi[MAX_BIND];
    VkDescriptorImageInfo ii[MAX_BIND];
    VkDescriptorImageInfo arr[4 * TEX_ARRAY_MAX];  // (bindless texture arrays' elements)
    uint32_t narr = 0;
    int n = 0;
    int sg = stage == 1 ? 1 : 0;
    float rs[66][4] = {{1, 1, 0, 0}};  // ([65]: mirror mode)
    if (rscale_row0) memcpy(rs[0], rscale_row0, 16);
    rs[65][0] = g_mirror_w;
    // (the patched tonemapper: hdr.c hdr_patch_tonemap)
    rs[64][1] = vk_hdr_scene_gain(), rs[64][2] = vk_hdr_shoulder(), rs[64][3] = vk_hdr_wide();
    VkDescriptorBufferInfo heap = {0};  // (the heap's windows made / grown before any of their bindings is written)
    for (int i = 0; i < p->nbinds; i++)
        if (p->binds[i].set == set && p->binds[i].type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER && p->binds[i].binding == GMEM_BUFFER_INDEX)
            heap = gmem_info();
    for (int i = 0; i < p->nbinds; i++) {
        VkBindingInfo *b = &p->binds[i];
        if (b->set != set) continue;
        w[n] = (VkWriteDescriptorSet){.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = ds, .dstBinding = b->binding,
                                      .descriptorCount = 1, .descriptorType = b->type};
        if (b->type == VK_DESCRIPTOR_TYPE_STORAGE_IMAGE && b->binding >= IMAGE_BINDING) {
            int ii_ = (int)b->binding - IMAGE_BINDING;
            if (g_debug_frame) LOG("[draw]   storage binding %u set %u (stage %d): shader images %d\n", b->binding, set, stage, si->nimg);
            VkImageView v = ii_ < si->nimg ? image_view(stage, &si->img[ii_]) : VK_NULL_HANDLE;
            if (!v) continue;  // (no image found: the binding stays unwritten)
            ii[n] = (VkDescriptorImageInfo){VK_NULL_HANDLE, v, VK_IMAGE_LAYOUT_GENERAL};
            w[n].pImageInfo = &ii[n];
        } else if (b->type == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER && b->binding >= 32) {
            int ti = (int)b->binding - 32;
            float sc[2]; uint32_t wh[2];
            if (ti < si->ntex && pre_ii && ti < 64) { ii[n] = pre_ii[ti]; sc[0] = tex_sc[sg][ti][0]; sc[1] = tex_sc[sg][ti][1]; wh[0] = tex_wh[sg][ti][0]; wh[1] = tex_wh[sg][ti][1]; }
            else if (ti < si->ntex) texture_info(stage, si, ti, &ii[n], sc, wh);
            else { ii[n] = (VkDescriptorImageInfo){vk_default_sampler(true), vk_dummy_view(TEXTYPE_2D), VK_IMAGE_LAYOUT_GENERAL}; sc[0] = sc[1] = 1; wh[0] = wh[1] = 0; }
            if (ti < 64) {
                tex_sc[sg][ti][0] = sc[0]; tex_sc[sg][ti][1] = sc[1];
                tex_wh[sg][ti][0] = wh[0]; tex_wh[sg][ti][1] = wh[1];
            }
            w[n].pImageInfo = &ii[n];
            if (b->count > 1 && ti < si->ntex && si->tex[ti].count == b->count && b->count <= TEX_ARRAY_MAX &&
                narr + b->count <= sizeof arr / sizeof *arr) {  // (a bindless texture array: element 0 above, the rest)
                VkDescriptorImageInfo *a = &arr[narr];
                narr += b->count;
                a[0] = ii[n];
                for (uint32_t k = 1; k < b->count; k++) texture_info_elem(stage, &si->tex[ti], k, &a[k], sc, wh);
                w[n].pImageInfo = a;
                w[n].descriptorCount = b->count;
            } else if (b->count > 1) {
                continue;  // (not the translator's array: left unwritten)
            }
        } else if (b->type == VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER && b->binding < 17) {
            bi[n] = cbuf_info(stage, si, (int)b->binding, gx, gy, gz);
            w[n].pBufferInfo = &bi[n];
        } else if (b->type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) {
            bi[n] = b->binding == GFAST_BUFFER_INDEX ? gfast_info() : b->binding == XFB_BUFFER_INDEX ? xfb_cnt_info()
                    : b->binding >= GMEM_LOW_INDEX ? gmem_low_info((int)b->binding - GMEM_LOW_INDEX) : heap;
            w[n].pBufferInfo = &bi[n];
        } else {
            continue;  // rscale: written below, once the textures (and their scales) are known
        }
        n++;
    }
    for (int i = 0; i < p->nbinds; i++) {
        VkBindingInfo *b = &p->binds[i];
        if (b->set != set || b->type != VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER ||
            (b->binding != 18 && b->binding != GMAP_BUFFER_INDEX && b->binding != GBASE_BUFFER_INDEX &&
             b->binding != XFB_MAP_INDEX)) continue;
        w[n] = (VkWriteDescriptorSet){.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = ds, .dstBinding = b->binding,
                                      .descriptorCount = 1, .descriptorType = b->type};
        if (b->binding == GMAP_BUFFER_INDEX) {  // (compute) this dispatch's fast-copy table: gfast_prepare
            bi[n] = ubo_span(vk_transient_copy(gmap_tab, sizeof gmap_tab, 256), sizeof gmap_tab);
        } else if (b->binding == GBASE_BUFFER_INDEX) {  // the heap window binding 17 holds (gmem_info, above): where, how big
            uint32_t gb[GMEM_WINDOWS_MAX][4] = {{(uint32_t)gmem_base, gmem_buf ? (uint32_t)gmem_size : 0, 0, 0}};
            if (gmem_nwin() > 1) {  // (several: each one's start and size in words)
                gb[0][0] = (uint32_t)(gmem_base >> 2), gb[0][1] = gmem_buf ? (uint32_t)(gmem_size >> 2) : 0;
                for (int k = 1; k < gmem_nwin(); k++)
                    gb[k][0] = (uint32_t)(gmem_low[k - 1].base >> 2),
                    gb[k][1] = gmem_low[k - 1].buf ? (uint32_t)(gmem_low[k - 1].size >> 2) : 0;
            }
            if (gmem_nshared)  // (words, and where the shaders read them)
                for (int k = 0; k < gmem_nshared; k++) {
                    if (!k) gb[0][0] = (uint32_t)(gmem_base >> 2), gb[0][1] = (uint32_t)(gmem_size >> 2);
                    gb[k][2] = (uint32_t)gmem_addr[k], gb[k][3] = (uint32_t)(gmem_addr[k] >> 32);
                }
            size_t gbs = sizeof gb[0] * (size_t)gmem_nwin();
            bi[n] = ubo_span(vk_transient_copy(gb, gbs, 256), gbs);
        } else if (b->binding == XFB_MAP_INDEX) {  // (transform feedback) the capture's layout: xfb_layout
            bi[n] = ubo_span(vk_transient_copy(xfb_cur, sizeof xfb_cur, 256), sizeof xfb_cur);
        } else {
            for (int t = 0; t < si->ntex && t < 64; t++) { rs[1 + t][0] = tex_sc[sg][t][0]; rs[1 + t][1] = tex_sc[sg][t][1]; }
            bi[n] = ubo_span(copy_dedupe(sg ? DEDUPE_RSCALE_F : DEDUPE_RSCALE_V, rs, sizeof rs, 256), sizeof rs);
        }
        w[n].pBufferInfo = &bi[n];
        n++;
    }
    if (n) vkUpdateDescriptorSets(g_vk.dev, (uint32_t)n, w, 0, NULL);
    return ds;
}

// ================================================================== compute
typedef struct { Prog p; ShaderInfo *si; VkPipeline pipe; uint32_t local[3]; } CsProg;

static void build_compute(void *arg) {
    CsProg *cp = arg;
    size_t n = 0;
    uint32_t *spv = vk_glsl_to_spirv(cp->si->msl, STAGE_COMPUTE, "cs", &n);
    if (!spv) { atomic_store(&cp->p.state, 2); return; }
    cp->p.nbinds = vk_reflect(spv, n, cp->p.binds, MAX_BIND);
    VkShaderModule m = vk_module(spv, n);
    free(spv);
    cp->p.layout = make_layout(&cp->p, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0);
    VkSpecializationMapEntry me[3] = {{0, 0, 4}, {1, 4, 4}, {2, 8, 4}};
    VkSpecializationInfo spec = {3, me, 12, cp->local};
    VkComputePipelineCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
                                      .stage = {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                                                .stage = VK_SHADER_STAGE_COMPUTE_BIT, .module = m, .pName = "main",
                                                .pSpecializationInfo = &spec},
                                      .layout = cp->p.layout};
    VkResult r = vkCreateComputePipelines(g_vk.dev, g_vk.pcache, 1, &ci, NULL, &cp->pipe);
    atomic_fetch_add(&stat_compiles, 1);
    atomic_store(&cp->p.state, r == VK_SUCCESS ? 1 : 2);
    if (r != VK_SUCCESS) LOG("[compute] pipeline failed: %d\n", r);
}

// compute programs by their code's address and contents (as get_program's: issue #26); full, the oldest goes
static struct CsEnt { uint64_t addr, hash; CsProg *cp; } g_cs_tab[256];
static int g_cs_next;  // (full: the entry replaced next)

static CsProg *compute_program(NvnProgram *np) {
    NvnShaderStage *ss = &np->stages[5];
    if (!ss->code_addr) return NULL;
    struct CsEnt *tab = g_cs_tab;
    int n = g_cs_n;
    for (int i = 0; i < n; i++) if (tab[i].addr == ss->code_addr && tab[i].hash == ss->code_hash) return tab[i].cp;
    CsProg *cp = calloc(1, sizeof *cp);
    int e = n < 256 ? n : g_cs_next++ % 256;  // (a replaced one stays alive: dispatches recorded may use it)
    tab[e].addr = ss->code_addr, tab[e].hash = ss->code_hash, tab[e].cp = cp;
    if (n < 256) g_cs_n = n + 1;
    maxwell_gmem_base = HEAP_BASE;
    maxwell_gmem_size = HEAP_MAX;
    maxwell_gmem_window = gmem_windowed();
    maxwell_gmem_windows = gmem_nwin();
    maxwell_gmem_address = gmem_nshared > 0, maxwell_no_int64 = g_vk.no_int64, maxwell_flat_stacks = g_vk.flat_stacks;
    ShaderKey k = {0};
    k.glsl = 1;
    pthread_mutex_lock(&translate_lock);
    cp->si = maxwell_translate((const uint8_t *)(uintptr_t)ss->code_addr, ss->const_offset ? ss->const_offset : 0x10000, STAGE_COMPUTE, &k);
    pthread_mutex_unlock(&translate_lock);
    cp->p.vi = cp->si;
    if (!cp->si->msl) {
        LOG("[compute] translate failed: %s (code %llx)\n", cp->si->error, (unsigned long long)ss->code_addr);
        atomic_store(&cp->p.state, 2);
        return cp;
    }
    for (int i = 0; i < 3; i++) {
        cp->local[i] = ss->control ? *(const uint32_t *)(ss->control + 0x748 + 4 * i) : 1;
        if (!cp->local[i]) cp->local[i] = 1;
    }
    save_glsl(cp->si->msl, ss->code_addr, "cs");
    run_job(build_compute, cp);
    return cp;
}

static void dispatch_compute(uint32_t gx, uint32_t gy, uint32_t gz) {
    snap_reason = "compute"; snapshots_invalidate(NULL);
    if (!st.program || !gx || !gy || !gz) return;
    CsProg *cp = compute_program(st.program);
    if (!cp || atomic_load(&cp->p.state) != 1) SKIP(SKIP_CS);
    if (sv.second && !cp->si->nimg) return;  // (the right eye: what it writes to memory is there, and simulations go on once)
    {   // LARECOMP_SKIP_CS=<code address hex> (debug): skip that compute shader's dispatches, to see what it does
        static uint64_t skip = ~0ull;
        if (skip == ~0ull) { const char *e = getenv("LARECOMP_SKIP_CS"); skip = e ? strtoull(e, NULL, 16) : 0; }
        if (skip && st.program->stages[5].code_addr == skip) SKIP(SKIP_LIST);
    }
    if (cp->si->uses_gmem && getenv("LARECOMP_LOG_CS_SBUF")) {  // (debug) the storage buffers bound to gmem dispatches
        static uint64_t seen_cs[16];
        static int seen_n[16];
        int k = 0;
        while (k < 15 && seen_cs[k] && seen_cs[k] != st.program->stages[5].code_addr) k++;
        seen_cs[k] = st.program->stages[5].code_addr;
        if (seen_n[k]++ < 24) {
            LOG("[cs] %llx %ux%ux%u:", (unsigned long long)st.program->stages[5].code_addr, gx, gy, gz);
            for (int i = 0; i < 16; i++)
                if (st.sbuf[5][i].addr) LOG(" sb%d %llx+%llx", i, (unsigned long long)st.sbuf[5][i].addr, (unsigned long long)st.sbuf[5][i].size);
            LOG("\n");
        }
    }
    vk_end_pass();
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    gp_mark(cb, "dispatch %ux%ux%u (local %ux%ux%u) cs %llx gmem %d", gx, gy, gz, cp->local[0], cp->local[1], cp->local[2],
            (unsigned long long)st.program->stages[5].code_addr, cp->si->uses_gmem);
    dl_note("dispatch %ux%ux%u cs %llx gmem %d", gx, gy, gz, (unsigned long long)st.program->stages[5].code_addr, cp->si->uses_gmem);
    nfeedback = 0;
    if (ct_on()) {
        LOG("[ct] dispatch cs %llx %ux%ux%u | tex", (unsigned long long)st.program->stages[5].code_addr, gx, gy, gz);
        for (int i = 0; i < cp->si->ntex; i++) {
            NvnTexture *t = shader_texture_object(5, &cp->si->tex[i]);
            if (t) LOG(" %s%p/%#x", cp->si->tex[i].is_image ? "I:" : "", (void *)t, t->format);
        }
        LOG("\n");
    }
    if (cp->si->uses_gmem_map) gfast_prepare(cb);
    VkDescriptorSet ds = stage_set(&cp->p, cp->p.set_layout[0], 0, 5, cp->si, NULL, gx, gy, gz, NULL);
    vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_COMPUTE, cp->pipe);
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_COMPUTE, cp->p.layout, 0, 1, &ds, 0, NULL);
    vkCmdDispatch(cb, gx, gy, gz);
    if (cp->si->uses_gmem_map && cp->si->uses_gmem_store) gfast_finish(cb);
    if (cp->si->uses_gmem_store) vc_mark_sbufs(5);
    stat_dispatches++;
}

// ================================================================== draws
static void debug_draw(Prog *pr, CmdRec *r, bool indexed);

// Quads / fans / polygons as a 32-bit triangle index list.
static uint32_t *expand_indices(uint32_t mode, uint32_t count, const void *indices, int itype, uint32_t first, uint32_t *out_count) {
    uint32_t tris = mode == 7 ? count / 4 * 2 : count >= 3 ? count - 2 : 0;
    uint32_t *out = malloc(tris * 3 * 4 + 4);
    uint32_t n = 0;
#define IDX(i) (indices ? (itype == 0 ? ((const uint8_t *)indices)[i] : itype == 1 ? ((const uint16_t *)indices)[i] : ((const uint32_t *)indices)[i]) : first + (i))
    if (mode == 7) {
        for (uint32_t q = 0; q + 3 < count; q += 4) {
            out[n++] = IDX(q); out[n++] = IDX(q + 1); out[n++] = IDX(q + 2);
            out[n++] = IDX(q); out[n++] = IDX(q + 2); out[n++] = IDX(q + 3);
        }
    } else {
        for (uint32_t i = 1; i + 1 < count; i++) { out[n++] = IDX(0); out[n++] = IDX(i); out[n++] = IDX(i + 1); }
    }
#undef IDX
    *out_count = n;
    return out;
}

static bool topology(uint32_t mode, VkPrimitiveTopology *t, uint8_t *cls) {
    switch (mode) {
    case 0: *t = VK_PRIMITIVE_TOPOLOGY_POINT_LIST; *cls = 0; return true;
    case 1: *t = VK_PRIMITIVE_TOPOLOGY_LINE_LIST; *cls = 1; return true;
    case 3: *t = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP; *cls = 1; return true;
    case 4: *t = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST; *cls = 2; return true;
    case 5: *t = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP; *cls = 2; return true;
    default: *t = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST; *cls = 2; return false;
    }
}

// The pause screens - the map, the pause menu (inventory, log book, options) - fill a wider window, stretched sideways,
// instead of sitting in its 16:9 middle (runtime/hle/game.c game_gui_screen: 2, 3). Also while they fade in and out
// (a quarter second, the HUD fading the other way): the screen doesn't jump between boxed and stretched, and the HUD's
// side pieces stretched stay near the sides, where they were in play (hud_side). Video tab "Pause screen": Stretched
// (the default was this until issue #132: at 32:9 everything twice as wide; now Middle 16:9 is).
static bool pause_screen_up(void) {  // (the map or the pause menu, or one fading in or out)
    extern void game_gui_screen(int *now, int *before);
    int now, before;
    game_gui_screen(&now, &before);
    return now == 2 || now == 3 || ((before == 2 || before == 3) && now == 1);
}

static bool pause_fill(void) {
    static int env = -2;  // (test) LARECOMP_PAUSE=fill|middle: instead of the setting
    if (env == -2) env = !getenv("LARECOMP_PAUSE") ? -1 : !strcmp(getenv("LARECOMP_PAUSE"), "middle") ? PAUSE_MIDDLE : PAUSE_FILL;
    return (env >= 0 ? env : g_settings.pause) == PAUSE_FILL && pause_screen_up();
}
bool renderer_pause_fill(void) { return pause_fill(); }  // (device.c vk_menu_rect)

// Draws into a presented image when the window's shape (wider or taller) differs from the game's: composites fill the
// window, UI goes in a centered 16:9 box (true: boxed). Composites: draws reading the scene (a scaled texture the
// target's size), full-screen fades (black / white fills), and plain fills in a frame that composited. Called after
// begin_pass (pass_sx / pass_sy), once per draw (wide_frame).
// UI layers (TexBackend.ui_layer): full-size targets the HUD lays over itself through a mesh of its own - the
// minimap is drawn into one at a small viewport, and a mesh around its spot (at its 16:9 place) brings it onto the
// HUD. The layer's own draws come out stretched across the wider layer; boxing the mesh that brings it in squeezes it
// back into the 16:9 middle, in place and in shape (unboxed it sat at the window's far right, stretched). A
// full-screen quad reading a same-size target is the scene's composite instead (left alone), and a presented target
// is never a layer (a mesh reading the scene - a distortion effect - would have boxed it). So is a mesh from one side of
// the screen to the other (spans_screen): the X-ray visor's picture is the scene copied into a target of its own, drawn
// back over the window as 84 triangles from edge to edge (with a 1120x630 depth image of its own) - taken for a layer,
// the X-ray view sat in the 16:9 middle and the scene without it showed at the sides.
static bool spans_screen(Prog *pr, CmdRec *r, bool indexed);
static bool ui_boxed(Prog *pr, CmdRec *r, bool indexed) {
    if (!(fabsf(pass_sx - pass_sy) > 0.01f * pass_sy && st.rt.ncolor && st.rt.color[0] &&
          renderer_texture_presented(st.rt.color[0])))
        return false;
    if (pause_fill()) return false;
    {   // (test) LARECOMP_FILL_FSHASH=<hash>,...: these draws fill the window, as the scene does
        static uint64_t fill[16];
        static int nfill = -1;
        if (nfill < 0) {
            nfill = 0;
            for (const char *p = getenv("LARECOMP_FILL_FSHASH"); p && *p && nfill < 16;) {
                fill[nfill++] = strtoull(p, (char **)&p, 16);
                while (*p == ',') p++;
            }
        }
        for (int i = 0; i < nfill; i++) if (g_cur_fs_hash == fill[i]) return false;
    }
    // Drawn through the game's own (widened) camera, not the HUD's 16:9 one: the scan visor's lens and its dimmed ring
    // are models in front of the camera with its projection in the vertex shader's first constant buffer. Boxed, they
    // came out half as wide at 32:9 (an oval lens); they fill the window as the scene does. Told apart by that
    // projection's shape: |m11 / m00| is the widened aspect (the HUD's camera: 16:9).
    // Not the HUD's own draws, in its depth ranges (up to 5/1024; the visor's models and the world are past it, to
    // 40/1024 and 1): its pieces on the helmet's curve are turned sideways, and swaying as Samus turns their shape went
    // through the widened aspect - the hand icon at the bottom right filled the window for those frames, out past the
    // 16:9 HUD to the window's corner (issue #128: 2.4112 at 21:9's 2.3889).
    if (((pr->vi->cbuf_mask >> 3) & 1) && st.depth_range[0][1] > 5.1f / 1024) {
        Range u = st.ubuf[0][0];
        if (u.addr && u.size >= 64) {
            const float *m = (const float *)(uintptr_t)u.addr;
            float want = (16.0f / 9.0f) * (pass_sx / pass_sy);
            if (g_debug_frame)
                LOG("[draw]   camera test: |[5]/[0]| %g, widened %g\n", m[0] != 0 ? fabsf(m[5] / m[0]) : 0.0f, want);
            if (m[0] != 0 && fabsf(fabsf(m[5] / m[0]) / want - 1) < 0.01f) return false;
        }
    }
    const NvnTexture *rt = st.rt.color[0];
    int ntex = pr->fi->ntex < 64 ? pr->fi->ntex : 64;
    bool reads_scene = false, tex0_scaled = false;
    for (int i = 0; i < ntex; i++) {
        NvnTexture *t = shader_texture_object(1, &pr->fi->tex[i]);
        float sx = 1, sy = 1;
        if (t) renderer_texture_scale(t, &sx, &sy);
        bool scaled = sx != 1 || sy != 1;
        if (i == 0) tex0_scaled = scaled;
        if (scaled && t->width == rt->width && t->height == rt->height) {
            TexBackend *tb = (TexBackend *)t->backend;
            if (tb && !tb->ui_layer && !tb->presented && r->x[2] > 6) {
                if (!spans_screen(pr, r, indexed)) {
                    tb->ui_layer = true;
                    LOG("[wide] %ux%u target @%llx is a UI layer (a %llu-vertex mesh lays it over the HUD): boxed\n",
                        t->width, t->height, (unsigned long long)t->addr, (unsigned long long)r->x[2]);
                } else {
                    static uint64_t said;  // (the last one logged)
                    if (said != t->addr)
                        LOG("[wide] %ux%u target @%llx drawn across the screen (a %llu-vertex mesh): fills the window\n",
                            t->width, t->height, (unsigned long long)t->addr, (unsigned long long)r->x[2]);
                    said = t->addr;
                }
            }
            if (!tb || !tb->ui_layer) reads_scene = true;
        }
    }
    bool fullscreen_quad = r->x[2] <= 6 && st.viewport[0][0] == 0 && st.viewport[0][1] == 0 &&
                           st.viewport[0][2] >= rt->width && st.viewport[0][3] >= rt->height;
    bool fullscreen_fill = ntex == 0 && fullscreen_quad;
    if (fullscreen_quad && !reads_scene && ntex == 1 && tex0_scaled) reads_scene = true;
    static uint64_t wide_frame = ~0ull;
    if (reads_scene) wide_frame = renderer_present_count();
    bool fade_fill = false;
    if (fullscreen_fill && st.ubuf[1][0].addr && st.ubuf[1][0].size >= 12) {
        const float *c = (const float *)(uintptr_t)st.ubuf[1][0].addr;
        bool black = c[0] < 0.01f && c[1] < 0.01f && c[2] < 0.01f, white = c[0] > 0.99f && c[1] > 0.99f && c[2] > 0.99f;
        fade_fill = black || white;
    }
    bool composite = reads_scene || fade_fill || (fullscreen_fill && wide_frame == renderer_present_count());
    if (!composite) wide_frame = ~0ull;
    // (test) LARECOMP_LOG_WIDE=1: full-screen draws boxed (the first few of each shader); =<from>:<to>: every boxed
    // draw of those frames too
    static int log_wide = -1;
    static long lw_from, lw_to;
    if (log_wide < 0) {
        const char *e = getenv("LARECOMP_LOG_WIDE");
        log_wide = e != NULL;
        if (e && sscanf(e, "%ld:%ld", &lw_from, &lw_to) != 2) lw_from = lw_to = -1;
    }
    long fr = (long)renderer_present_count();
    bool lw_all = log_wide && fr >= lw_from && fr <= lw_to;
    if (log_wide && !composite && (fullscreen_quad || lw_all)) {
        static uint64_t seen[256];
        static uint8_t times[256];
        int k = 0;
        while (k < 256 && seen[k] && seen[k] != g_cur_fs_hash) k++;
        if (lw_all || (k < 256 && (!seen[k] || times[k] < 3))) {
            if (k < 256) seen[k] = g_cur_fs_hash, times[k]++;
            LOG("[wide] frame %llu boxed %s: fs %016llx, %llu vertices, vp %.0f %.0f %.0f %.0f, %d textures:",
                (unsigned long long)renderer_present_count(), fullscreen_quad ? "full-screen draw" : "draw",
                (unsigned long long)g_cur_fs_hash, (unsigned long long)r->x[2], st.viewport[0][0], st.viewport[0][1],
                st.viewport[0][2], st.viewport[0][3], ntex);
            for (int i = 0; i < ntex; i++) {
                NvnTexture *t = shader_texture_object(1, &pr->fi->tex[i]);
                float sx = 1, sy = 1;
                if (t) renderer_texture_scale(t, &sx, &sy);
                if (t) LOG(" %ux%u f%#x%s", t->width, t->height, t->format, sx != 1 || sy != 1 ? " scaled" : "");
                else LOG(" none");
            }
            LOG(" | target %ux%u\n", rt->width, rt->height);
        }
    }
    return !composite;
}

// Overlays that frame the whole 16:9 screen, by fragment shader hash (the draw path's): their outer edge goes to a
// wider window's edges (draw_). LARECOMP_EDGE_FSHASH=<hash>,... adds some (finding more); LARECOMP_NO_EDGE_STRETCH=1:
// none.
// Also every small boxed draw (up to 24 vertices) over the whole viewport: the game's screen-wide effects are quads
// or a few of them - camera filter fades and flashes (CGameCameraFilter: the intro's fades to white, the frigate's
// explosion), visor steam, the visor powering on, the map screen's backdrop (22 vertices) - and so are UI images; the
// stretch moves only the vertices on the box's sides, so an effect that covers the 16:9 screen covers the window and
// anything narrower stays where it is. (Every boxed draw: HUD pieces drawn up to the box's side smear out to the
// window's as the visor powers on.) LARECOMP_EDGE_QUADS=<vertices>: up to that many instead (0: none).
static bool edge_quad(CmdRec *r) {
    static long most = -1;
    if (most < 0) most = getenv("LARECOMP_NO_EDGE_STRETCH") ? 0 : getenv("LARECOMP_EDGE_QUADS") ? atol(getenv("LARECOMP_EDGE_QUADS")) : 24;
    return r->x[2] <= (uint64_t)most;
}

// A draw showing a movie - the title screen's Tallon IV, the pre-rendered clips. The game gets runtime/hle/movie.c's
// frames as NV12 and draws them from its two planes (luma R8, chroma RG8 at half its size; fs 80551d65b3d83e83 on the
// title screen), or has them decoded into a texture of its own (TexBackend.movie). Its quad covers the 16:9 screen
// like the effects above, but stretched to the window's sides a 16:9 picture came out 1.3 times too wide at 21:9,
// twice at 32:9 (a player's report, 2026-11-07: "pre-rendered clips stretch out to full screen"): it stays boxed, its
// shape kept, the sides black.
static bool shows_movie(Prog *pr) {
    int ntex = pr->fi->ntex < 64 ? pr->fi->ntex : 64;
    NvnTexture *luma = NULL, *chroma = NULL;
    for (int i = 0; i < ntex; i++) {
        NvnTexture *t = shader_texture_object(1, &pr->fi->tex[i]);
        if (!t) continue;
        if (t->backend && ((TexBackend *)t->backend)->movie) return true;
        if (t->format == 0x1 && t->width >= 256) luma = t;     // (R8)
        else if (t->format == 0xd) chroma = t;                 // (RG8)
    }
    return luma && chroma && chroma->width * 2 == luma->width && chroma->height * 2 == luma->height;
}

static bool edge_overlay(uint64_t fs_hash) {
    static const uint64_t known[] = {
        0xc8eaf61ff0b2c969ull,  // scan visor: the dimmed ring around the lens (a 178-vertex strip; ui_boxed: drawn over
                                // the window now, through the game camera - this if that test misses)
        0x405a073135796880ull,  // pause screens: the dimmed backdrop behind the inventory / log book / options
        0xc4028b01cf7837acull,  // the visor powering on: scan lines over the screen (a full-screen quad, or bands of them)
        0xfc3e1305857ffb85ull,  // the visor powering on as Samus leaves the morph ball: scan lines over the scene, 300
                                // bands across the screen (1800 vertices, no texture; boxed by its viewport, they ended
                                // at the 16:9 box's sides)
    };
    static uint64_t extra[16];
    static int nextra = -1, off = -1;
    if (nextra < 0) {
        nextra = 0;
        off = getenv("LARECOMP_NO_EDGE_STRETCH") != NULL;
        for (const char *p = getenv("LARECOMP_EDGE_FSHASH"); p && *p && nextra < 16;) {
            extra[nextra++] = strtoull(p, (char **)&p, 16);
            while (*p == ',') p++;
        }
    }
    if (off) return false;
    for (size_t i = 0; i < sizeof known / sizeof *known; i++) if (fs_hash == known[i]) return true;
    for (int i = 0; i < nextra; i++) if (fs_hash == extra[i]) return true;
    return false;
}

// Films on the visor's glass that cover the 16:9 screen with a mesh of their own, by fragment shader hash: the whole
// draw is stretched sideways to the window's width (draw_ hud_k), wherever the HUD goes - the glass is the whole
// window. The steam that fogs the visor (CScriptSteamMP1, the canyon past the landing site's waterfalls: a 144-vertex
// grid with two 512x512 textures) stopped at the 16:9 box's sides, the scene clear beside it (a player's report,
// 2026-11-13). Too many vertices for edge_quad, and its inner vertices would have stayed put under the edge stretch.
// The water running down the visor as Samus comes out of water (c32708bcac6d14f7: a 144-vertex grid too, with a
// 512x512 texture and a half-size copy of the scene that it refracts) stayed in the box as well: at 21:9 the scene
// beside it clear and sharp, a hard edge down each of the box's sides, and a ghost of the arm cannon where the scene's
// copy, squeezed into the box, showed through (a playtest, 2026-12-02).
static bool visor_film(uint64_t fs_hash) {
    return fs_hash == 0x8ae494b9cc474760ull || fs_hash == 0xc32708bcac6d14f7ull;
}

// The visor's glass: draws between the scene and the HUD, depth range 5/1024 .. 10/1024 (the helmet's frame 0 ..
// 0.625/1024, the HUD's pieces up to 5/1024) - Samus' face reflected in it (CSamusFaceReflectionMP1, lit by an
// explosion close by: a missile at a wall), the steam (visor_film). Not HUD pieces: no side placement, no helmet-frame
// stretch, no edge stretch by shader (edge_overlay: those are the frame's; a small quad still gets it - a fade over the
// whole glass). The face is several draws of one model - two of them with the helmet frame's shader, taken for the
// frame (helmet_frame: 2304 / 504 vertices) and stretched 1.34 times at 21:9 while the rest stayed in the box: a
// torn face, a jagged seam down its middle (a player's report, 2026-11-13). Now all in the box, as at 16:9.
static bool on_glass(void) {
    return st.depth_range[0][0] > 4.9f / 1024 && st.depth_range[0][1] < 10.1f / 1024;
}

// The helmet's frame in play (draw_ hud_k): a 3D model through the HUD's camera, drawn with the pause backdrop's
// fragment shader (edge_overlay), the screen's width (7314 vertices: by count, not run through hud_side - 0.24 ms a
// frame - as the backdrop is a few quads)
static bool helmet_frame(CmdRec *r) {
    return g_cur_fs_hash == 0x405a073135796880ull && r->x[2] > 100;
}

// ... and its outline: a 519-vertex mesh 1.29 times a 16:9 screen's width, drawn with the HUD's shader (a652ef9f...,
// as the inventory's own frame is). In play hud_side finds it as a draw wider than the box; on the pause screens it is
// found by this (issue #132's pause screens in the middle)
static bool helmet_outline(CmdRec *r) {
    return g_cur_fs_hash == 0xa652ef9f7cd771dbull && r->x[2] == 519;
}

// ... and its shape that the world pass draws black first, into the scene's image
static bool helmet_shape(CmdRec *r) {
    return g_cur_fs_hash == 0xd969b68a223c66aeull && r->x[2] == 7314;
}

// ... and the lights on it: additive quads over the bar across the top and the curves at the bottom, the lamps and their
// glow, with the scan lines' shader (edge_overlay). (A full-screen quad of scan lines counts as one: spread, its corners
// go to the window's just the same.)
static bool helmet_light(CmdRec *r) {
    return g_cur_fs_hash == 0xc4028b01cf7837acull && r->x[2] <= 30;
}

// Sideways (a wider window), the lights stretch with the helmet's frame (draw_ hud_k) - they stayed in the box, beside
// the lamps they light (v0.2.2 and before). Not a quad over the whole screen: that's the scan lines, to the window's edges.
static bool helmet_lamps(Prog *pr, CmdRec *r, bool indexed) {
    return helmet_light(r) && !spans_screen(pr, r, indexed);
}

// The scan lines of the visor powering on (edge_overlay), in a window taller than 16:9: stretched to its height like the
// films. They are bands across the screen: the edge stretch drew only the outermost ones out to its top and bottom.
static bool scan_lines(CmdRec *r) {
    return g_cur_fs_hash == 0xfc3e1305857ffb85ull || (g_cur_fs_hash == 0xc4028b01cf7837acull && !helmet_light(r));
}

static float half_float(uint16_t h) {
    uint32_t s = (uint32_t)(h & 0x8000) << 16, e = (h >> 10) & 0x1F, m = h & 0x3FF, u;
    if (e == 0) { float d = m * 5.9604644775390625e-8f; return s ? -d : d; }
    u = e == 31 ? s | 0x7F800000u | (m << 13) : s | ((e + 112) << 23) | (m << 13);
    float f;
    memcpy(&f, &u, 4);
    return f;
}

// Generic attribute i of vertex v, instance n (instance-rate streams: base_inst + n / divisor) as the pipeline reads
// it; unbound: (0, 0, 0, 1). False for a format not read here, or past the stream's end.
static bool cpu_attr(int i, uint32_t v, uint32_t base_inst, uint32_t n_inst, float out[4]) {
    out[0] = out[1] = out[2] = 0, out[3] = 1;
    uint32_t a = i < st.nattrib ? st.attrib[i] : 0;
    uint32_t fmt = a & 0xFF, stream = (a >> 8) & 0x1F, off = a >> 13;
    if (i >= st.nattrib || fmt == 0 || stream >= 16) return true;
    uint32_t stride = (int)stream < st.nstream ? st.stream[stream][0] : 0;
    uint32_t div = stride && (int)stream < st.nstream ? st.stream[stream][1] : 0;
    int n, size;  // components, bytes each (4: float, 2: half, 1: unorm8)
    switch (fmt) {
    case 0x0A: case 0x16: case 0x22: case 0x2E: n = fmt == 0x0A ? 1 : fmt == 0x16 ? 2 : fmt == 0x22 ? 3 : 4, size = 4; break;
    case 0x05: case 0x11: case 0x1D: case 0x29: n = fmt == 0x05 ? 1 : fmt == 0x11 ? 2 : fmt == 0x1D ? 3 : 4, size = 2; break;
    case 0x01: case 0x0D: case 0x19: case 0x25: n = fmt == 0x01 ? 1 : fmt == 0x0D ? 2 : fmt == 0x19 ? 3 : 4, size = 1; break;
    default: return false;
    }
    Range vb = st.vbuf[stream];
    uint64_t o = (uint64_t)(div ? base_inst + n_inst / div : v) * stride + off;
    if (!vb.addr || o + (uint64_t)n * size > vb.size) return false;
    const uint8_t *p = (const uint8_t *)(uintptr_t)(vb.addr + o);
    for (int c = 0; c < n; c++) {
        if (size == 4) memcpy(&out[c], p + 4 * c, 4);
        else if (size == 2) { uint16_t h; memcpy(&h, p + 2 * c, 2); out[c] = half_float(h); }
        else out[c] = p[c] / 255.0f;
    }
    return true;
}

// A draw's vertices run through its vertex shader on the CPU (maxwell_vsim): where they land across the target, in
// NDC (boxed: across the 16:9 box). For simple vertex shaders only - a matrix times the position, as the HUD's are.
typedef struct {
    Prog *pr;
    const uint8_t *cb[18];
    uint32_t cbsz[18], attrs, base_inst, inst;
    bool inst_step1;    // every instance-rate stream it reads steps once per instance (instances can be drawn apart)
    int32_t base_vertex;
    const uint8_t *ib;  // (NULL: not indexed - vertex first + i)
    uint32_t itype, first, restart;
    float ys;           // 0: positions across (NDC x); else down the target's rows (NDC y times this)
} CpuVs;

static bool cpu_vs_init(CpuVs *c, Prog *pr, CmdRec *r, bool indexed) {
    if (pr->has_gs || pr->gs_emul) return false;  // (the vertex shader's position isn't the final one)
    if (!pr->vsim_state) {
        pr->vsim = maxwell_vsim_build((const uint8_t *)(uintptr_t)pr->code[0], pr->cmax[0]);
        pr->vsim_state = pr->vsim ? 1 : 2;
    }
    if (!pr->vsim) return false;
    memset(c, 0, sizeof *c);
    c->pr = pr;
    uint32_t cm = maxwell_vsim_cbufs(pr->vsim);
    for (int k = 0; k < 18; k++) {
        if (!((cm >> k) & 1)) continue;
        if (k == 1) {  // (compiler constants after the code)
            NvnShaderStage *ss = &st.program->stages[0];
            c->cb[1] = (const uint8_t *)(uintptr_t)(ss->code_addr + ss->const_offset);
            c->cbsz[1] = ss->const_size > pr->vi->cbuf_size[1] ? ss->const_size : pr->vi->cbuf_size[1];
        } else if (k >= 3 && st.ubuf[0][k - 3].addr) {
            c->cb[k] = (const uint8_t *)(uintptr_t)st.ubuf[0][k - 3].addr;
            c->cbsz[k] = st.ubuf[0][k - 3].size > 0x10000 ? 0x10000 : (uint32_t)st.ubuf[0][k - 3].size;
        } else {
            return false;
        }
    }
    c->attrs = maxwell_vsim_attrs(pr->vsim);
    c->restart = st.prim_restart ? st.restart_index : 0xFFFFFFFFu;
    if (indexed) c->itype = (uint32_t)r->x[1], c->ib = (const uint8_t *)(uintptr_t)r->x[3], c->base_vertex = (int32_t)r->x[4],
                 c->base_inst = (uint32_t)r->x[5], c->inst = (uint32_t)r->x[6];
    else c->first = (uint32_t)r->x[1], c->base_inst = (uint32_t)r->x[3], c->inst = (uint32_t)r->x[4];
    if (!c->inst) c->inst = 1;
    c->inst_step1 = true;
    for (int i = 0; i < 32 && i < st.nattrib; i++) {
        uint32_t s = (st.attrib[i] >> 8) & 0x1F;
        if (((c->attrs >> i) & 1) && s < 16 && (int)s < st.nstream && st.stream[s][0] && st.stream[s][1] > 1) c->inst_step1 = false;
    }
    return true;
}

// the draw's j-th index (as drawn: without the base vertex); restart -> the restart index
static uint32_t cpu_vs_index(const CpuVs *c, uint32_t j) {
    if (!c->ib) return c->first + j;
    return c->itype == 0 ? c->ib[j] : c->itype == 1 ? ((const uint16_t *)c->ib)[j] : ((const uint32_t *)c->ib)[j];
}

// NDC x of vertex v (an index as drawn) in instance n - with CpuVs.ys its place down the target's rows, and its x in
// *across (or NULL); false if it can't be run or is behind the camera
static bool cpu_vs_at(const CpuVs *c, uint32_t v, uint32_t n, float *x, float *across) {
    float at[32][4], p[4];
    v += (uint32_t)c->base_vertex;
    for (int i = 0; i < 32; i++)
        if (((c->attrs >> i) & 1) && !cpu_attr(i, v, c->base_inst, n, at[i])) return false;
    if (!maxwell_vsim_run(c->pr->vsim, (const float (*)[4])at, c->cb, c->cbsz, p) || !(p[3] > 0)) return false;
    *x = (c->ys ? p[1] * c->ys : p[0]) / p[3];
    if (across) *across = p[0] / p[3];
    return true;
}
static bool cpu_vs_x(const CpuVs *c, uint32_t v, uint32_t n, float *x) { return cpu_vs_at(c, v, n, x, NULL); }

// The draw reaches both sides of its 16:9 box (its viewport the whole target, its vertices' x through its vertex shader
// at -1 and 1; up to 1024 of them looked at); false when its vertex shader can't be run here (ui_boxed)
static bool spans_screen(Prog *pr, CmdRec *r, bool indexed) {
    const NvnTexture *rt = st.rt.color[0];
    if (!(st.viewport[0][0] == 0 && st.viewport[0][1] == 0 && st.viewport[0][2] >= rt->width && st.viewport[0][3] >= rt->height))
        return false;
    CpuVs c;
    if (!cpu_vs_init(&c, pr, r, indexed)) return false;
    uint32_t count = (uint32_t)r->x[2];
    float lo = 1e30f, hi = -1e30f, x;
    for (uint32_t j = 0, step = count > 1024 ? count / 1024 : 1; j < count; j += step) {
        uint32_t v = cpu_vs_index(&c, j);
        if (c.ib && v == c.restart) continue;
        if (!cpu_vs_x(&c, v, 0, &x)) return false;
        lo = fminf(lo, x), hi = fmaxf(hi, x);
    }
    return lo <= -0.99f && hi >= 0.99f;
}

// Ultrawide HUD (Video tab "HUD position"): in play, the HUD's pieces at the sides of its 16:9 box go out toward the
// window's sides, each as a whole (shifted, not stretched); those in the middle - and wide ones: fades, frames, text
// panels - stay in the box, as do menus (the game not in play: the title; the pause screens fill the window,
// pause_fill), except draws wider than the box itself (the helmet's frame: draw_ hud_k). A piece: a connected
// group of a triangle list's triangles (one mesh holds the frames of both sides and a bar in the middle), or an
// instance of an instanced draw (the radar's blips), together with any less than HUD_GAP from it across (a line of
// text: a quad per letter); or the whole draw, for other topologies and long lists (up to 64 of its vertices looked
// at). Its side: its middle beyond HUD_SIDE of the box's half-width, and narrower than the box's half. Drawn through
// a simple vertex shader only (CpuVs): anything else stays in the middle. (World markers - lock-on, scan points - are
// drawn through the game's camera: not boxed.)
// Returns the side the whole draw goes to (-1, 0, 1), or in parts: 2 - *split holds its triangles' indices (as drawn)
// grouped left / middle / right, n[] of each (malloc'd); 3 - split->inst_side[] the side of each instance (malloc'd).
// The caller frees them. 4 (only with ys): the whole draw spread up and down (ShaderKey.x_mode bit 3).
// In a window taller than 16:9 (ys, as CpuVs.ys) the same up and down: the pieces above and below the middle go out to
// its top and bottom (-1: up the target's rows).
// LARECOMP_LOG_HUD=<from>:<to>: the boxed draws of those frames, with their pieces.
// (HUD_SIDE: in the gap between the combat HUD's middle pieces, energy bar and its ends within 0.23, and its side
// ones, 0.42 and out: the HUD's sway doesn't take a piece across)
#define HUD_SIDE 0.33f
#define HUD_PIECES_MAX 12288  // (indices: longer lists are taken as one piece)
#define HUD_INST_MAX 64       // (instances: more are taken as one piece)
#define HUD_GAP 0.05f
#define HUD_SPREAD 1.5f      // (a piece this much of the box's 2 tall: the HUD's frame, 1.71 - hud_side's 4)
#define HUD_TALL_MAX 512     // (pieces: more are each taken alone)
typedef struct { uint32_t *idx, n[3]; int8_t *inst_side; float lo, hi; /* the draw's x extent (box NDC) */ } HudSplit;

static int hud_piece_side(float x0, float x1) {
    float c = (x0 + x1) * 0.5f;
    return x1 - x0 > 1.0f ? 0 : c < -HUD_SIDE ? -1 : c > HUD_SIDE ? 1 : 0;
}

static const float *hud_sort_lo;
static int hud_by_lo(const void *a, const void *b) {
    float x = hud_sort_lo[*(const uint32_t *)a], y = hud_sort_lo[*(const uint32_t *)b];
    return x < y ? -1 : x > y;
}

// the sides of n pieces (x extents lo[i] .. hi[i]): those less than HUD_GAP apart together. Returns the sides present
// (bit side + 1).
static int hud_group(uint32_t n, const float *lo, const float *hi, int8_t *side, bool lg, CmdRec *r, Prog *pr) {
    uint32_t *order = malloc(n * 4 + 4);
    for (uint32_t i = 0; i < n; i++) order[i] = i;
    hud_sort_lo = lo;
    qsort(order, n, 4, hud_by_lo);  // (by left end)
    int seen = 0;
    for (uint32_t i = 0; i < n;) {
        uint32_t j = i + 1;
        float clo = lo[order[i]], chi = hi[order[i]];
        while (j < n && lo[order[j]] < chi + HUD_GAP) chi = fmaxf(chi, hi[order[j]]), j++;
        int8_t sd = (int8_t)hud_piece_side(clo, chi);
        for (uint32_t k = i; k < j; k++) side[order[k]] = sd;
        seen |= 1 << (sd + 1);
        if (lg) LOG("[hud] frame %llu: fs %016llx vs %llx, %llu vertices: %u piece(s) x %.3f .. %.3f: %s\n",
                    (unsigned long long)renderer_present_count(), (unsigned long long)g_cur_fs_hash,
                    (unsigned long long)pr->code[0], (unsigned long long)r->x[2], j - i, clo, chi,
                    sd < 0 ? "left" : sd > 0 ? "right" : "middle");
        i = j;
    }
    free(order);
    return seen;
}

// The same in a window taller than 16:9 (hud_side with ys), lo .. hi down the rows and al .. ah across: pieces go
// together when they're less than HUD_GAP apart both ways (a text's letters and lines) - the HUD's left and right sides,
// and what's above and below in one of them, stay apart. Up and down the HUD has its upper frame with the radar, the map
// and the energy bar, its lower frame with the visor and beam icons, and between them the bars at the sides with the
// missile count and the threat sign sliding along them: those stay in the middle (hud_tall_side). The frames of a side are one piece from
// top to bottom (with thin lines down the side): a draw with a piece as tall is spread (returns 8 then).
// (a piece's side by its middle, y up and x across: at the sides of the box the ticks beside the bars reach 0.34 and the
// radar's blips go down to 0.43; inside, the Thermal Visor's missile count slides up to 0.54 and the energy bar starts at
// 0.67; below, the threat sign goes down to -0.30 and the visor and beam icons start at -0.59. 77539d4ec20b737a: the
// ticks' ends, at 0.39.)
static int8_t hud_tall_side(float x, float y) {
    if (g_cur_fs_hash == 0x77539d4ec20b737aull) return 0;
    return y > (fabsf(x) > 0.5f ? 0.385f : 0.61f) ? 1 : y < -0.45f ? -1 : 0;
}

static int hud_group_tall(uint32_t n, const float *lo, const float *hi, const float *al, const float *ah, int8_t *side,
                          float ys, bool lg, CmdRec *r) {
    uint32_t *par = malloc(n * 4 + 4);
    float *glo = malloc(n * 4 + 4), *ghi = malloc(n * 4 + 4), *gal = malloc(n * 4 + 4), *gah = malloc(n * 4 + 4);
    for (uint32_t i = 0; i < n; i++) par[i] = i, glo[i] = lo[i], ghi[i] = hi[i], gal[i] = al[i], gah[i] = ah[i];
#define ROOT(i) ({ uint32_t i_ = (i); while (par[i_] != i_) par[i_] = par[par[i_]], i_ = par[i_]; i_; })
    for (uint32_t i = 0; i < n && n <= HUD_TALL_MAX; i++)
        for (uint32_t j = i + 1; j < n; j++)
            if (lo[j] < hi[i] + HUD_GAP && lo[i] < hi[j] + HUD_GAP && al[j] < ah[i] + HUD_GAP && al[i] < ah[j] + HUD_GAP) {
                uint32_t a = ROOT(i), b = ROOT(j);
                if (a == b) continue;
                par[b] = a;
                glo[a] = fminf(glo[a], glo[b]), ghi[a] = fmaxf(ghi[a], ghi[b]);
                gal[a] = fminf(gal[a], gal[b]), gah[a] = fmaxf(gah[a], gah[b]);
            }
    int seen = 0;
    for (uint32_t i = 0; i < n; i++) {
        uint32_t g = ROOT(i);
        if (hi[i] - lo[i] > HUD_SPREAD) seen |= 8;
        side[i] = ghi[g] - glo[g] > 1.0f ? 0 : (int8_t)(ys * hud_tall_side((gal[g] + gah[g]) * 0.5f, (glo[g] + ghi[g]) * 0.5f * ys));
        seen |= 1 << (side[i] + 1);
        if (lg) LOG("[hud] frame %llu: fs %016llx, %llu vertices: piece %u (with %u) x %.3f .. %.3f, rows %.3f .. %.3f: %s\n",
                    (unsigned long long)renderer_present_count(), (unsigned long long)g_cur_fs_hash, (unsigned long long)r->x[2],
                    i, g, al[i], ah[i], lo[i], hi[i], side[i] < 0 ? "first rows" : side[i] > 0 ? "last rows" : "middle");
    }
#undef ROOT
    free(par), free(glo), free(ghi), free(gal), free(gah);
    return seen;
}

static int hud_side(Prog *pr, CmdRec *r, bool indexed, HudSplit *split, float ys) {
    static int log_hud = -1;
    static long lh_from, lh_to;
    if (log_hud < 0) {
        const char *e = getenv("LARECOMP_LOG_HUD");
        log_hud = e && sscanf(e, "%ld:%ld", &lh_from, &lh_to) == 2;
    }
    long fr = (long)renderer_present_count();
    bool lg = log_hud && fr >= lh_from && fr <= lh_to;
    CpuVs c;
    uint32_t count = (uint32_t)r->x[2];
    if (!cpu_vs_init(&c, pr, r, indexed)) {
        if (lg) LOG("[hud] frame %ld: fs %016llx vs %llx, %u vertices: middle (vertex shader not simple)\n", fr,
                    (unsigned long long)g_cur_fs_hash, (unsigned long long)pr->code[0], count);
        return 0;
    }
    c.ys = ys;
    if (c.inst > 1 || r->x[0] != 4 || count < 6 || count > HUD_PIECES_MAX) {
        // one piece per instance (all instances as one past HUD_INST_MAX): their extents from up to 64 vertices
        uint32_t np = c.inst <= HUD_INST_MAX ? c.inst : 1, nrun = c.inst <= HUD_INST_MAX ? 1 : c.inst;
        if (nrun > 4096) nrun = 4096;
        float *lo = malloc(np * 4), *hi = malloc(np * 4), *al = malloc(np * 4), *ah = malloc(np * 4), x, w;
        int8_t *side = malloc(np);
        bool ok = true;
        for (uint32_t p = 0; p < np && ok; p++) {
            lo[p] = al[p] = 1e30f, hi[p] = ah[p] = -1e30f;
            for (uint32_t q = 0; q < nrun && ok; q++)
                for (uint32_t j = 0, step = count > 64 ? count / 64 : 1; j < count; j += step) {
                    uint32_t v = cpu_vs_index(&c, j);
                    if (c.ib && v == c.restart) continue;
                    if (!cpu_vs_at(&c, v, np > 1 ? p : q, &x, &w)) { ok = false; break; }
                    if (x < lo[p]) lo[p] = x;
                    if (x > hi[p]) hi[p] = x;
                    al[p] = fminf(al[p], w), ah[p] = fmaxf(ah[p], w);
                }
            if (lo[p] > hi[p]) ok = false;
        }
        int seen = !ok ? 0 : ys ? hud_group_tall(np, lo, hi, al, ah, side, ys, lg, r) : hud_group(np, lo, hi, side, lg && np > 1, r, pr);
        int res = 0;
        if (ok) {
            split->lo = lo[0], split->hi = hi[0];
            for (uint32_t p = 1; p < np; p++) split->lo = fminf(split->lo, lo[p]), split->hi = fmaxf(split->hi, hi[p]);
        }
        if (seen & 8) res = 4;
        else if (seen == 1 || seen == 2 || seen == 4) res = seen == 1 ? -1 : seen == 4 ? 1 : 0;
        else if (seen && c.inst_step1) res = 3, split->inst_side = side, side = NULL;  // (instances apart)
        if (lg) {
            if (!ok) LOG("[hud] frame %ld: fs %016llx vs %llx, %u vertices x %u: middle (not worked out)\n", fr,
                         (unsigned long long)g_cur_fs_hash, (unsigned long long)pr->code[0], count, c.inst);
            else {
                float a = split->lo, b = split->hi;
                LOG("[hud] frame %ld: fs %016llx vs %llx, %u vertices x %u, x %.3f .. %.3f: %s\n", fr,
                    (unsigned long long)g_cur_fs_hash, (unsigned long long)pr->code[0], count, c.inst, a, b,
                    res == 4 ? "spread" : res == 3 ? "instances in parts" : res < 0 ? "left" : res > 0 ? "right" : "middle");
            }
        }
        free(lo), free(hi), free(al), free(ah), free(side);
        return res;
    }
    // pieces: the triangles' vertices in a hash table (index -> slot), joined by union-find over slots
    uint32_t cap = 64;
    while (cap < count * 2) cap <<= 1;
    uint32_t *key = malloc(cap * 4), *par = malloc(cap * 4), *piece = malloc(cap * 4), ntri = count / 3, npiece = 0;
    float *vx = malloc(cap * 4), *va = malloc(cap * 4), *lo = malloc(cap * 4), *hi = malloc(cap * 4);
    float *al = malloc(cap * 4), *ah = malloc(cap * 4);
    uint32_t *tri_slot = malloc(ntri * 4);
    int8_t *side_of = malloc(cap);
    memset(key, 0xFF, cap * 4);
    bool ok = true;
#define FIND(s) ({ uint32_t s_ = (s); while (par[s_] != s_) par[s_] = par[par[s_]], s_ = par[s_]; s_; })
    for (uint32_t t = 0; t < ntri && ok; t++) {
        uint32_t sl[3];
        for (int k = 0; k < 3 && ok; k++) {
            uint32_t v = cpu_vs_index(&c, t * 3 + k), h = (v * 0x9E3779B1u) & (cap - 1);
            while (key[h] != 0xFFFFFFFFu && key[h] != v) h = (h + 1) & (cap - 1);
            if (key[h] == 0xFFFFFFFFu) {
                key[h] = v, par[h] = h;
                if ((c.ib && v == c.restart) || !cpu_vs_at(&c, v, 0, &vx[h], &va[h])) ok = false;
            }
            sl[k] = h;
        }
        if (!ok) break;
        uint32_t a = FIND(sl[0]), b = FIND(sl[1]), d = FIND(sl[2]);
        par[b] = a;
        par[d] = a;
        tri_slot[t] = sl[0];
    }
    int side = 0;
    if (!ok && lg) LOG("[hud] frame %ld: fs %016llx vs %llx, %u vertices: middle (not worked out)\n", fr,
                       (unsigned long long)g_cur_fs_hash, (unsigned long long)pr->code[0], count);
    if (ok) {
        // each piece's extent (pieces numbered by their root: piece[root]), then their sides
        for (uint32_t h = 0; h < cap; h++)
            if (key[h] != 0xFFFFFFFFu && par[h] == h) {
                piece[h] = npiece, lo[npiece] = al[npiece] = 1e30f, hi[npiece] = ah[npiece] = -1e30f, npiece++;
            }
        for (uint32_t h = 0; h < cap; h++) {
            if (key[h] == 0xFFFFFFFFu) continue;
            uint32_t p = piece[FIND(h)];
            if (vx[h] < lo[p]) lo[p] = vx[h];
            if (vx[h] > hi[p]) hi[p] = vx[h];
            al[p] = fminf(al[p], va[h]), ah[p] = fmaxf(ah[p], va[h]);
        }
        int seen = ys ? hud_group_tall(npiece, lo, hi, al, ah, side_of, ys, lg, r) : hud_group(npiece, lo, hi, side_of, lg, r, pr);
        split->lo = 1e30f, split->hi = -1e30f;
        for (uint32_t p = 0; p < npiece; p++) split->lo = fminf(split->lo, lo[p]), split->hi = fmaxf(split->hi, hi[p]);
        if (seen & 8) {
            side = 4;
        } else if (seen == 1 || seen == 2 || seen == 4) {
            side = seen == 1 ? -1 : seen == 4 ? 1 : 0;
        } else {  // in parts
            side = 2;
            split->idx = malloc(ntri * 3 * 4);
            uint32_t at[3] = {0};
            for (uint32_t t = 0; t < ntri; t++) split->n[side_of[piece[FIND(tri_slot[t])]] + 1] += 3;
            at[1] = split->n[0], at[2] = split->n[0] + split->n[1];
            for (uint32_t t = 0; t < ntri; t++) {
                int s = side_of[piece[FIND(tri_slot[t])]] + 1;
                for (int k = 0; k < 3; k++) split->idx[at[s] + k] = cpu_vs_index(&c, t * 3 + k);
                at[s] += 3;
            }
        }
    }
#undef FIND
    if (lg) LOG("[hud] frame %ld: fs %016llx vs %llx, %u vertices: %s\n", fr, (unsigned long long)g_cur_fs_hash,
                (unsigned long long)pr->code[0], count, !ok ? "middle (not worked out)" : side == 4 ? "spread" : side == 2 ? "in parts" :
                side < 0 ? "left" : side > 0 ? "right" : "middle");
    free(key), free(par), free(piece), free(vx), free(va), free(lo), free(hi), free(al), free(ah), free(tri_slot), free(side_of);
    return side;
}

// A draw into small targets only (256x256 texels or fewer) waits for its program and pipeline instead of being skipped
// while they build. Those are the game's simulations, lookup tables and bakes, which a skipped draw breaks for good -
// the Ruined Courtyard's water is a lattice-Boltzmann simulation in 156x180 targets, set going by one draw
// (CFluidSurfaceDynamicsSim::InitializeSurfaceDynamics): skipped while its shader built, even from a warm cache, the
// water never filled the room - where a skipped scene draw is redrawn next frame. Waits are first-use builds only.
// LARECOMP_NO_SMALL_WAIT=1: skipped like the rest.
static bool small_targets(void) {
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_NO_SMALL_WAIT") != NULL;
    bool any = false;
    for (int i = 0; i < st.rt.ncolor && !off; i++) {
        if (!st.rt.color[i]) continue;
        if ((uint64_t)st.rt.color[i]->width * st.rt.color[i]->height > 256 * 256) return false;
        any = true;
    }
    return any;
}

// The job for `arg` (a program's translation or compile, a pipeline's build) moved to the front of its queue: the render
// thread is waiting for it. (No-op when it isn't queued: running, done, or not queued yet.)
static void job_to_front(Job **head, Job **tail, pthread_mutex_t *lock, void *arg) {
    pthread_mutex_lock(lock);
    for (Job *prev = NULL, *j = *head; j; prev = j, j = j->next) {
        if (j->arg != arg) continue;
        if (prev) {
            prev->next = j->next;
            if (*tail == j) *tail = prev;
            j->next = *head;
            *head = j;
        }
        break;
    }
    pthread_mutex_unlock(lock);
}

// Waiting for `job`'s build (state: its Prog's or Pipe's). It goes first in its queues - as the jobs of a new area's
// first frames queue up (191 at a Phendrana door), a waited-for one sat behind all of them: 19 ms for the water
// simulation's program there. The translation is bumped once; its compile job is queued only when the translation is
// done, so the workers' queue is looked at again while waiting. (true: ready; failed or over 5 s: skipped after all)
static bool wait_built(_Atomic int *state, void *job) {
    uint64_t t0 = plat_now_ns();
    if (atomic_load(state) == 0) job_to_front(&tjobs_head, &tjobs_tail, &tjobs_lock, job);
    for (int n = 0; atomic_load(state) == 0 && plat_now_ns() - t0 < 5000000000ull; n++) {
        if (n % 4 == 0) job_to_front(&jobs_head, &jobs_tail, &jobs_lock, job);
        plat_sleep_until_ns(plat_now_ns() + 250000);
    }
    extern __thread uint64_t g_blocked_ns;
    g_blocked_ns += plat_now_ns() - t0;
    static int log = -1;  // (debug) LARECOMP_LOG_WAITS=1: waits over a millisecond
    if (log < 0) log = getenv("LARECOMP_LOG_WAITS") != NULL;
    if (log && plat_now_ns() - t0 > 1000000)
        LOG("[wait] frame %llu: %.1f ms for a build (small target %ux%u)\n", (unsigned long long)renderer_present_count(),
            (plat_now_ns() - t0) / 1e6, st.rt.color[0] ? st.rt.color[0]->width : 0, st.rt.color[0] ? st.rt.color[0]->height : 0);
    return atomic_load(state) == 1;
}

// The vertices of a non-indexed list draw that its vertex buffers hold. The Switch's GPU ends each vertex stream at the
// size the game bound it with - an attribute past that reads 0 - where a Vulkan binding here runs on into whatever
// guest memory follows. A glare pass drawing 18 vertices from a 6-vertex full-screen quad (another NVN game): on
// the Switch the 12 past it are all zero, triangles of no area; here they were the next buffer's data, triangles over
// parts of the screen that added the glare again, two or three times there - long, bright rays over every glint where
// the console shows soft round glows; with this they match captures from the console. Lists only (points, lines, triangles): there the primitives past the end are
// whole, all-zero ones, left out as they'd draw nothing. LARECOMP_VERTEX_LIMIT=0: off (test).
static uint32_t vertex_limit(const PipeKey *k, uint32_t mode, uint32_t first, uint32_t count) {
    static int on = -1;
    if (on < 0) { const char *e = getenv("LARECOMP_VERTEX_LIMIT"); on = !e || atoi(e) != 0; }
    uint32_t per = mode == 0 ? 1 : mode == 1 ? 2 : mode == 4 ? 3 : 0;  // (NVN points, lines, triangles)
    if (!on || !per) return count;
    uint64_t cap = UINT64_MAX;
    for (int i = 0; i < 32; i++) {
        if (!((k->attr_mask >> i) & 1) || k->attr_bind[i] >= ZERO_BINDING) continue;
        uint32_t s = k->attr_bind[i];
        if (!k->stride[s] || k->divisor[s] || !st.vbuf[s].addr || !st.vbuf[s].size) continue;  // (per instance, or no size)
        uint64_t size = st.vbuf[s].size, off = k->attr_off[i];
        uint64_t n = size > off ? (size - off - 1) / k->stride[s] + 1 : 0;  // (the vertices whose attribute starts inside)
        if (n < cap) cap = n;
    }
    if (cap == UINT64_MAX || (uint64_t)first + count <= cap) return count;
    uint32_t n = cap > first ? (uint32_t)(cap - first) / per * per : 0;
    static uint64_t said[8];  // (once per shader, the first 8)
    uint64_t fs = st.program->stages[1].code_addr;
    for (int i = 0; i < 8; i++) {
        if (said[i] == fs) break;
        if (said[i]) continue;
        said[i] = fs;
        LOG("[vk] a draw (fs %llx) reads past its vertex buffer: %u of its %u vertices inside, the rest left out (zero on the Switch)\n",
            (unsigned long long)fs, n, count);
        break;
    }
    return n;
}

static void draw_(CmdRec *r, bool indexed);
static void draw(CmdRec *r, bool indexed) {
    PROF_T0();
    draw_(r, indexed);
    PROF_ADD(prof_draw);
}
static uint64_t prof_tp_;
static void draw_(CmdRec *r, bool indexed) {
    if (prof) prof_tp_ = SDL_GetTicksNS();
    if (!st.program) SKIP(SKIP_NOPROG);
    ShaderKey vkey = {0}, fkey = {0};
    vkey.glsl = fkey.glsl = 1;
    vkey.flip_y = fkey.flip_y = nvn_window_origin() == 0;
    vkey.depth_minus_one = nvn_depth_mode() == 0;
    for (int i = 0; i < st.nattrib; i++) vkey.attr_kind[i] = (uint8_t)attr_kind(st.attrib[i] & 0xFF);
    for (int i = 0; i < st.rt.ncolor; i++) if (st.rt.color[i]) fkey.rt_kind[i] = (uint8_t)rt_kind(st.rt.color[i]->format);
    // dual-source blending into target 0 (SRC1 factors): Maxwell's second colour is the fragment shader's RT1 output (as
    // Ryujinx reads it), declared at location 0 index 1 then - without it Metal refused the pipeline, and the second
    // colour was undefined elsewhere
    if ((st.color_state[0] & 1) && blend_dual(st.blend[0])) fkey.rt_kind[1] = RT_KIND_DUAL;
    VkPrimitiveTopology topo0;
    uint8_t cls0;
    topology((uint32_t)r->x[0], &topo0, &cls0);
    if (xfb_active && xfb_layout(st.program, xfb_cur)) vkey.xfb = 1;  // (transform feedback: the capturing variant)
    Prog *pr = get_program(st.program, &vkey, &fkey, cls0);
    if (pr && atomic_load(&pr->state) == 0 && small_targets()) wait_built(&pr->state, pr);
    if (!pr || atomic_load(&pr->state) != 1) {
        if (g_debug_frame)
            LOG("[draw] SKIPPED (program %s) mode %llu count %llu prog vs=%llx fs=%llx | rt %d %p\n",
                !pr ? "missing" : atomic_load(&pr->state) == 2 ? "failed" : "compiling", (unsigned long long)r->x[0],
                (unsigned long long)r->x[2], (unsigned long long)st.program->stages[0].code_addr,
                (unsigned long long)st.program->stages[1].code_addr, st.rt.ncolor, st.rt.ncolor ? (void *)st.rt.color[0] : NULL);
        SKIP(SKIP_PROG);
    }
    g_mirror_w = 0;
    {   // fragment-shader hash: skip lists, logs
        static uint64_t last_fs, last_code, last_hash;
        uint64_t fs = st.program->stages[1].code_addr;
        if (fs != last_fs || st.program->stages[1].code_hash != last_code) {  // (other code at that address: #26)
            last_fs = fs, last_code = st.program->stages[1].code_hash;
            last_hash = fs ? hmix(1469598103934665603ull, (const void *)(uintptr_t)(fs + 0x30), 0x200) : 0;
        }
        static uint64_t skip[16];
        static int nskip = -1;
        if (nskip < 0) {
            nskip = 0;
            for (const char *p = getenv("LARECOMP_SKIP_FSHASH"); p && *p && nskip < 16;) {
                skip[nskip++] = strtoull(p, (char **)&p, 16);
                while (*p == ',') p++;
            }
        }
        for (int i = 0; i < nskip; i++) if (last_hash == skip[i]) SKIP(SKIP_LIST);
        // The map's FXAA pass (8f2bf3e1cf24c08e - the game's code, the same on every machine; not used in play) on RADV
        // with an RDNA 3 or 4 GPU painted 8x8 blocks around the map's rooms opaque near-black (issue #53, an RX 7600 XT;
        // an RX 9060 XT, pull request #141; the Steam Deck's RDNA 2 draws it right, as do NVIDIA and AMD's Windows
        // driver). Left out there, the map's edges are only a little rougher - the reporter's test (LARECOMP_SKIP_FSHASH).
        // The cause isn't known: the driver's color compression (RADV_DEBUG=nodcc), depth tiles (nohiz) and wave size
        // (pswave32) made no difference.
        // (test) LARECOMP_MAP_FXAA=0 / 1: left out / drawn on any GPU.
        static int map_fxaa = -1;
        if (map_fxaa < 0) {
            const char *e = getenv("LARECOMP_MAP_FXAA");
            map_fxaa = e ? atoi(e) != 0 : g_vk.radv_rdna < 3;
            if (!map_fxaa) {
                if (e) LOG("[vk] the map's FXAA pass left out (LARECOMP_MAP_FXAA=0)\n");
                else LOG("[vk] the map's FXAA pass left out (RADV on RDNA %d, issue #53)\n", g_vk.radv_rdna);
            }
        }
        if (!map_fxaa && last_hash == 0x8f2bf3e1cf24c08eull) SKIP(SKIP_LIST);
        // The same in play, on RDNA 4 (an RX 9060 XT, RADV GFX1200, Mesa 26.3): the FXAA pass over the visor's glow
        // (29711cc0a2ded9dc, a full-screen draw after the bloom: luma mask + scene copy from 405a073135796880, written back
        // over the scene) left near-black stair-stepped pixels along every glowing edge - door rims, the arm cannon's
        // stripes, holograms, the save station - at any resolution (900p to 4K) and upscaler. Left out, those edges are
        // clean (and only a little rougher). Not the cause either: nodcc / nohiz / invariantgeom / llvm (ACO or LLVM),
        // LARECOMP_VK_EQUAL_TOL, LARECOMP_SYNC_ALL, no snapshot reuse, and the shader with its textureGather or its
        // bilinear fetches done by texelFetch (LARECOMP_GLSL_OVERRIDE): its every output came from its own final sample.
        // Issue #144 too (an RX 9070, RADV GFX1201, Mesa 26.3.1). And on RDNA 3 since (issue #155: an RX 7900 XTX, RADV
        // NAVI31, Mesa 27.0-devel - near-black blocks around every star of the opening's nebula); #53's reporter had
        // played v0.1.0 - v0.1.2 on RDNA 3 with the pass drawn and only ever saw the map's blocks, an older Mesa.
        // (test) LARECOMP_SCENE_FXAA=0 / 1: left out / drawn on any GPU.
        static int scene_fxaa = -1;
        if (scene_fxaa < 0) {
            const char *e = getenv("LARECOMP_SCENE_FXAA");
            scene_fxaa = e ? atoi(e) != 0 : g_vk.radv_rdna < 3;
            if (!scene_fxaa) {
                if (e) LOG("[vk] the glow's FXAA pass left out (LARECOMP_SCENE_FXAA=0)\n");
                else LOG("[vk] the glow's FXAA pass left out (RADV on RDNA %d, issues #144 and #155)\n", g_vk.radv_rdna);
            }
        }
        if (!scene_fxaa && last_hash == 0x29711cc0a2ded9dcull) SKIP(SKIP_LIST);
        static uint64_t skipn[16];  // LARECOMP_SKIP_COUNT=<count>,...: draws of these vertex / index counts (test)
        static int nskipn = -1;
        if (nskipn < 0) {
            nskipn = 0;
            for (const char *p = getenv("LARECOMP_SKIP_COUNT"); p && *p && nskipn < 16;) {
                skipn[nskipn++] = strtoull(p, (char **)&p, 10);
                while (*p == ',') p++;
            }
        }
        for (int i = 0; i < nskipn; i++) if (r->x[2] == skipn[i]) SKIP(SKIP_LIST);
        if (g_debug_frame && getenv("LARECOMP_LOG_FSHASH")) LOG("[fshash] fs=%llx hash %016llx\n", (unsigned long long)fs, (unsigned long long)last_hash);
        g_cur_fs_hash = last_hash, g_cur_fs_addr = fs;
    }
    // HUD off (Gameplay tab; after Fl4sh's Eden cheat "Toggle HUD On-Off", which patches the game's GUI camera in code
    // a recompiled game doesn't run): in play, the HUD's own draws into the window's image are left out - its pieces
    // and readouts, the helmet's frame: depth ranges up to 5/1024 (ui_boxed, on_glass). The visor's glass past them
    // (its films, Samus' face), the world and the arm cannon stay; the pause screens and the map aren't play. The
    // helmet's dark outline (helmet_outline) too, past those depths, and the helmet frame's shape that the world pass
    // draws black first (d969b68a223c66ae, the frame's 7314 vertices: a black band along the top and bottom edges once
    // the frame itself was gone); the crosshair goes with the HUD (game.c).
    if (!g_settings.show_hud) {
        bool hud = st.rt.ncolor && st.rt.color[0] && renderer_texture_presented(st.rt.color[0]) &&
                   (st.depth_range[0][1] < 5.1f / 1024 || helmet_outline(r));
        bool frame_shape = helmet_shape(r);
        extern bool game_in_play(void);  // runtime/hle/game.c
        if ((hud || frame_shape) && game_in_play()) SKIP(SKIP_LIST);
    }
    if (g_debug_frame) debug_draw(pr, r, indexed);
    else {  // (debug) LARECOMP_LOG_RT=<w>x<h>: every draw into a target that size, every frame (the water simulation's)
        static int lw = -1, lh;
        if (lw < 0 && !(getenv("LARECOMP_LOG_RT") && sscanf(getenv("LARECOMP_LOG_RT"), "%dx%d", &lw, &lh) == 2)) lw = 0;
        for (int i = 0; lw && i < st.rt.ncolor; i++)
            if (st.rt.color[i] && (int)st.rt.color[i]->width == lw && (int)st.rt.color[i]->height == lh) {
                LOG("[rt] frame %llu draw fs=%llx count %llu targets", (unsigned long long)renderer_present_count(),
                    (unsigned long long)st.program->stages[1].code_addr, (unsigned long long)r->x[2]);
                for (int k = 0; k < st.rt.ncolor; k++)
                    if (st.rt.color[k]) LOG(" @%llx/f%#x", (unsigned long long)st.rt.color[k]->addr, st.rt.color[k]->format);
                LOG("\n");
                break;
            }
    }
    if (ct_on()) ct_draw(pr, "draw");
    alias_draw_check();
    resolve_feedback(pr);
    shrink_inputs(pr);
    snap_reason = "draw-depthwrite";
    if (st.rt.depth && st.ds[0] && st.ds[1]) snapshots_invalidate(st.rt.depth);
    snap_reason = "draw-colorwrite";
    for (int i = 0; i < st.rt.ncolor; i++)
        if (st.rt.color[i] && ((st.channel_mask >> (i * 4)) & 0xF)) snapshots_invalidate(st.rt.color[i]);
    dlss_before_draw();  // (the HUD mask's copy: before the pass begins)
    begin_pass();
    VkCommandBuffer cb = vk_cmd();
    // UI boxed into the 16:9 middle of a wider window (ui_boxed). Ultrawide edge stretch, for the game's screen-
    // framing overlays (edge_overlay): the program's variant whose vertices on the box's left / right edge go to the
    // window's edge (shader.h ShaderKey.x_mode bit 2) - the scan visor's dimmed ring then reaches the window's sides
    // with its lens still round. Not for everything boxed: the visor's corner brackets touch the box's edge too, and
    // smeared out to the window's (badly at 32:9). (Variant still compiling: plain boxing.)
    bool boxed = ui_boxed(pr, r, indexed), edge = false;
    // HUD pieces at the box's sides go to the window's (hud_side): the whole draw (hud_dx: the box's shift), or its
    // triangles or instances in parts (hud_split). The helmet's frame is stretched sideways across the HUD's span
    // instead (hud_k): the visor's rim, the bar across the top and the curves at the bottom - a 7314-vertex model the
    // screen's width (helmet_frame), and its dark outline, a mesh 1.29 times the screen's width whose ends stay off a
    // 16:9 screen as the HUD sways (+-0.11): any draw wider than the box. Stretched, their ends stay off screen too,
    // and the pause screens (pause_fill) open without the frame changing width. Films on the visor's glass (visor_film:
    // its steam) are stretched across the whole window, whatever the HUD setting.
    // In a window taller than 16:9 (tall: 16:10, 3:2, 4:3) all of it up and down instead: the box is the window's width,
    // and its top and bottom pieces go to the window's. The helmet's frame, outline and black shape and the HUD's frames
    // are spread there, not stretched: the same bar across the top, only further up.
    HudSplit hud_split = {0};
    float hud_dx = 0, hud_far = 0, hud_k = 1;  // (hud_far: the shift to a side; tall: hud_dx and hud_k go down the rows)
    int hud = 0;
    const bool tall = pass_sy > pass_sx * 1.01f;
    bool spread = false;
    // (The helmet's black shape is drawn twice before the frame: into the depth pre-pass, which has no color target, then
    // black. Both go where the frame does, by the same numbers - it's drawn LEQUAL against their depth. With the pre-pass's
    // stretched like the world, the frame was refused and its place stayed black at 16:10; stretched to the same place
    // by the world's scale instead of hud_k, a rounding apart, black specks showed on it at 21:9.)
    NvnTexture *box_rt = st.rt.ncolor && st.rt.color[0] ? st.rt.color[0] : st.rt.depth;
    if (!boxed && box_rt && fabsf(pass_sx - pass_sy) > 0.01f * pass_sy && helmet_shape(r) && !pause_fill()) boxed = true;
    if (boxed && (tall || pass_sx > pass_sy * 1.01f)) {
        extern bool game_in_play(void);  // runtime/hle/game.c
        static int env = -2;  // (test) LARECOMP_HUD=edges|21:9|middle: instead of the setting
        if (env == -2) {
            const char *e = getenv("LARECOMP_HUD");
            env = !e ? -1 : !strcmp(e, "middle") ? HUD_MIDDLE : !strcmp(e, "21:9") ? HUD_21_9 : HUD_EDGES;
        }
        int place = env >= 0 ? env : g_settings.hud;
        int pw, ph;
        pass_size(&pw, &ph);
        float u = fminf(pass_sx, pass_sy), bw = box_rt->width * u, bh = box_rt->height * u;
        float tw = place == HUD_21_9 ? fminf((float)pw, bh * 21 / 9) : (float)pw;  // (the width the HUD spans)
        if (tall) bw = bh, tw = (float)ph, pw = ph;  // (the heights, from here on; 21:9 as the edges)
        hud_far = floorf((tw - bw) * 0.5f);
        if (visor_film(g_cur_fs_hash) || (tall && scan_lines(r))) hud_k = (float)pw / bw;
        else if (on_glass()) {}  // (in the box, every draw of it alike)
        else if (tall && place != HUD_MIDDLE && hud_far >= 1 &&
                 (helmet_frame(r) || helmet_outline(r) || helmet_shape(r) || helmet_light(r)))
            spread = true;  // (in play, on the pause screens and an item's message alike)
        else if (place != HUD_MIDDLE && hud_far >= 1 && game_in_play()) {
            if (helmet_frame(r) || helmet_shape(r) || helmet_lamps(pr, r, indexed)) hud_k = tw / bw;
            else if (!edge_overlay(g_cur_fs_hash)) {
                // (the rows go down as NDC y goes up with a lower left origin: set_viewport, ShaderKey.flip_y)
                hud = hud_side(pr, r, indexed, &hud_split, !tall ? 0 : vkey.flip_y == (st.viewport[0][3] >= 0) ? 1 : -1);
                if (hud == -1 || hud == 1) hud_dx = hud * hud_far;
                if (hud == 4) hud = 0, spread = !edge_quad(r);
                if (hud == 0 && !tall && hud_split.hi - hud_split.lo > 2.2f) hud_k = tw / bw;
            }
        } else if (place != HUD_MIDDLE && hud_far >= 1 && pause_screen_up() &&
               (helmet_frame(r) || helmet_outline(r) || helmet_shape(r) || helmet_lamps(pr, r, indexed))) {
            // the map and the pause menu in the 16:9 middle (Pause screen: Middle 16:9, issue #132): the helmet's
            // frame and its outline keep the width they had in play - they narrowed to 16:9 as the screens opened,
            // and stayed so. Nothing else moves (the inventory's own frame, 1200 vertices with the outline's shader
            // and 1.42 times the box's width, stays in the middle).
            hud_k = tw / bw;
        }
        if (spread) hud_k = tw / bw;  // (until the variant below is built: stretched)
    }
    if (g_debug_frame && fabsf(pass_sx - pass_sy) > 0.01f * pass_sy && st.rt.ncolor && st.rt.color[0] &&
        renderer_texture_presented(st.rt.color[0]))
        LOG("[draw]   wide: %s\n", !boxed ? "fills the window" : hud == -1 ? "boxed, at the left side" :
                                   hud == 1 ? "boxed, at the right side" : hud >= 2 ? "boxed, in parts to the sides" :
                                   hud_k != 1 ? "boxed, stretched (the HUD's span, or the window)" : "boxed (16:9 middle)");
    float edge_k = 1;
    if (boxed && !hud && hud_k == 1 && !pr->has_gs && !pr->gs_emul && (tall || pass_sx > pass_sy) && st.viewport[0][0] == 0 && st.viewport[0][1] == 0 &&
        st.viewport[0][2] >= box_rt->width && st.viewport[0][3] >= box_rt->height &&
        ((edge_overlay(g_cur_fs_hash) && !on_glass()) || helmet_shape(r) || edge_quad(r)) && !shows_movie(pr)) {
        ShaderKey vk2 = vkey;
        vk2.x_mode |= tall ? 4 : 2;
        Prog *p2 = get_program(st.program, &vk2, &fkey, cls0);
        if (p2 && atomic_load(&p2->state) == 1) pr = p2, edge = true, edge_k = tall ? pass_sy / pass_sx : pass_sx / pass_sy;
    }
    if (spread && !pr->has_gs && !pr->gs_emul && st.viewport[0][0] == 0 && st.viewport[0][1] == 0 &&
        st.viewport[0][2] >= box_rt->width && st.viewport[0][3] >= box_rt->height) {
        ShaderKey vk2 = vkey;
        vk2.x_mode |= 8;
        Prog *p2 = get_program(st.program, &vk2, &fkey, cls0);
        if (p2 && atomic_load(&p2->state) == 1) pr = p2, edge = true, edge_k = hud_k, hud_k = 1;
    }
    // The arm cannon at a wider field of view than the view's: smaller. A smaller viewport would do (below, as for a
    // larger one), but the gun ends where the view does, and that edge came up into the picture: the arm cut off along
    // a straight line (issue #222). So its vertex shader scales it (x_mode bit 4) and what lies past the view's edge
    // is drawn too. All of its draws or none: its depth pre-pass and the colors tested EQUAL against it must agree, so
    // while a shader is still missing they all take the smaller viewport.
    bool gun = !edge && !boxed && st.depth_range[0][0] == 0.009765623f && st.depth_range[0][1] == 0.038671874f, gun_vs = false;
    float gun_s = 1;
    if (gun) {
        extern float rt_gun_view_scale(void);
        extern uint64_t vk_frame_counter(void);
        static uint64_t missing;  // (the last frame one was, + 1)
        gun_s = rt_gun_view_scale();
        if (gun_s < 1 && !pr->has_gs && !pr->gs_emul) {
            ShaderKey vk2 = vkey;
            vk2.x_mode |= 16;
            Prog *p2 = get_program(st.program, &vk2, &fkey, cls0);
            if (!p2 || atomic_load(&p2->state) != 1) missing = vk_frame_counter() + 1;
            else if (vk_frame_counter() > missing) pr = p2, gun_vs = true;
        }
    }
    vp_edge = edge;

    uint32_t mode = (uint32_t)r->x[0];
    VkPrimitiveTopology topo;
    uint8_t cls;
    bool native = topology(mode, &topo, &cls);
    if (!native && mode != 6 && mode != 7 && mode != 9) SKIP(SKIP_TOPO);

    // ---- fixed-function state: set dynamically after the pipeline is bound, or part of the pipeline where the device
    // has no extended dynamic state (compat.c, DynKey)
    static int nodt = -1;
    if (nodt < 0) nodt = getenv("LARECOMP_NO_DEPTH_TEST") != NULL;
    bool dt = st.ds[0] && !nodt && pass_depth;
    VkBool32 dw = dt && st.ds[1];
    VkCompareOp dop = dt ? compare_fn(st.ds[2]) : VK_COMPARE_OP_ALWAYS;
    // EQUAL against a depth pre-pass written by a different vertex shader (foliage, trees) needs both shaders to land
    // on identical depths. They do since the translator stopped using unpackHalf2x16 (NVIDIA ran the half math after
    // it in fp16, differently per shader: black slashes in foliage). LARECOMP_VK_EQUAL_TOL=1 brings back the old
    // workaround: LESS_OR_EQUAL with a few ulps of bias towards the camera, which also let walls paint over the
    // plants stuck flat on them (beach) - so it is off.
    static int tol = -1;
    if (tol < 0) tol = getenv("LARECOMP_VK_EQUAL_TOL") != NULL;
    bool equal_tol = dop == VK_COMPARE_OP_EQUAL && tol;
    if (equal_tol) dop = VK_COMPARE_OP_LESS_OR_EQUAL;
    bool sten = st.ds[3] && pass_stencil;
    uint32_t sface[2][7];  // per face: fail, pass, depth fail, compare, compare mask, write mask, reference
    {
        uint32_t ops = st.ds[5] | st.ds[6] << 8 | st.ds[7] << 16;
        for (int f = 0; f < 2; f++) {
            uint32_t o = f ? ops >> 12 : ops;
            uint32_t v[7] = {VK_STENCIL_OP_KEEP, VK_STENCIL_OP_KEEP, VK_STENCIL_OP_KEEP, VK_COMPARE_OP_ALWAYS, 0xFF, 0xFF, 0};
            if (sten) {
                uint32_t s[7] = {stencil_op(o & 0xF), stencil_op((o >> 8) & 0xF), stencil_op((o >> 4) & 0xF),
                                 compare_fn(f ? st.ds[4] >> 4 : st.ds[4] & 0xF), st.stencil_vmask[f] & 0xFF,
                                 st.stencil_mask[f] & 0xFF, st.stencil_ref[f]};
                memcpy(v, s, sizeof v);
            }
            memcpy(sface[f], v, sizeof v);
        }
    }
    uint8_t cull = st.poly[0];
    if (vkey.x_mode & 1) cull = 0;  // (mirror mode's composite: one full-screen quad, either winding)
    VkCullModeFlags cm = cull == 1 ? VK_CULL_MODE_FRONT_BIT : cull == 2 ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_NONE;
    bool ccw = st.poly[1] == 1;
    static int flipw = -1;  // LARECOMP_VK_FLIP_WINDING: invert the front-face mapping (A/B against Metal)
    if (flipw < 0) flipw = getenv("LARECOMP_VK_FLIP_WINDING") != NULL;
    bool front_ccw = (ccw != vkey.flip_y) != (flipw != 0);
    VkFrontFace ff = front_ccw ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE;
    VkPrimitiveTopology tp = native ? topo : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkBool32 pre = st.prim_restart && native && (mode == 3 || mode == 5);
    VkBool32 rd = st.raster_discard;
    float dbias[3] = {0, 0, 0};
    static int nobias = -1;
    if (nobias < 0) nobias = getenv("LARECOMP_NO_DEPTH_BIAS") != NULL;
    bool dbe = (st.poly[3] & 4) && !nobias;
    if (dbe) memcpy(dbias, st.poly_offset, sizeof dbias);
    if (equal_tol) { dbias[1] -= 8; dbe = true; }  // (see the EQUAL comment above: a few depth ulps nearer)
    DynKey dk;
    memset(&dk, 0, sizeof dk);
    if (!g_vk.eds) {
        dk.dt = dt, dk.dw = (uint8_t)dw, dk.dop = (uint8_t)dop, dk.sten = sten, dk.cull = (uint8_t)cm, dk.ff = (uint8_t)ff;
        dk.topo = (uint8_t)tp, dk.pre = (uint8_t)pre, dk.rd = (uint8_t)rd, dk.dbe = dbe;
        for (int f = 0; f < 2; f++)
            for (int j = 0; j < 4; j++) dk.sop[f][j] = (uint8_t)sface[f][j];
    }

    uint64_t prof_tk_ = prof ? SDL_GetTicksNS() : 0;
    if (prof) prof_pre += prof_tk_ - prof_tp_;
    // ---- pipeline
    PipeKey k;
    memset(&k, 0, sizeof k);
    k.prog = pr;
    k.ncolor = pass_ncolor;
    // (the pass's own colour formats only: begin_pass leaves the slots past its count as an earlier pass set them,
    // and a pipeline uses the first ncolor - copied whole, keys that built the same pipeline differed by what was
    // drawn before: 3769 recorded pipelines in a player's record were 1618 different ones, the rest built again in
    // play, a hitch or a pop-in each - and a shipped list's keys didn't match another player's. pipe_key_canon)
    memcpy(k.color, pass_color, (k.ncolor < 8 ? k.ncolor : 8) * sizeof *k.color);
    k.depth = pass_depth;
    k.stencil = pass_stencil;
    k.samples = pass_samples;
    for (int i = 0; i < 32; i++) {
        if (!(pr->vi->attr_mask & (1u << i))) continue;
        k.attr_mask |= 1u << i;
        uint32_t a = i < st.nattrib ? st.attrib[i] : 0x2E;
        uint32_t fmt = a & 0xFF, stream = (a >> 8) & 0x1F, off = a >> 13;
        if (i >= st.nattrib || fmt == 0 || stream >= 16) {  // unbound attribute: (0, 0, 0, 1) from a constant stream
            k.attr_fmt[i] = VK_FORMAT_R32G32B32A32_SFLOAT;
            k.attr_bind[i] = ZERO_BINDING;
            k.used_streams |= 1u << ZERO_BINDING;
            continue;
        }
        k.attr_fmt[i] = vertex_format_supported(vertex_format(fmt));
        k.attr_off[i] = off;
        k.attr_bind[i] = stream;
        k.used_streams |= 1u << stream;
    }
    for (int s = 0; s < 16; s++) {
        if (!(k.used_streams & (1u << s))) continue;
        k.stride[s] = s < st.nstream ? st.stream[s][0] : 0;
        k.divisor[s] = s < st.nstream && k.stride[s] ? st.stream[s][1] : 0;
        if (k.divisor[s] > 1 && !g_vk.divisor) k.divisor[s] = 1;
    }
    for (uint32_t i = 0; i < k.ncolor && i < 8; i++) {
        if (!st.rt.color[i] || k.color[i] == VK_FORMAT_UNDEFINED) continue;
        // Targets the fragment shader doesn't output keep their contents on Metal, but are undefined in Vulkan
        // (NVIDIA writes black): mask them. Foliage depth pre-passes left black silhouettes (user 2026-10-08).
        k.write_mask[i] = ((pr->fi->out_mask >> (i * 4)) & 0xF) ? (st.channel_mask >> (i * 4)) & 0xF : 0;
        if (i > 0 && pr->fkey.rt_kind[1] == RT_KIND_DUAL) k.write_mask[i] = 0;  // (RT1's output went to target 0)
        // (no blending into a target the shader doesn't write: Metal refuses such a pipeline, and it writes nothing)
        if (((st.color_state[0] >> i) & 1) && !rt_kind(st.rt.color[i]->format) && k.write_mask[i]) {
            k.blend_on |= (uint8_t)(1u << i);
            memcpy(k.blend[i], st.blend[i], 8);
        }
    }
    k.a2c = st.ms[0xC] != 0;
    k.topo_class = cls;
    k.poly_fill = st.poly[2] != 1;
    uint64_t ph = hash_words(0xcbf29ce484222325ull, &k, sizeof k);
    if (!g_vk.eds) ph = hash_words(ph, &dk, sizeof dk);
    if (!ph) ph = 1;
    uint32_t pslot = (uint32_t)(ph ^ (ph >> 29)) & (PIPE_TAB - 1);
    while (pipe_tab[pslot].key && pipe_tab[pslot].key != ph) pslot = (pslot + 1) & (PIPE_TAB - 1);
    Pipe *pp = pipe_tab[pslot].pipe;
    if (!pp) {
        pp = calloc(1, sizeof *pp);
        pp->k = k;
        pp->dk = dk;
        pipe_tab[pslot].key = ph;
        pipe_tab[pslot].pipe = pp;
        pipe_n++;
        run_job(build_pipeline, pp);
    }
    if (atomic_load(&pp->state) == 3) {  // (freed: pipes_retire)
        pp->used = vk_pending_seq();
        build_pipeline(pp);
    }
    pp->used = vk_pending_seq();
    if (atomic_load(&pp->state) == 0 && small_targets()) wait_built(&pp->state, pp);
    if (atomic_load(&pp->state) != 1) {
        free(hud_split.idx);
        free(hud_split.inst_side);
        SKIP(SKIP_PIPE);
    }
    ss_enabled();
    if (ss_need(SS_PIPE, ss.pipe == pp->pipe)) { ss.pipe = pp->pipe; vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, pp->pipe); }
    uint64_t prof_td_ = prof ? SDL_GetTicksNS() : 0;
    if (prof) prof_key += prof_td_ - prof_tk_;

    // ---- depth / stencil (dynamic; computed above)
    if (ss_need(SS_DT, ss.dt == (VkBool32)dt)) { ss.dt = dt; vkCmdSetDepthTestEnable(cb, dt); }
    if (ss_need(SS_DW, ss.dw == dw)) { ss.dw = dw; vkCmdSetDepthWriteEnable(cb, dw); }
    if (dw && st.rt.depth) dlss_note_draw(st.rt.depth, st.ds[2]);
    if (ss_need(SS_DOP, ss.dop == dop)) { ss.dop = dop; vkCmdSetDepthCompareOp(cb, dop); }
    if (ss_need(SS_STEN, ss.sten == (VkBool32)sten)) { ss.sten = sten; vkCmdSetStencilTestEnable(cb, sten); }
    // (without extended dynamic state a pipeline with rasterizer discard baked in has no depth / stencil or blend state:
    // none of it may be set while it's bound - VUID-vkCmdDraw-None-08608. The next draw sets it again.)
    bool no_frag_state = !g_vk.eds && rd;
    if (no_frag_state) ss.known &= ~(uint32_t)(SS_SFACE0 | SS_SFACE1 | SS_BC);
    if (!no_frag_state) {  // (with the test off the stencil state is unused, but Vulkan wants it set once in the command
        // buffer: drivers other than NVIDIA's may read whatever is there - VUID-vkCmdDraw-None-07848)
        for (int f = 0; f < 2; f++) {
            VkStencilFaceFlags face = f ? VK_STENCIL_FACE_BACK_BIT : VK_STENCIL_FACE_FRONT_BIT;
            const uint32_t *v = sface[f];
            if (!sten && (ss.known & (f ? SS_SFACE1 : SS_SFACE0))) continue;
            if (!ss_need(f ? SS_SFACE1 : SS_SFACE0, !memcmp(v, ss.sface[f], sizeof ss.sface[f]))) continue;
            memcpy(ss.sface[f], v, sizeof ss.sface[f]);
            vkCmdSetStencilOp(cb, face, (VkStencilOp)v[0], (VkStencilOp)v[1], (VkStencilOp)v[2], (VkCompareOp)v[3]);
            vkCmdSetStencilCompareMask(cb, face, v[4]);
            vkCmdSetStencilWriteMask(cb, face, v[5]);
            vkCmdSetStencilReference(cb, face, v[6]);
        }
    }
    if (!no_frag_state && ss_need(SS_BC, !memcmp(ss.bc, st.blend_color, sizeof ss.bc))) {
        memcpy(ss.bc, st.blend_color, sizeof ss.bc);
        vkCmdSetBlendConstants(cb, st.blend_color);
    }

    // ---- rasterizer (computed above)
    if (ss_need(SS_CULL, ss.cull == cm)) { ss.cull = cm; vkCmdSetCullMode(cb, cm); }
    if (ss_need(SS_FF, ss.ff == ff)) { ss.ff = ff; vkCmdSetFrontFace(cb, ff); }
    if (ss_need(SS_TOPO, ss.topo == tp)) { ss.topo = tp; vkCmdSetPrimitiveTopology(cb, tp); }
    if (ss_need(SS_PRE, ss.pre == pre)) { ss.pre = pre; vkCmdSetPrimitiveRestartEnable(cb, pre); }
    if (ss_need(SS_RD, ss.rd == rd)) { ss.rd = rd; vkCmdSetRasterizerDiscardEnable(cb, rd); }
    if (ss_need(SS_DBE, ss.dbe == (VkBool32)dbe)) { ss.dbe = dbe; vkCmdSetDepthBiasEnable(cb, dbe); }
    if (ss_need(SS_DB, !memcmp(ss.db, dbias, sizeof dbias))) { memcpy(ss.db, dbias, sizeof dbias); vkCmdSetDepthBias(cb, dbias[1], dbias[2], dbias[0]); }

    // ---- textures first (their scales feed the widescreen decision and the rscale table), then the viewport
    float *vp = st.viewport[0];
    float zn = st.depth_range[0][0], zf = st.depth_range[0][1];
    if (dw && zf == 1.0f && zn > 0.03f && zn < 0.05f) dlss_note_camera(pr->vi->cbuf_mask, zn);  // (a world draw: its camera)
    vp_sx = pass_sx; vp_sy = pass_sy; vp_ox = 0; vp_oy = 0;
    // fragment textures are bound before deciding the viewport (tex_sc / tex_wh), rscale depends on the decision:
    // build the vertex set now and the fragment set after the decision (stage_set fills tex_sc for stage 1).
    if (prof) prof_dyn += SDL_GetTicksNS() - prof_td_;
    PROF_T0();
    // (the edge stretch's vertex shader: rscale[0].x = how much wider the window is than the box; .y: how much taller)
    // (the gun's: both as large as it's drawn)
    float vrs0[4] = {gun_vs ? gun_s : tall ? 1 : edge_k, gun_vs ? gun_s : tall ? edge_k : 1, 0, 0};
    VkDescriptorSet vset = stage_set(pr, pr->set_layout[0], 0, 0, pr->vi, edge || gun_vs ? vrs0 : NULL, 0, 0, 0, NULL);
    PROF_ADD(prof_sets);
    VkDescriptorImageInfo fii[64];
    uint64_t prof_tx_ = prof ? SDL_GetTicksNS() : 0;
    for (int i = 0; i < pr->fi->ntex && i < 64; i++) {
        float sc[2]; uint32_t wh[2];
        texture_info(1, pr->fi, i, &fii[i], sc, wh);
        tex_sc[1][i][0] = sc[0]; tex_sc[1][i][1] = sc[1]; tex_wh[1][i][0] = wh[0]; tex_wh[1][i][1] = wh[1];
    }
    if (prof) prof_tex += SDL_GetTicksNS() - prof_tx_;
    if (boxed) {  // (ui_boxed, after begin_pass)
        int pw, ph;
        pass_size(&pw, &ph);
        float u = fminf(pass_sx, pass_sy);
        vp_sx = tall ? u : u * hud_k, vp_sy = tall ? u * hud_k : u;
        vp_ox = (pw - box_rt->width * vp_sx) * 0.5f + (tall ? 0 : hud_dx);
        vp_oy = (ph - box_rt->height * vp_sy) * 0.5f + (tall ? hud_dx : 0);
    }
    {
        // (edge stretch: the viewport is the whole target, the vertex shader puts the box in its middle; fragments
        // and the scissor keep the box's mapping)
        bool ex = edge && !tall, ey = edge && tall;
        float vx = ex ? 0 : vp[0] * vp_sx + vp_ox, vw = ex ? vp[2] * pass_sx : vp[2] * vp_sx;
        float vy = ey ? 0 : vp[1] * vp_sy + vp_oy, vh = ey ? vp[3] * pass_sy : vp[3] * vp_sy;
        // The arm cannon at a field of view of its own (runtime/hle/game.c rt_gun_view_scale): every draw of the gun's
        // group - its depth pre-pass, its colour passes, its effects - has the depth range the game gives that group
        // alone (NCustomRender::construct_depth_range_from_flags, model flag 0x100); its viewport is scaled about its
        // middle, the same picture as a projection at that field of view. (The scissor still clips to the target.)
        // Smaller, its vertex shader does it (gun_vs above).
        if (gun && !gun_vs) {
            float s = gun_s;
            // (within the device's viewport size and bounds: 16384 / +-32768 on most, the spec's least 4096 / +-8192)
            const VkPhysicalDeviceLimits *l = &g_vk.props.limits;
            float big = fmaxf(fabsf(vw), fabsf(vh)), most = fminf((float)l->maxViewportDimensions[0],
                                                                  (float)l->maxViewportDimensions[1]);
            if (s > 1 && big * s > most) s = fmaxf(1, most / big);
            if (s != 1) {
                float nx = vx - vw * (s - 1) * 0.5f, ny = vy - vh * (s - 1) * 0.5f;
                if (nx >= l->viewportBoundsRange[0] && ny >= l->viewportBoundsRange[0] &&
                    nx + vw * s <= l->viewportBoundsRange[1] && ny + vh * s <= l->viewportBoundsRange[1])
                    vx = nx, vy = ny, vw *= s, vh *= s;
            }
        }
        set_viewport(vx, vy, vw, vh, zn, zf);
        if (g_debug_frame) {
            VkRect2D sr = scissor_rect();
            LOG("[draw]   vp %.2f %.2f %.2f %.2f z %.6f %.6f (fs hash %016llx) scissor %d %d %u %u | guest sc %d %d %d %d | pass %ux%u s %.4f %.4f\n",
                vx, vy, vw, vh, zn, zf, (unsigned long long)g_cur_fs_hash, sr.offset.x, sr.offset.y,
                sr.extent.width, sr.extent.height, st.scissor[0][0], st.scissor[0][1], st.scissor[0][2], st.scissor[0][3], pass_w, pass_h,
                vp_sx, vp_sy);
        }
    }
    apply_scissor();
    float rs0[4] = {vp_sx, vp_sy, vp_ox, vp_oy};
    uint64_t prof_t1_ = prof ? SDL_GetTicksNS() : 0;
    VkDescriptorSet fset = stage_set(pr, pr->set_layout[1], 1, 1, pr->fi, rs0, 0, 0, 0, fii);
    if (prof) prof_sets += SDL_GetTicksNS() - prof_t1_;
    VkDescriptorSet sets[3] = {vset, fset, VK_NULL_HANDLE};
    bool gs = pr->has_gs || pr->gs_emul;
    if (gs) sets[2] = stage_set(pr, pr->set_layout[2], 2, 2, pr->gi, NULL, 0, 0, 0, NULL);  // (stage 2: its cbufs)
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, pr->layout, 0, gs ? 3 : 2, sets, 0, NULL);  // (always new sets)
    if (pr->vi->uses_gmem_store) vc_mark_sbufs(0);
    if (pr->fi->uses_gmem_store) vc_mark_sbufs(1);

    uint64_t prof_t2_ = prof ? SDL_GetTicksNS() : 0;
    // ---- indices (copied; the largest index bounds the vertex data copied below)
    uint32_t first = 0, count = (uint32_t)r->x[2], inst, base_inst, max_index = 0;
    int32_t base_vertex = 0;
    VkSpan ib = {0};
    VkIndexType itype_vk = VK_INDEX_TYPE_UINT32;
    uint32_t icount = 0;
    bool use_index = indexed || !native;
    const void *scan_src = NULL;  // deferred index scan (direct index buffer)
    uint32_t scan_isz = 0, scan_restart = 0;
    if (!indexed) {
        first = (uint32_t)r->x[1]; base_inst = (uint32_t)r->x[3]; inst = (uint32_t)r->x[4] ? (uint32_t)r->x[4] : 1;
        count = vertex_limit(&k, mode, first, count);  // (what the bound buffers hold, as on the Switch)
        max_index = first + count;
        if (!native) {
            uint32_t *e = expand_indices(mode, count, NULL, 0, first, &icount);
            ib = vk_transient_copy(e, (uint64_t)icount * 4 + 4, 4);
            free(e);
        }
    } else {
        uint32_t itype = (uint32_t)r->x[1];
        uint64_t iaddr = r->x[3];
        base_vertex = (int32_t)r->x[4];
        base_inst = (uint32_t)r->x[5];
        inst = (uint32_t)r->x[6] ? (uint32_t)r->x[6] : 1;
        const void *src = (const void *)(uintptr_t)iaddr;
        uint32_t restart = st.prim_restart ? st.restart_index : 0xFFFFFFFFu;
        if (native && itype != 0) {
            uint32_t isz = itype == 1 ? 2 : 4;
            itype_vk = itype == 1 ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32;
            icount = count;
            if (iaddr % isz == 0 && guest_direct(iaddr, (uint64_t)count * isz, &ib.buf, &ib.off)) {
                scan_src = src; scan_isz = isz; scan_restart = restart;  // max_index only if a stream gets copied
            } else {
                ib = vk_transient_copy(src, (uint64_t)count * isz + 4, 4);
                if (isz == 2) { const uint16_t *s = src; for (uint32_t i = 0; i < count; i++) if (s[i] > max_index && s[i] != (uint16_t)restart) max_index = s[i]; }
                else { const uint32_t *s = src; for (uint32_t i = 0; i < count; i++) if (s[i] > max_index && s[i] != restart) max_index = s[i]; }
            }
        } else if (native) {  // 8-bit indices: widen to 16
            ib = vk_transient((uint64_t)count * 2 + 4, 4);
            uint16_t *w = ib.ptr;
            const uint8_t *s = src;
            for (uint32_t i = 0; i < count; i++) { w[i] = s[i] == 0xFF && st.prim_restart ? 0xFFFF : s[i]; if (s[i] > max_index && w[i] != 0xFFFF) max_index = s[i]; }
            itype_vk = VK_INDEX_TYPE_UINT16;
            icount = count;
        } else {
            uint32_t *e = expand_indices(mode, count, src, (int)itype, 0, &icount);
            for (uint32_t i = 0; i < icount; i++) if (e[i] > max_index) max_index = e[i];
            ib = vk_transient_copy(e, (uint64_t)icount * 4 + 4, 4);
            free(e);
        }
        if (!scan_src) {
            max_index += 1;
            if (base_vertex > 0) max_index += (uint32_t)base_vertex;
        }
    }
    if (hud_split.idx) {  // (drawn in parts: the triangles regrouped - the same vertices)
        icount = hud_split.n[0] + hud_split.n[1] + hud_split.n[2];
        ib = vk_transient_copy(hud_split.idx, (uint64_t)icount * 4 + 4, 4);
        itype_vk = VK_INDEX_TYPE_UINT32;
        use_index = true;
    }
    if (use_index && ss_need(SS_IB, ss.ib == ib.buf && ss.io == ib.off && ss.it == itype_vk)) {
        ss.ib = ib.buf; ss.io = ib.off; ss.it = itype_vk;
        vkCmdBindIndexBuffer(cb, ib.buf, ib.off, itype_vk);
    }

    // ---- vertex streams: the range this draw can read, copied once per submission
    for (int s = 0; s < 17; s++) {
        if (!(k.used_streams & (1u << s))) continue;
        VkSpan sp;
        if (s == ZERO_BINDING) {
            static const float zero[4] = {0, 0, 0, 1};
            sp = vk_transient_copy(zero, 16, 16);
        } else {
            Range v = st.vbuf[s];
            VkBuffer dbuf;
            VkDeviceSize doff;
            if (v.addr && v.size && guest_direct(v.addr, v.size, &dbuf, &doff)) {
                if (ss_on && (ss.vb_known >> s & 1) && ss.vb[s] == dbuf && ss.vo[s] == doff) continue;
                ss.vb[s] = dbuf; ss.vo[s] = doff; ss.vb_known |= 1u << s;
                vkCmdBindVertexBuffers(cb, (uint32_t)s, 1, &dbuf, &doff);
                continue;
            }
            if (scan_src) {  // copying after all: the index scan bounds the copy
                if (scan_isz == 2) { const uint16_t *q = scan_src; for (uint32_t i = 0; i < icount; i++) if (q[i] > max_index && q[i] != (uint16_t)scan_restart) max_index = q[i]; }
                else { const uint32_t *q = scan_src; for (uint32_t i = 0; i < icount; i++) if (q[i] > max_index && q[i] != scan_restart) max_index = q[i]; }
                max_index += 1;
                if (base_vertex > 0) max_index += (uint32_t)base_vertex;
                scan_src = NULL;
            }
            uint64_t stride = k.stride[s], need;
            if (!stride) need = 256;
            else if (k.divisor[s]) need = ((uint64_t)base_inst + inst + k.divisor[s] - 1) / k.divisor[s] * stride + 256;
            else need = (uint64_t)max_index * stride + 256;
            if (v.size && need > v.size) need = v.size;
            if (!v.addr) { static const uint8_t zero[256]; sp = vk_transient_copy(zero, 256, 16); }
            else sp = guest_copy(v.addr, need ? need : 16);
        }
        VkDeviceSize off = sp.off;
        if (ss_on && (ss.vb_known >> s & 1) && ss.vb[s] == sp.buf && ss.vo[s] == off) continue;
        ss.vb[s] = sp.buf; ss.vo[s] = off; ss.vb_known |= 1u << s;
        vkCmdBindVertexBuffers(cb, (uint32_t)s, 1, &sp.buf, &off);
    }

    if (prof) prof_vtx += SDL_GetTicksNS() - prof_t2_;
    // ---- draw
    if (hud_split.idx || hud_split.inst_side) {  // in parts, each with the box at its side (fragments told where: rscale row 0)
        float ox = vp_ox, oy = vp_oy;
        for (uint32_t s = 0, at = 0, n; hud_split.idx ? s < 3 : at < inst; at += n, s++) {
            int side = hud_split.idx ? (int)s - 1 : hud_split.inst_side[at];
            if (hud_split.idx) n = hud_split.n[s];
            else for (n = 1; at + n < inst && hud_split.inst_side[at + n] == side; n++) {}  // (instances of one side)
            if (!n) continue;
            if (tall) vp_oy = oy + side * hud_far;
            else vp_ox = ox + side * hud_far;
            set_viewport(vp[0] * vp_sx + vp_ox, vp[1] * vp_sy + vp_oy, vp[2] * vp_sx, vp[3] * vp_sy, zn, zf);
            apply_scissor();
            if (pr->fi->uses_rscale) {
                float prs0[4] = {vp_sx, vp_sy, vp_ox, vp_oy};
                VkDescriptorSet ps = !side ? fset : stage_set(pr, pr->set_layout[1], 1, 1, pr->fi, prs0, 0, 0, 0, fii);
                vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, pr->layout, 1, 1, &ps, 0, NULL);
            }
            if (hud_split.idx) vkCmdDrawIndexed(cb, n, inst, at, base_vertex, base_inst);
            else if (!use_index) vkCmdDraw(cb, count, n, first, base_inst + at);
            else vkCmdDrawIndexed(cb, icount, n, 0, base_vertex, base_inst + at);
        }
        vp_ox = ox, vp_oy = oy;
        free(hud_split.idx);
        free(hud_split.inst_side);
    } else if (!use_index) vkCmdDraw(cb, count, inst, first, base_inst);
    else vkCmdDrawIndexed(cb, icount, inst, 0, base_vertex, base_inst);
    stat_draws++;
    cum_draws++;
    if (g_gpuprof_frame && gp_n) {
        if (!gp_draws[gp_n - 1]) {  // first draw of the row: its fragment shader hash
            size_t l = strlen(gp_label[gp_n - 1]);
            snprintf(gp_label[gp_n - 1] + l, sizeof gp_label[0] - l, ", first fs %016llx (code %llx)", (unsigned long long)g_cur_fs_hash, (unsigned long long)g_cur_fs_addr);
        }
        gp_draws[gp_n - 1]++;
    }
}

// (debug) a GPU-written 3D texture's texels, raw (LARECOMP_DUMP_3D in a debug frame)
static void dump_gpu_3d(const TexBackend *b, uint32_t bpp, const char *path) {
    vk_end_pass();
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    uint64_t size = (uint64_t)b->width * b->height * b->depth * bpp;
    VkSpan out = vk_readback(size);
    VkBufferImageCopy c = {.bufferOffset = out.off, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                           .imageExtent = {b->width, b->height, b->depth}};
    vkCmdCopyImageToBuffer(cb, b->image, VK_IMAGE_LAYOUT_GENERAL, out.buf, 1, &c);
    renderer_flush();
    FILE *f = fopen(path, "wb");
    if (f) { fwrite(out.ptr, 1, size, f); fclose(f); }
    LOG("[draw]     GPU texels -> %s (%llu bytes)\n", path, (unsigned long long)size);
}

// (debug) every layer and level of a cube / array image, tightly packed (layer-major, then level): the reflection
// probe's faces and mips, read back in the debug frame with LARECOMP_DUMP_3D
static void dump_gpu_layers(const TexBackend *b, uint32_t bpp, const char *path) {
    vk_end_pass();
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    uint64_t size = 0;
    for (uint32_t l = 0; l < b->levels; l++) size += (uint64_t)level_extent(b->width, l) * level_extent(b->height, l) * bpp;
    size *= b->layers;
    VkSpan out = vk_readback(size);
    uint64_t off = 0;
    for (uint32_t ly = 0; ly < b->layers; ly++)
        for (uint32_t l = 0; l < b->levels; l++) {
            uint32_t w = level_extent(b->width, l), h = level_extent(b->height, l);
            VkBufferImageCopy c = {.bufferOffset = out.off + off, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, l, ly, 1},
                                   .imageExtent = {w, h, 1}};
            vkCmdCopyImageToBuffer(cb, b->image, VK_IMAGE_LAYOUT_GENERAL, out.buf, 1, &c);
            off += (uint64_t)w * h * bpp;
        }
    renderer_flush();
    FILE *f = fopen(path, "wb");
    if (f) { fwrite(out.ptr, 1, size, f); fclose(f); }
    LOG("[draw]     GPU layers x levels -> %s (%u x %u, %llu bytes)\n", path, b->layers, b->levels, (unsigned long long)size);
}

static void debug_draw(Prog *pr, CmdRec *r, bool indexed) {
    LOG("[draw] %s inst %llu mode %llu count %llu prog vs=%llx fs=%llx | vs cb %#x fs cb %#x | rt %d", indexed ? "e" : "a",
        (unsigned long long)(indexed ? r->x[6] : r->x[4]), (unsigned long long)r->x[0], (unsigned long long)r->x[2],
        (unsigned long long)st.program->stages[0].code_addr, (unsigned long long)st.program->stages[1].code_addr,
        pr->vi->cbuf_mask, pr->fi->cbuf_mask, st.rt.ncolor);
    if ((st.program->stage_mask & 0x1C) && !pr->vkey.layer_attr && !pr->has_gs && !pr->gs_emul)  // geometry / tessellation: not translated
        LOG(" [UNSUPPORTED gs=%llx tcs=%llx tes=%llx]", (unsigned long long)st.program->stages[2].code_addr,
            (unsigned long long)st.program->stages[3].code_addr, (unsigned long long)st.program->stages[4].code_addr);
    for (int i = 0; i < st.rt.ncolor; i++)
        if (st.rt.color[i]) LOG(" %ux%u/f%#x %p", st.rt.color[i]->width, st.rt.color[i]->height, st.rt.color[i]->format, (void *)st.rt.color[i]);
    if (st.rt.depth) LOG(" d%#x %p", st.rt.depth->format, (void *)st.rt.depth);
    LOG(" | vp %.0f %.0f %.0f %.0f | attrs %#x blend %#x ds %02x%02x%02x poly %02x%02x chmask %08x%s\n", st.viewport[0][0], st.viewport[0][1],
        st.viewport[0][2], st.viewport[0][3], pr->vi->attr_mask, st.color_state[0], st.ds[0], st.ds[1], st.ds[2], st.poly[0], st.poly[1],
        st.channel_mask, st.raster_discard ? " RASTERIZER-DISCARD" : "");
    if (st.color_state[0] & 1) {  // blending on target 0: its state (target, src/dst color, src/dst alpha, eq color/alpha, advanced)
        const uint8_t *bl = st.blend[0];
        LOG("[draw]   blend0: %u | c %u %u a %u %u | eq %u %u | adv %u\n", bl[0], bl[1], bl[2], bl[3], bl[4], bl[5], bl[6], bl[7]);
    }
    if (pr->vi->attr_mask) {  // vertex attributes: NVN format, stream, offset
        LOG("[draw]   attrs:");
        for (int i = 0; i < 32; i++) {
            if (!(pr->vi->attr_mask & (1u << i))) continue;
            uint32_t a = i < st.nattrib ? st.attrib[i] : 0;
            LOG(" %d=f%#x/s%u+%u", i, a & 0xFF, (a >> 8) & 0x1F, a >> 13);
        }
        for (int s = 0; s < st.nstream && s < 16; s++)  // (the streams: stride, buffer)
            if (st.stream[s][0]) LOG(" | stream %d stride %u at %llx+%llx", s, st.stream[s][0],
                                     (unsigned long long)st.vbuf[s].addr, (unsigned long long)st.vbuf[s].size);
        LOG("\n");
    }
    for (int i = 0; i < 16; i++)  // storage buffers (LDG / STG through the driver table): where, and the heap window
        if (st.sbuf[0][i].addr || st.sbuf[1][i].addr)
            LOG("[draw]   sbuf%d: vs %llx+%llu fs %llx+%llu (gmem window %llx+%llx)\n", i,
                (unsigned long long)st.sbuf[0][i].addr, (unsigned long long)st.sbuf[0][i].size,
                (unsigned long long)st.sbuf[1][i].addr, (unsigned long long)st.sbuf[1][i].size,
                (unsigned long long)(HEAP_BASE + gmem_base), (unsigned long long)gmem_size);
    const char *dd = getenv("LARECOMP_DUMP_DRAW");  // (test) <count>: that draw's indices, vertex streams and vertex
    if (dd && strtoull(dd, NULL, 10) == r->x[2]) {   // cbufs, as build/draw_<count>_*.bin (+ .txt: what they are)
        char path[160];
        snprintf(path, sizeof path, "build/draw_%llu.txt", (unsigned long long)r->x[2]);
        FILE *f = fopen(path, "w");
        if (f) {
            fprintf(f, "mode %llu count %llu indexed %d itype %llu base_vertex %lld\n", (unsigned long long)r->x[0],
                    (unsigned long long)r->x[2], indexed, indexed ? (unsigned long long)r->x[1] : 0ull,
                    indexed ? (long long)(int32_t)r->x[4] : 0ll);
            for (int i = 0; i < 32; i++)
                if (pr->vi->attr_mask & (1u << i)) {
                    uint32_t a = i < st.nattrib ? st.attrib[i] : 0;
                    fprintf(f, "attr %d fmt %#x stream %u offset %u\n", i, a & 0xFF, (a >> 8) & 0x1F, a >> 13);
                }
            for (int s = 0; s < 4; s++)
                if (st.vbuf[s].addr) fprintf(f, "stream %d stride %u size %llu\n", s, s < st.nstream ? st.stream[s][0] : 0,
                                             (unsigned long long)st.vbuf[s].size);
            for (int c = 3; c < 18; c++)
                if (((pr->vi->cbuf_mask >> c) & 1) && st.ubuf[0][c - 3].addr)
                    fprintf(f, "cbuf %d size %u\n", c, (unsigned)st.ubuf[0][c - 3].size);
            fclose(f);
        }
        uint64_t isz = !indexed ? 0 : r->x[1] == 0 ? 1 : r->x[1] == 1 ? 2 : 4;
        if (indexed && (f = (snprintf(path, sizeof path, "build/draw_%llu_idx.bin", (unsigned long long)r->x[2]), fopen(path, "wb"))))
            fwrite((const void *)(uintptr_t)r->x[3], isz, r->x[2], f), fclose(f);
        for (int s = 0; s < 4; s++)
            if (st.vbuf[s].addr && (f = (snprintf(path, sizeof path, "build/draw_%llu_vb%d.bin", (unsigned long long)r->x[2], s), fopen(path, "wb"))))
                fwrite((const void *)(uintptr_t)st.vbuf[s].addr, 1, st.vbuf[s].size, f), fclose(f);
        for (int c = 3; c < 18; c++)
            if (((pr->vi->cbuf_mask >> c) & 1) && st.ubuf[0][c - 3].addr &&
                (f = (snprintf(path, sizeof path, "build/draw_%llu_cb%d.bin", (unsigned long long)r->x[2], c), fopen(path, "wb"))))
                fwrite((const void *)(uintptr_t)st.ubuf[0][c - 3].addr, 1, st.ubuf[0][c - 3].size, f), fclose(f);
    }
    if (getenv("LARECOMP_DEBUG_DATA")) {  // vertex streams 0-1 and fragment cbufs: the first floats
        for (int s = 0; s < 4; s++) {  // (the first 32 words, as floats and as raw bits: some attributes carry integers)
            if (!st.vbuf[s].addr) continue;
            const float *v = (const float *)(uintptr_t)st.vbuf[s].addr;
            LOG("[draw]   vbuf%d %llx size %llu stride %u divisor %u:", s, (unsigned long long)st.vbuf[s].addr,
                (unsigned long long)st.vbuf[s].size, s < st.nstream ? st.stream[s][0] : 0, s < st.nstream ? st.stream[s][1] : 0);
            for (int k = 0; k < 32; k++) LOG(" %.4g", v[k]);
            LOG("\n[draw]   vbuf%d bits:", s);
            for (int k = 0; k < 32; k++) LOG(" %08x", ((const uint32_t *)v)[k]);
            LOG("\n");
        }
        // (hardware cbuf c is st.ubuf[stage][c - 3]: 0 is the driver table, 1 the shader's constants - cbuf_info)
        for (int c = 3; c < 18; c++) {  // vertex cbufs: the same, as integers (the fog writer's grid sizes)
            if (!((pr->vi->cbuf_mask >> c) & 1) || !st.ubuf[0][c - 3].addr) continue;
            const uint32_t *u = (const uint32_t *)(uintptr_t)st.ubuf[0][c - 3].addr;
            LOG("[draw]   vcb%d %llx size %u:", c, (unsigned long long)st.ubuf[0][c - 3].addr, (unsigned)st.ubuf[0][c - 3].size);
            for (int k = 0; k < 32 && k * 4 < (int)st.ubuf[0][c - 3].size; k++) LOG(" %#x", u[k]);
            LOG("\n");
        }
        for (int c = 3; c < 18; c++) {
            if (!((pr->fi->cbuf_mask >> c) & 1) || !st.ubuf[1][c - 3].addr) continue;
            const float *u = (const float *)(uintptr_t)st.ubuf[1][c - 3].addr;
            LOG("[draw]   fcb%d %llx size %u:", c, (unsigned long long)st.ubuf[1][c - 3].addr, (unsigned)st.ubuf[1][c - 3].size);
            for (int k = 0; k < 96 && k * 4 < (int)st.ubuf[1][c - 3].size; k++) LOG(" %.6g", u[k]);
            LOG("\n");
        }
    }
    for (int i = 0; i < pr->vi->ntex && i < 64; i++) {  // vertex textures (the same, shorter)
        NvnTexture *t = shader_texture_object(0, &pr->vi->tex[i]);
        const TexBackend *b = t ? (const TexBackend *)t->backend : NULL;
        if (!t) { LOG("[draw]   vtex%d: none\n", i); continue; }
        LOG("[draw]   vtex%d: %p @%llx %ux%u f%#x flags %#x -> %ux%u scale %.4f%s (target %u, %s)\n", i, (void *)t,
            (unsigned long long)t->addr, t->width, t->height, t->format, t->flags, b ? b->width : 0, b ? b->height : 0,
            b ? b->sx : 0, b && b->scalable ? " scalable" : "", t->target, b && b->gpu_owned ? "gpu" : "uploaded");
        if (b && b->gpu_owned && b->image && t->layout.fmt && getenv("LARECOMP_DUMP_3D")) {  // (debug) its texels too
            char path[160];
            snprintf(path, sizeof path, "build/gpuv_%ux%ux%u_f%x.bin", b->width, b->height, b->depth, t->format);
            dump_gpu_3d(b, t->layout.fmt->bpb, path);
        }
    }
    for (int i = 0; i < pr->fi->ntex && i < 64; i++) {  // fragment textures: guest size / format, allocation, scale
        NvnTexture *t = shader_texture_object(1, &pr->fi->tex[i]);
        const TexBackend *b = t ? (const TexBackend *)t->backend : NULL;
        if (!t) { LOG("[draw]   tex%d: none\n", i); continue; }
        LOG("[draw]   tex%d: %p @%llx %ux%u f%#x flags %#x lv %u -> %ux%u scale %.4f %.4f%s (target %u depth %u levels %u, image depth %u, %s, refs %d)\n",
            i, (void *)t, (unsigned long long)t->addr, t->width, t->height, t->format, t->flags, b ? b->levels : 0, b ? b->width : 0,
            b ? b->height : 0, b ? b->sx : 0, b ? b->sy : 0, b && b->scalable ? " scalable" : "", t->target, t->depth, t->levels,
            b ? b->depth : 0, b && b->gpu_owned ? "gpu" : "uploaded", b ? b->refs : 0);
        if (t->target == 1 && t->width == 646 && t->height == 32 && b && b->gpu_owned && getenv("LARECOMP_DUMP_3D") &&
            t->layout.fmt) {  // (debug) MPR's light table
            static int once;
            if (!once++) dump_gpu_3d(b, t->layout.fmt->bpb, "build/lighttable_646x32.bin");
        }
        if (t->target == 8 && b && b->layers == 6 && getenv("LARECOMP_DUMP_3D") && t->layout.fmt && t->layout.fmt->bw == 1) {
            char path[160];
            snprintf(path, sizeof path, "build/cube_%ux%u_f%x_%s_%llx.bin", b->width, b->height, t->format,
                     b->gpu_owned ? "gpu" : "up", (unsigned long long)t->addr);
            dump_gpu_layers(b, t->layout.fmt->bpb, path);
        }
        if (t->target == 2 && b && b->gpu_owned && b->depth > 1 && getenv("LARECOMP_DUMP_3D") && t->layout.fmt) {
            char path[160];
            snprintf(path, sizeof path, "build/gpu3d_%ux%ux%u_f%x.bin", b->width, b->height, b->depth, t->format);
            dump_gpu_3d(b, t->layout.fmt->bpb, path);
        } else if (t->target == 2 && (t->addr || (b && b->sparse)) && getenv("LARECOMP_DUMP_3D")) {  // (debug) a 3D texture's guest memory, raw
            char path[160];
            snprintf(path, sizeof path, "build/tex3d_%llx_%ux%ux%u_f%x.bin", (unsigned long long)(t->addr ? t->addr : (uintptr_t)t), t->width, t->height,
                     t->depth, t->format);
            FILE *f = fopen(path, "wb");
            if (f) { fwrite(t->addr ? (const void *)(uintptr_t)t->addr : (const void *)b->sparse, 1, (size_t)tegra_total_size(&t->layout), f); fclose(f); }
            LOG("[draw]     dumped %s (%llu bytes, bh %u bd %u)\n", path, (unsigned long long)tegra_total_size(&t->layout),
                t->layout.block_height_log2, t->layout.block_depth_log2);
        }
        {   // (debug) LARECOMP_DUMP_TEX=<w>x<h> (textures.c dumps their uploads): a sampled texture that size, its guest
            // memory now and the GPU's copy - set against the upload, a texture the GPU holds stale
            static int dw = -1, dh;
            if (dw < 0 && !(getenv("LARECOMP_DUMP_TEX") && sscanf(getenv("LARECOMP_DUMP_TEX"), "%dx%d", &dw, &dh) == 2)) dw = 0;
            if (dw && b && t->addr && (int)t->width == dw && (int)t->height == dh) {
                mkdir("build/texdump", 0755);
                char path[160];
                snprintf(path, sizeof path, "build/texdump/draw_%llx_f%x.raw", (unsigned long long)t->addr, t->format);
                FILE *f = fopen(path, "wb");
                if (f) { fwrite((const void *)(uintptr_t)t->addr, 1, (size_t)tegra_total_size(&t->layout), f); fclose(f); }
                snprintf(path, sizeof path, "build/texdump/draw_%llx_f%x_gpu.png", (unsigned long long)t->addr, t->format);
                renderer_save_texture_tex((TexBackend *)b, path);
                LOG("[draw]     dumped build/texdump/draw_%llx_f%x.raw (%llu bytes) and its GPU copy\n",
                    (unsigned long long)t->addr, t->format, (unsigned long long)tegra_total_size(&t->layout));
            }
        }
        if (b && getenv("LARECOMP_DEBUG_SAMPLED")) {  // (debug) each sampled texture as the draw sees it
            static int nsaved;
            char path[128];
            snprintf(path, sizeof path, "build/sampled_%03d_tex%d.png", nsaved++, i);
            renderer_save_texture_tex((TexBackend *)b, path);
        }
        {   // its sampler (the handle's upper bits index the sampler pool) and the pool entry's view
            ShaderTexture *stx = &pr->fi->tex[i];
            uint64_t h = shader_tex_handle(1, stx);
            uint32_t tic = h & 0xFFFFF, tsc = (uint32_t)(h >> 20) & 0xFFF;
            if (h && st.spool && tsc < (uint32_t)st.spool->count) {
                const NvnSamplerDesc *sd = &((NvnSamplerDesc *)st.spool->entries)[tsc];
                LOG("[draw]     sampler %u: filter %u/%u wrap %u %u %u compare %u/%u lod %.2f..%.2f bias %.2f aniso %.1f reduction %u\n",
                    tsc, sd->min_filter, sd->mag_filter, sd->wrap[0], sd->wrap[1], sd->wrap[2], sd->compare_mode,
                    sd->compare_func, sd->lod_min, sd->lod_max, sd->lod_bias, sd->max_aniso, sd->reduction);
            }
            if (h && st.tpool && tic < (uint32_t)st.tpool->count) {
                const NvnTexEntry *e = &((NvnTexEntry *)st.tpool->entries)[tic];
                if (e->has_view)
                    LOG("[draw]     view: set %#x levels %u+%u layers %u+%u format %#x target %u swizzle %u %u %u %u\n", e->view.setmask,
                        e->view.base_level, e->view.num_levels, e->view.min_layer, e->view.num_layers, e->view.format,
                        e->view.target, e->view.swizzle[0], e->view.swizzle[1], e->view.swizzle[2], e->view.swizzle[3]);
            }
        }
    }
}

// ================================================================== texture copies
typedef struct { uint64_t tex; NvnTextureView view; uint8_t has_view; int32_t region[6]; } TexRefRec;

static void copy_region_dims(NvnTexture *t, const TexRefRec *ref, const FormatInfo **fi, int32_t rg[6], int *level,
                             uint64_t *row, uint64_t *img) {
    *fi = nvn_format_info(t->format);
    memcpy(rg, ref->region, sizeof ref->region);
    if (!rg[3]) rg[3] = (int32_t)t->width;
    if (!rg[4]) rg[4] = (int32_t)t->height;
    if (!rg[5]) rg[5] = 1;
    *level = ref->has_view && (ref->view.setmask & 1) ? ref->view.base_level : 0;
    uint32_t wb = ((uint32_t)rg[3] + (*fi)->bw - 1) / (*fi)->bw, hb = ((uint32_t)rg[4] + (*fi)->bh - 1) / (*fi)->bh;
    *row = st.copy_row_stride ? st.copy_row_stride : (uint64_t)wb * (*fi)->bpb;
    *img = st.copy_image_stride ? st.copy_image_stride : *row * hb;
}

static void copy_buffer_to_texture(uint64_t src, const TexRefRec *dst) {
    snap_reason = "buf2tex"; snapshots_invalidate(NULL);
    NvnTexture *t = (NvnTexture *)(uintptr_t)dst->tex;
    if (!t || !src) return;
    alias_before_write(t, 0, "upload");
    vk_end_pass();
    const FormatInfo *fi;
    int32_t rg[6];
    int level;
    uint64_t row, img;
    copy_region_dims(t, dst, &fi, rg, &level, &row, &img);
    if (!fi || !fi->bpb) return;
    TexBackend *b = vk_tex(t, false);  // prior CPU contents uploaded first
    renderer_mark_gpu_owned(t);
    if (b->aspect == (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)) return;
    if (b->astc_bw) {  // (blocks would need the CPU decode: not seen in the game yet)
        static int nlog;
        if (nlog++ < 5) LOG("[vk] buffer -> ASTC texture copy skipped (%ux%u)\n", t->width, t->height);
        return;
    }
    bool array = b->layers > 1 && b->depth == 1;
    uint32_t hb = ((uint32_t)rg[4] + fi->bh - 1) / fi->bh, wb = ((uint32_t)rg[3] + fi->bw - 1) / fi->bw;
    uint32_t out_bpb = fi->bpb == 3 ? 4 : fi->bpb;
    uint32_t nz = (uint32_t)rg[5];
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    uint64_t out_row = (uint64_t)wb * out_bpb;
    VkSpan s = vk_transient(out_row * hb * nz, 16);
    for (uint32_t z = 0; z < nz; z++)
        for (uint32_t y = 0; y < hb; y++) {
            const uint8_t *sr = (const uint8_t *)(uintptr_t)(src + (uint64_t)z * img + (uint64_t)y * row);
            uint8_t *dr = (uint8_t *)s.ptr + ((uint64_t)z * hb + y) * out_row;
            if (out_bpb == fi->bpb) memcpy(dr, sr, out_row);
            else for (uint32_t x = 0; x < wb; x++) { memcpy(dr + x * 4, sr + x * 3, 3); dr[x * 4 + 3] = 255; }
        }
    VkBufferImageCopy c = {.bufferOffset = s.off, .bufferRowLength = wb * fi->bw, .bufferImageHeight = hb * fi->bh,
                           .imageSubresource = {b->aspect & VK_IMAGE_ASPECT_DEPTH_BIT ? VK_IMAGE_ASPECT_DEPTH_BIT : b->aspect,
                                                (uint32_t)level, array ? (uint32_t)rg[2] : 0, array ? nz : 1},
                           .imageOffset = {rg[0], rg[1], array ? 0 : rg[2]},
                           .imageExtent = {(uint32_t)rg[3], (uint32_t)rg[4], array ? 1 : nz}};
    vkCmdCopyBufferToImage(cb, s.buf, b->image, VK_IMAGE_LAYOUT_GENERAL, 1, &c);
}

static void copy_texture_to_buffer(const TexRefRec *src, uint64_t dst) {
    NvnTexture *t = (NvnTexture *)(uintptr_t)src->tex;
    if (!t || !dst || dst < HEAP_BASE) return;
    t = alias_read(t);
    vk_end_pass();
    const FormatInfo *fi;
    int32_t rg[6];
    int level;
    uint64_t row, img;
    copy_region_dims(t, src, &fi, rg, &level, &row, &img);
    if (!fi || !fi->bpb || fi->bpb == 3 || row % fi->bpb) return;
    TexBackend *b = vk_tex(t, false);
    vk_tex_whole(b);
    float tsx, tsy;
    renderer_texture_scale(t, &tsx, &tsy);
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    VkImage srcimg = b->image;
    VmaAllocation small_mem = NULL;
    if ((tsx != 1 || tsy != 1 || b->hdr) && level == 0 && !renderer_format_is_depth(t->format)) {
        // the CPU expects guest-sized texels: filter the scaled allocation down first (and in the guest's format: a
        // target made RGBA16F for HDR, textures.c hdr_target)
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D,
                                .format = b->hdr ? vk_format(t->format) : b->format,
                                .extent = {t->width, t->height, 1}, .mipLevels = 1, .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT,
                                .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &srcimg, &small_mem, NULL));
        vk_image_init_layout(cb, srcimg, VK_IMAGE_ASPECT_COLOR_BIT);
        VkImageBlit bl = {.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .srcOffsets = {{0, 0, 0}, {(int32_t)b->width, (int32_t)b->height, 1}},
                          .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstOffsets = {{0, 0, 0}, {(int32_t)t->width, (int32_t)t->height, 1}}};
        vkCmdBlitImage(cb, b->image, VK_IMAGE_LAYOUT_GENERAL, srcimg, VK_IMAGE_LAYOUT_GENERAL, 1, &bl, VK_FILTER_LINEAR);
        vk_full_barrier(cb);
    }
    bool array = b->layers > 1 && b->depth == 1;
    uint32_t nz = (uint32_t)rg[5];
    uint64_t total = img * nz;
    static int sync_rb = -1;
    if (sync_rb < 0) sync_rb = getenv("LARECOMP_VK_SYNC_READBACK") != NULL;
    Readback r = {0};
    VkSpan out;
    if (!sync_rb && total <= (16ull << 20)) {  // (a readback buffer of its own: rb_complete)
        if (rb_n == RB_MAX) {  // (the oldest one first)
            if (rb_q[0].seq > submit_seq) renderer_submit();
            wait_why = "readbacks full";
            vk_wait_seq(rb_q[0].seq);
        }
        pthread_mutex_lock(&rb_lock);
        for (int i = 0; i < rb_nspare; i++)
            if (rb_spare[i].cap >= total) { r = rb_spare[i]; rb_spare[i] = rb_spare[--rb_nspare]; break; }
        pthread_mutex_unlock(&rb_lock);
        if (!r.buf) {
            r.cap = total < 65536 ? 65536 : (total + 65535) & ~65535ull;
            VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = r.cap, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT};
            VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
                                          .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
            VmaAllocationInfo info;
            VK_CHECK(vmaCreateBuffer(g_vk.vma, &bi, &ai, &r.buf, &r.mem, &info));
            r.ptr = info.pMappedData;
        }
        out = (VkSpan){r.buf, 0, r.ptr};
    } else {
        out = vk_readback(total);
    }
    VkBufferImageCopy c = {.bufferOffset = out.off, .bufferRowLength = (uint32_t)(row / fi->bpb) * fi->bw,
                           .bufferImageHeight = (uint32_t)(img / row) * fi->bh,
                           .imageSubresource = {b->aspect & VK_IMAGE_ASPECT_DEPTH_BIT ? VK_IMAGE_ASPECT_DEPTH_BIT : b->aspect,
                                                (uint32_t)level, array ? (uint32_t)rg[2] : 0, array ? nz : 1},
                           .imageOffset = {rg[0], rg[1], array ? 0 : rg[2]},
                           .imageExtent = {(uint32_t)rg[3], (uint32_t)rg[4], array ? 1 : nz}};
    vkCmdCopyImageToBuffer(cb, srcimg, VK_IMAGE_LAYOUT_GENERAL, out.buf, 1, &c);
    if (r.buf) {  // written to guest memory once this submission is done
        r.seq = vk_pending_seq();
        r.dst = dst;
        r.size = total;
        r.img = small_mem ? srcimg : VK_NULL_HANDLE;
        r.img_mem = small_mem;
        pthread_mutex_lock(&rb_lock);
        rb_q[rb_n++] = r;
        pthread_mutex_unlock(&rb_lock);
        return;
    }
    wait_why = "texture -> buffer readback";
    renderer_flush();  // the CPU may read the result right after the fence
    memcpy((void *)(uintptr_t)dst, out.ptr, total);
    if (small_mem) vmaDestroyImage(g_vk.vma, srcimg, small_mem);
}

static void copy_texture(const TexRefRec *src, const TexRefRec *dst, uint64_t flags) {
    snap_reason = "tex2tex"; snapshots_invalidate(NULL);
    NvnTexture *st_ = (NvnTexture *)(uintptr_t)src->tex, *dt = (NvnTexture *)(uintptr_t)dst->tex;
    if (!st_ || !dt) return;
    vk_end_pass();
    if (dl_on == 2) renderer_flush();  // (LARECOMP_VK_DEVLOST_TRACE=2: each copy its own submission, waited on)
    gp_mark(vk_cmd(), "copy texture %ux%u -> %ux%u", st_->width, st_->height, dt->width, dt->height);
    dl_note("copy texture %ux%u f%#x -> %ux%u f%#x (%p -> %p)", st_->width, st_->height, st_->format, dt->width, dt->height,
            dt->format, (void *)st_, (void *)dt);
    TexBackend *s = vk_tex(st_, false), *d = vk_tex(dt, true);
    vk_tex_whole(s);
    renderer_mark_gpu_owned(dt);
    if (renderer_texture_presented(dt) && st_->width == dt->width && st_->height == dt->height) renderer_texture_mark_presented(st_);
    renderer_texture_first_write(dt);
    renderer_texture_level_fresh(dt);
    const int32_t *sr = src->region, *dr = dst->region;
    float ssx, ssy, dsx, dsy;
    renderer_texture_scale(st_, &ssx, &ssy);
    renderer_texture_scale(dt, &dsx, &dsy);
    int sx0 = (int)lroundf(sr[0] * ssx), sy0 = (int)lroundf(sr[1] * ssy);
    int dx0 = (int)lroundf(dr[0] * dsx), dy0 = (int)lroundf(dr[1] * dsy);
    int sw = sr[3] ? (int)lroundf(sr[3] * ssx) : (int)s->width, sh = sr[4] ? (int)lroundf(sr[4] * ssy) : (int)s->height;
    int dw = dr[3] ? (int)lroundf(dr[3] * dsx) : (int)d->width, dh = dr[4] ? (int)lroundf(dr[4] * dsy) : (int)d->height;
    uint32_t slv = src->has_view && (src->view.setmask & 1) ? src->view.base_level : 0;
    uint32_t dlv = dst->has_view && (dst->view.setmask & 1) ? dst->view.base_level : 0;
    uint32_t sly = src->has_view && (src->view.setmask & 2) ? src->view.min_layer : 0;
    uint32_t dly = dst->has_view && (dst->view.setmask & 2) ? dst->view.min_layer : 0;
    if (slv >= s->levels || dlv >= d->levels || sly >= s->layers || dly >= d->layers) return;
    {   // whole-image regions are the level's extent, and every region stays inside its level: scaled allocations
        // (internal resolution below 1x) round guest regions past the edge, and out-of-bounds copies / blits are
        // undefined in Vulkan (garbage that changed every frame on NVIDIA: flicker in the depth pyramid's users)
        int slw = (int)level_extent(s->width, slv), slh = (int)level_extent(s->height, slv);
        int dlw = (int)level_extent(d->width, dlv), dlh = (int)level_extent(d->height, dlv);
        if (!sr[3]) sw = slw - sx0;
        if (!sr[4]) sh = slh - sy0;
        if (!dr[3]) dw = dlw - dx0;
        if (!dr[4]) dh = dlh - dy0;
        if (sx0 + sw > slw) sw = slw - sx0;
        if (sy0 + sh > slh) sh = slh - sy0;
        if (dx0 + dw > dlw) dw = dlw - dx0;
        if (dy0 + dh > dlh) dh = dlh - dy0;
        if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;
    }
    if (g_debug_frame || ct_on())
        LOG("[copytex] %p %ux%u f%#x lv%u (%d,%d %dx%d) [%ux%u] -> %p %ux%u f%#x lv%u (%d,%d %dx%d) [%ux%u] phys (%d,%d %dx%d) -> (%d,%d %dx%d) flags %llx\n",
            (void *)st_, st_->width, st_->height, st_->format, slv, sr[0], sr[1], sr[3], sr[4], s->width, s->height, (void *)dt, dt->width,
            dt->height, dt->format, dlv, dr[0], dr[1], dr[3], dr[4], d->width, d->height, sx0, sy0, sw, sh, dx0, dy0, dw, dh,
            (unsigned long long)flags);
    // two texture objects over one image (textures.c): a copy onto the same texels changes nothing
    if (s == d && slv == dlv && sly == dly && sx0 == dx0 && sy0 == dy0 && sw == dw && sh == dh) return;
    if (copy_opt() && sx0 == 0 && sy0 == 0 && dx0 == 0 && dy0 == 0 && sw == (int)s->width && sh == (int)s->height && dw == (int)d->width &&
        dh == (int)d->height && slv == 0 && dlv == 0 && sly == 0 && dly == 0 && alias_make(st_, dt, s, d)) {
        if (ct_on()) LOG("[ct] alias made %p -> %p\n", (void *)st_, (void *)dt);
        return;
    }
    alias_before_write(dt, 0, "copy dst");
    if (naliases) s = alias_read(st_)->backend;
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    VkImageAspectFlags sa = s->aspect, da = d->aspect;
    if (s->samples > 1 && d->samples == 1 && sw == dw && sh == dh && s->format == d->format && !(sa & VK_IMAGE_ASPECT_DEPTH_BIT)) {
        VkImageResolve rv = {.srcSubresource = {sa, slv, sly, 1}, .srcOffset = {sx0, sy0, 0}, .dstSubresource = {da, dlv, dly, 1},
                             .dstOffset = {dx0, dy0, 0}, .extent = {(uint32_t)sw, (uint32_t)sh, 1}};
        vkCmdResolveImage(cb, s->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &rv);
        return;
    }
    if (s->samples != d->samples) return;
    if (sw == dw && sh == dh && s->format == d->format) {
        VkImageCopy c = {.srcSubresource = {sa, slv, sly, 1}, .srcOffset = {sx0, sy0, 0}, .dstSubresource = {da, dlv, dly, 1},
                         .dstOffset = {dx0, dy0, 0}, .extent = {(uint32_t)sw, (uint32_t)sh, 1}};
        vkCmdCopyImage(cb, s->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &c);
        return;
    }
    // scaled / converting copy: the game builds its depth pyramid this way (nearest), colour copies filter if asked
    bool depth = (sa | da) & (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT);
    if (depth && s->format != d->format) return;
    VkImageBlit bl = {.srcSubresource = {depth ? (sa & VK_IMAGE_ASPECT_DEPTH_BIT ? VK_IMAGE_ASPECT_DEPTH_BIT : sa) : sa, slv, sly, 1},
                      .srcOffsets = {{sx0, sy0, 0}, {sx0 + sw, sy0 + sh, 1}},
                      .dstSubresource = {depth ? (da & VK_IMAGE_ASPECT_DEPTH_BIT ? VK_IMAGE_ASPECT_DEPTH_BIT : da) : da, dlv, dly, 1},
                      .dstOffsets = {{dx0, dy0, 0}, {dx0 + dw, dy0 + dh, 1}}};
    bool linear = (flags & 1) && !depth && !rt_kind(st_->format);
    dl_note("  blit %p lv%u/%u %ux%u (%d,%d %dx%d) -> %p lv%u/%u %ux%u (%d,%d %dx%d) %s", (void *)s->image, slv, s->levels, s->width,
            s->height, sx0, sy0, sw, sh, (void *)d->image, dlv, d->levels, d->width, d->height, dx0, dy0, dw, dh, linear ? "linear" : "nearest");
    vkCmdBlitImage(cb, s->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &bl, linear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST);
}

// ================================================================== present helpers (device.c)
static VkPipelineLayout present_layout;
static VkDescriptorSetLayout present_set_layout;

// fs: present.frag (the window: opaque), copy.frag (a texture's every channel, alpha too: texture mods' dumps)
static VkPipeline present_pipeline_fs(VkFormat fmt, const char *fs) {
    static struct { VkFormat f; const char *fs; VkPipeline p; } cache[8];
    for (int i = 0; i < 8; i++) if (cache[i].p && cache[i].f == fmt && cache[i].fs == fs) return cache[i].p;
    if (!present_layout) {
        VkDescriptorSetLayoutBinding b = {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, NULL};
        VkDescriptorSetLayoutCreateInfo li = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, .bindingCount = 1, .pBindings = &b};
        VK_CHECK(vkCreateDescriptorSetLayout(g_vk.dev, &li, NULL, &present_set_layout));
        // (present.vert's 32 bytes, then present.frag's gamma: one range for both stages, as the OpenGL layer has
        // one block of push constants - runtime/nvn/gl/vkgl_pipe.c)
        VkPushConstantRange r = {VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, 48};
        VkPipelineLayoutCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, .setLayoutCount = 1,
                                         .pSetLayouts = &present_set_layout, .pushConstantRangeCount = 1, .pPushConstantRanges = &r};
        VK_CHECK(vkCreatePipelineLayout(g_vk.dev, &ci, NULL, &present_layout));
    }
    VkPipelineShaderStageCreateInfo stages[2] = {
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_VERTEX_BIT,
         .module = vk_builtin_shader("present.vert"), .pName = "main"},
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
         .module = vk_builtin_shader(fs), .pName = "main"}};
    VkPipelineVertexInputStateCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo ia = {.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                                                 .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
    VkPipelineViewportStateCreateInfo vs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, .viewportCount = 1, .scissorCount = 1};
    VkPipelineRasterizationStateCreateInfo rs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
                                                 .polygonMode = VK_POLYGON_MODE_FILL, .lineWidth = 1};
    VkPipelineMultisampleStateCreateInfo ms = {.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                                               .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT};
    VkPipelineColorBlendAttachmentState cba = {.colorWriteMask = 0xF};
    VkPipelineColorBlendStateCreateInfo cb = {.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO, .attachmentCount = 1,
                                              .pAttachments = &cba};
    VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dy = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO, .dynamicStateCount = 2, .pDynamicStates = dyn};
    VkPipelineRenderingCreateInfo ri = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO, .colorAttachmentCount = 1,
                                        .pColorAttachmentFormats = &fmt};
    VkPipelineDepthStencilStateCreateInfo ds = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkGraphicsPipelineCreateInfo pi = {.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, .pNext = &ri, .stageCount = 2,
                                       .pStages = stages, .pVertexInputState = &vi, .pInputAssemblyState = &ia, .pViewportState = &vs,
                                       .pRasterizationState = &rs, .pMultisampleState = &ms, .pDepthStencilState = &ds,
                                       .pColorBlendState = &cb, .pDynamicState = &dy, .layout = present_layout};
    VkPipeline p;
    VK_CHECK(vkCreateGraphicsPipelines(g_vk.dev, g_vk.pcache, 1, &pi, NULL, &p));
    for (int i = 0; i < 8; i++) if (!cache[i].p) { cache[i].f = fmt; cache[i].fs = fs; cache[i].p = p; break; }
    return p;
}
static VkPipeline present_pipeline(VkFormat fmt) { return present_pipeline_fs(fmt, "present.frag"); }

// Scanout shows the bytes the game wrote: sRGB images are read through a UNORM view (no decode).
static VkFormat raw_format(const TexBackend *b) {
    VkFormat f = b->format == VK_FORMAT_R8G8B8A8_SRGB ? VK_FORMAT_R8G8B8A8_UNORM
               : b->format == VK_FORMAT_B8G8R8A8_SRGB ? VK_FORMAT_B8G8R8A8_UNORM
               // (compressed sRGB - native ASTC, a texture mod's BC - read as stored too: the image is mutable)
               : b->format >= VK_FORMAT_ASTC_4x4_UNORM_BLOCK && b->format <= VK_FORMAT_ASTC_12x12_SRGB_BLOCK &&
                         ((b->format - VK_FORMAT_ASTC_4x4_UNORM_BLOCK) & 1) ? (VkFormat)(b->format - 1)
               : b->format == VK_FORMAT_BC1_RGBA_SRGB_BLOCK || b->format == VK_FORMAT_BC2_SRGB_BLOCK ||
                         b->format == VK_FORMAT_BC3_SRGB_BLOCK || b->format == VK_FORMAT_BC7_SRGB_BLOCK ? (VkFormat)(b->format - 1)
               : b->format;
    return f;
}
static VkImageView raw_view(TexBackend *b) {
    static const VkComponentMapping id = {0};
    return vk_image_view(b, VK_IMAGE_VIEW_TYPE_2D, raw_format(b), 0, 1, 0, 1, id, VK_IMAGE_ASPECT_COLOR_BIT);
}

// ---- post passes (Video tab "Anti-aliasing" / "Upscaler" / "Scaling filter" / "Sharpening"): SMAA 1x at the game
// image's size, then the scaling filter to the image's size in the window when the two differ - AMD FSR 1 (EASU
// upscale, RCAS sharpen), or shaders.c resample.frag's filters (Lanczos for FSR 1's downscales, Area at whole ratios); Bilinear is the
// present's own sampling - then RCAS sharpening at any size when chosen. Each pass: a fullscreen triangle into an RGBA8
// image (gamma-encoded, like the input); up to three inputs (bindings 0-2), sampled linear / clamp.
static VkPipelineLayout post_layout;
static VkDescriptorSetLayout post_set_layout;

static VkPipeline post_pipeline(const char *fs, VkFormat fmt) {
    static struct { const char *fs; VkFormat f; VkPipeline p; } cache[32];
    for (int i = 0; i < 32; i++) if (cache[i].p && !strcmp(cache[i].fs, fs) && cache[i].f == fmt) return cache[i].p;
    if (!post_layout) {
        VkDescriptorSetLayoutBinding b[3];
        for (uint32_t i = 0; i < 3; i++)
            b[i] = (VkDescriptorSetLayoutBinding){i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, NULL};
        VkDescriptorSetLayoutCreateInfo li = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, .bindingCount = 3, .pBindings = b};
        VK_CHECK(vkCreateDescriptorSetLayout(g_vk.dev, &li, NULL, &post_set_layout));
        VkPushConstantRange r = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 128};  // (32 bytes but for motion.frag: 96)
        VkPipelineLayoutCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, .setLayoutCount = 1,
                                         .pSetLayouts = &post_set_layout, .pushConstantRangeCount = 1, .pPushConstantRanges = &r};
        VK_CHECK(vkCreatePipelineLayout(g_vk.dev, &ci, NULL, &post_layout));
    }
    VkPipelineShaderStageCreateInfo stages[2] = {
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_VERTEX_BIT,
         .module = vk_builtin_shader("post.vert"), .pName = "main"},
        {.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
         .module = vk_builtin_shader(fs), .pName = "main"}};
    VkPipelineVertexInputStateCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo ia = {.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                                                 .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
    VkPipelineViewportStateCreateInfo vs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, .viewportCount = 1, .scissorCount = 1};
    VkPipelineRasterizationStateCreateInfo rs = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
                                                 .polygonMode = VK_POLYGON_MODE_FILL, .lineWidth = 1};
    VkPipelineMultisampleStateCreateInfo ms = {.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                                               .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT};
    VkPipelineColorBlendAttachmentState cba = {.colorWriteMask = 0xF};
    VkPipelineColorBlendStateCreateInfo cb = {.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO, .attachmentCount = 1,
                                              .pAttachments = &cba};
    VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dy = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO, .dynamicStateCount = 2, .pDynamicStates = dyn};
    VkPipelineRenderingCreateInfo ri = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO, .colorAttachmentCount = 1,
                                        .pColorAttachmentFormats = &fmt};
    VkPipelineDepthStencilStateCreateInfo ds = {.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkGraphicsPipelineCreateInfo pi = {.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, .pNext = &ri, .stageCount = 2,
                                       .pStages = stages, .pVertexInputState = &vi, .pInputAssemblyState = &ia, .pViewportState = &vs,
                                       .pRasterizationState = &rs, .pMultisampleState = &ms, .pDepthStencilState = &ds,
                                       .pColorBlendState = &cb, .pDynamicState = &dy, .layout = post_layout};
    VkPipeline p;
    VK_CHECK(vkCreateGraphicsPipelines(g_vk.dev, g_vk.pcache, 1, &pi, NULL, &p));
    for (int i = 0; i < 32; i++) if (!cache[i].p) { cache[i].fs = fs; cache[i].f = fmt; cache[i].p = p; break; }
    return p;
}

// Post image `i` at w x h (RGBA8; an HDR frame's, RGBA16F; kept until the size changes). 0, 1: SMAA edges /
// weights, 2: SMAA output, 3, 4: FSR EASU / RCAS, 5: the game's image as PQ (an HDR frame's, hdr_encode), 6, 7: the
// scaling filter's two passes, 8: sharpening without FSR 1.
static TexBackend *post_image(int i, uint32_t w, uint32_t h) {
    static TexBackend img[9];
    TexBackend *d = &img[i];
    VkFormat fmt = vk_hdr_frame() ? VK_FORMAT_R16G16B16A16_SFLOAT : VK_FORMAT_R8G8B8A8_UNORM;
    if (d->image && (d->width != w || d->height != h || d->format != fmt)) {
        vk_views_forget(d);
        vk_defer_image(d->image, d->mem);
        d->image = VK_NULL_HANDLE;
        d->mem = VK_NULL_HANDLE;
    }
    if (!d->image) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D,
                                .format = fmt, .extent = {w, h, 1}, .mipLevels = 1, .arrayLayers = 1,
                                .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                                         VK_IMAGE_USAGE_STORAGE_BIT};  // (STORAGE: DLSS writes its output)
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = fmt; d->width = w; d->height = h; d->depth = 1; d->layers = 1; d->levels = 1;
        d->samples = 1; d->aspect = VK_IMAGE_ASPECT_COLOR_BIT; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        vk_image_init_layout(vk_cmd(), d->image, d->aspect);
    }
    return d;
}

static VkImageView post_view(TexBackend *d) {
    static const VkComponentMapping id = {0};
    return vk_image_view(d, VK_IMAGE_VIEW_TYPE_2D, d->format, 0, 1, 0, 1, id, VK_IMAGE_ASPECT_COLOR_BIT);
}

// SMAA's lookup textures (runtime/nvn/smaa_data.c): 0 = area (160 x 560 R8G8), 1 = search (64 x 16 R8), uploaded once.
static VkImageView smaa_lut(int i) {
    static TexBackend t[2];
    TexBackend *d = &t[i];
    if (!d->image) {
        extern const unsigned char *smaa_area_tex(void);
        extern const unsigned char *smaa_search_tex(void);
        uint32_t w = i ? 64 : 160, h = i ? 16 : 560, bpp = i ? 1 : 2;
        VkFormat f = i ? VK_FORMAT_R8_UNORM : VK_FORMAT_R8G8_UNORM;
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = f,
                                .extent = {w, h, 1}, .mipLevels = 1, .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT,
                                .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = f; d->width = w; d->height = h; d->depth = 1; d->layers = 1; d->levels = 1;
        d->samples = 1; d->aspect = VK_IMAGE_ASPECT_COLOR_BIT; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        VkCommandBuffer cb = vk_cmd();
        vk_image_init_layout(cb, d->image, d->aspect);
        VkSpan s = vk_transient_copy(i ? smaa_search_tex() : smaa_area_tex(), (uint64_t)w * h * bpp, 16);
        VkBufferImageCopy c = {.bufferOffset = s.off, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .imageExtent = {w, h, 1}};
        vkCmdCopyBufferToImage(cb, s.buf, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &c);
    }
    return post_view(d);
}

// One post pass (outside the window image's rendering): srcs (bindings 0..n-1) -> dst, fragment shader `fs`, push
// constants pc (npc floats, up to 32). clear: start from zero (SMAA's edge pass only writes edge pixels; its weights /
// output read them).
static void post_pass_pc(VkCommandBuffer cb, const char *fs, const VkImageView *srcs, int n, TexBackend *dst, const float *pc,
                         int npc, bool clear) {
    VkPipeline pipe = post_pipeline(fs, dst->format);  // (before the rendering begins: created inside it, the NVIDIA driver crashed)
    vk_full_barrier(cb);
    VkRenderingAttachmentInfo ca = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = post_view(dst),
                                    .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
                                    .loadOp = clear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_DONT_CARE,
                                    .storeOp = VK_ATTACHMENT_STORE_OP_STORE};
    VkRenderingInfo ri = {.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .renderArea = {{0, 0}, {dst->width, dst->height}},
                          .layerCount = 1, .colorAttachmentCount = 1, .pColorAttachments = &ca};
    vk_begin_rendering(cb, &ri, &dst->format, VK_FORMAT_UNDEFINED, 1);
    VkDescriptorSet ds = vk_alloc_set(post_set_layout);
    VkDescriptorImageInfo ii[3];
    VkWriteDescriptorSet w[3];
    for (int i = 0; i < n; i++) {
        ii[i] = (VkDescriptorImageInfo){vk_default_sampler(true), srcs[i], VK_IMAGE_LAYOUT_GENERAL};
        w[i] = (VkWriteDescriptorSet){.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = ds, .dstBinding = (uint32_t)i,
                                      .descriptorCount = 1, .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                                      .pImageInfo = &ii[i]};
    }
    vkUpdateDescriptorSets(g_vk.dev, (uint32_t)n, w, 0, NULL);
    vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, post_layout, 0, 1, &ds, 0, NULL);
    VkViewport vp = {0, 0, (float)dst->width, (float)dst->height, 0, 1};
    VkRect2D sc = {{0, 0}, {dst->width, dst->height}};
    vkCmdSetViewport(cb, 0, 1, &vp);
    vkCmdSetScissor(cb, 0, 1, &sc);
    vkCmdPushConstants(cb, post_layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, (uint32_t)npc * 4, pc);
    vkCmdDraw(cb, 3, 1, 0, 0);
    vkCmdEndRendering(cb);
}
static void post_pass(VkCommandBuffer cb, const char *fs, const VkImageView *srcs, int n, TexBackend *dst, const float pc[8],
                      bool clear) {
    post_pass_pc(cb, fs, srcs, n, dst, pc, 8, clear);
}

// What a game image's texels are, for an HDR frame (present_hdr.frag / hdr_encode.frag): linear light (floating
// point: the game's targets with HDR on) or sRGB-encoded bytes (raw_view: the rest)
static bool tex_linear(const TexBackend *b) {
    return b->format == VK_FORMAT_R16G16B16A16_SFLOAT || b->format == VK_FORMAT_B10G11R11_UFLOAT_PACK32 ||
           b->format == VK_FORMAT_R32G32B32A32_SFLOAT;
}

// 4x4 inverse (column-major, double): false when singular
static bool inv4(const double *m, double *o) {
    double a[16];
    a[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    a[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    a[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    a[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    a[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    a[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    a[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    a[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    a[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    a[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    a[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    a[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    a[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    a[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    a[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    a[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
    double det = m[0] * a[0] + m[1] * a[4] + m[2] * a[8] + m[3] * a[12];
    if (!(fabs(det) > 1e-30)) return false;
    for (int i = 0; i < 16; i++) o[i] = a[i] / det;
    return true;
}

// DLSS / FSR: this frame's motion vectors (RG16F, the game image's size, in pixels: where each pixel was the last
// frame minus where it is), the camera's (motion.frag, from the depth dsrc; zero where the HUD drew over the game
// image img: DLSS, which otherwise smears its see-through lines while turning) when both frames have one, else zeros.
// *cut: the camera jumped (a door's load, a cutscene's cut) - the upscaler's history goes.
static TexBackend *dlss_mv(VkCommandBuffer cb, uint32_t w, uint32_t h, TexBackend *dsrc, TexBackend *img, bool *cut) {
    // (img: NULL = no HUD mask - FSR takes the HUD as its reactive mask instead, fsr_reactive)
    static TexBackend mv;
    static bool zero;  // (it holds zeros)
    TexBackend *d = &mv;
    *cut = false;
    if (d->image && (d->width != w || d->height != h)) {
        vk_views_forget(d);
        vk_defer_image(d->image, d->mem);
        d->image = VK_NULL_HANDLE;
        d->mem = VK_NULL_HANDLE;
    }
    if (!d->image) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D,
                                .format = VK_FORMAT_R16G16_SFLOAT, .extent = {w, h, 1}, .mipLevels = 1, .arrayLayers = 1,
                                .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                                         VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = VK_FORMAT_R16G16_SFLOAT; d->width = w; d->height = h; d->depth = 1; d->layers = 1; d->levels = 1;
        d->samples = 1; d->aspect = VK_IMAGE_ASPECT_COLOR_BIT; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        vk_image_init_layout(cb, d->image, d->aspect);
        zero = false;
    }
    static int off = -1;
    if (off < 0) off = getenv("LARECOMP_TU_NO_MOTION") != NULL;
    // this frame's clip space -> the last frame's: VP_prev * inverse(VP)
    double m[16];
    bool cam = !off && dsrc && dl.vp_ok && dl.vp_prev_ok;
    if (cam) {
        double cur[16], inv[16];
        for (int i = 0; i < 16; i++) cur[i] = dl.vp[i];
        cam = inv4(cur, inv);
        if (cam)
            for (int c = 0; c < 4; c++)
                for (int r = 0; r < 4; r++) {
                    double s = 0;
                    for (int k = 0; k < 4; k++) s += (double)dl.vp_prev[k * 4 + r] * inv[c * 4 + k];
                    m[c * 4 + r] = s;
                }
    }
    if (cam) {  // a cut: the middle of the screen, a few meters out, more than half the screen from where it was
        double q[4];
        for (int r = 0; r < 4; r++) q[r] = m[8 + r] * 0.9 + m[12 + r];
        if (!(q[3] > 1e-9) || fabs(q[0] / q[3]) > 1.0 || fabs(q[1] / q[3]) > 1.0) cam = false, *cut = true;
    }
    if (!cam) {
        if (!zero) {
            VkClearColorValue z = {{0, 0, 0, 0}};
            VkImageSubresourceRange rg = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            vk_full_barrier(cb);
            vkCmdClearColorImage(cb, d->image, VK_IMAGE_LAYOUT_GENERAL, &z, 1, &rg);
            vk_full_barrier(cb);
            zero = true;
        }
        return d;
    }
    float pc[24];
    for (int i = 0; i < 16; i++) pc[i] = (float)m[i];
    pc[16] = (float)w, pc[17] = (float)h, pc[18] = dl.zworld, pc[19] = renderer_origin_lower_left() ? 1.0f : 0.0f;
    pc[20] = dl.jx, pc[21] = dl.jy, pc[22] = 0, pc[23] = 0;
    static const VkComponentMapping id = {0};
    VkImageView in[3] = {vk_image_view(dsrc, VK_IMAGE_VIEW_TYPE_2D, dsrc->format, 0, 1, 0, 1, id, VK_IMAGE_ASPECT_DEPTH_BIT)};
    if (img && dl.hud_valid && dl.hud_of == img && dl.hud.width == w && dl.hud.height == h) {  // (the HUD mask)
        in[1] = post_view(&dl.hud);
        in[2] = raw_view(img);
        pc[22] = 1;
    } else in[1] = in[2] = smaa_lut(1);  // (bound all the same: any small image)
    post_pass_pc(cb, "motion.frag", in, 3, d, pc, 24, false);
    zero = false;
    return d;
}

// FSR 3 / 4: the scene's depth as R32_SFLOAT (depth_r32.frag), whatever its depth format (D24S8 on NVIDIA,
// D32S8 / D32 elsewhere): FFX's Vulkan backend then only ever sees a plain float texture
static TexBackend *fsr_depth(VkCommandBuffer cb, TexBackend *src) {
    static TexBackend img;
    TexBackend *d = &img;
    if (d->image && (d->width != src->width || d->height != src->height)) {
        vk_views_forget(d);
        vk_defer_image(d->image, d->mem);
        d->image = VK_NULL_HANDLE;
        d->mem = VK_NULL_HANDLE;
    }
    if (!d->image) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D,
                                .format = VK_FORMAT_R32_SFLOAT, .extent = {src->width, src->height, 1}, .mipLevels = 1,
                                .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = VK_FORMAT_R32_SFLOAT; d->width = src->width; d->height = src->height; d->depth = 1; d->layers = 1;
        d->levels = 1; d->samples = 1; d->aspect = VK_IMAGE_ASPECT_COLOR_BIT; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        vk_image_init_layout(cb, d->image, d->aspect);
    }
    static const VkComponentMapping id = {0};
    VkImageView in[3] = {vk_image_view(src, VK_IMAGE_VIEW_TYPE_2D, src->format, 0, 1, 0, 1, id, VK_IMAGE_ASPECT_DEPTH_BIT)};
    static const float pc[8] = {0};
    post_pass(cb, "depth_r32.frag", in, 1, d, pc, false);
    return d;
}

// FSR 3 / 4: the reactive mask (R8, the game image's size): how much of each pixel the HUD drew this frame
// (hud_reactive.frag, the game image img against its copy from before the HUD), so FSR takes those pixels from this
// frame rather than from the world's history under them; NULL when there's no copy this frame
static TexBackend *fsr_reactive(VkCommandBuffer cb, TexBackend *img) {
    if (!img || !dl.hud_valid || dl.hud_of != img || dl.hud.width != img->width || dl.hud.height != img->height) return NULL;
    static TexBackend r;
    TexBackend *d = &r;
    if (d->image && (d->width != img->width || d->height != img->height)) {
        vk_views_forget(d);
        vk_defer_image(d->image, d->mem);
        d->image = VK_NULL_HANDLE;
        d->mem = VK_NULL_HANDLE;
    }
    if (!d->image) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D,
                                .format = VK_FORMAT_R8_UNORM, .extent = {img->width, img->height, 1}, .mipLevels = 1,
                                .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
        d->format = VK_FORMAT_R8_UNORM; d->width = img->width; d->height = img->height; d->depth = 1; d->layers = 1;
        d->levels = 1; d->samples = 1; d->aspect = VK_IMAGE_ASPECT_COLOR_BIT; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
        vk_image_init_layout(cb, d->image, d->aspect);
    }
    VkImageView in[3] = {post_view(&dl.hud), raw_view(img)};
    static const float pc[8] = {0};
    post_pass(cb, "hud_reactive.frag", in, 2, d, pc, false);
    return d;
}

// DLSS: the depth to hand over for the game image b: the copy taken before the game cleared it, else the live one
static TexBackend *dlss_depth_for(const TexBackend *b) {
    TexBackend *s = dl.snap_valid ? &dl.snap : dl.depth;
    if (!s || !s->image || s->width != b->width || s->height != b->height || !(s->aspect & VK_IMAGE_ASPECT_DEPTH_BIT)) return NULL;
    return s;
}

// DLSS: reverse-Z or not: the override, else this frame's votes (kept when a frame has none)
static bool dlss_inverted(void) {
    static int ov = -1;
    if (ov < 0) {
        const char *e = getenv("LARECOMP_DLSS_DEPTH");
        ov = e && !strcmp(e, "inverted") ? 2 : e && !strcmp(e, "normal") ? 1 : 0;
    }
    int v = ov ? ov : dl.inv > dl.norm ? 2 : dl.norm > dl.inv ? 1 : dl.verdict;
    if (v != dl.verdict) {
        LOG("[dlss] depth %s (votes: %d reverse-Z, %d normal%s)\n", v == 2 ? "inverted (reverse-Z)" : "normal", dl.inv, dl.norm,
            ov ? ", overridden" : "");
        dl.verdict = v;
    }
    return v == 2;
}

// A temporal upscaler can take the image b to ow x oh: it scales up, or keeps the size, never down
static bool dlss_fits(const TexBackend *b, uint32_t ow, uint32_t oh) {
    return tu_kind() && b->samples == 1 && b->width >= 64 && b->height >= 64 && ow >= b->width && oh >= b->height;
}

// Once per presented frame, after the post passes: the frame's state starts over
static void dlss_frame_end(const TexBackend *b, uint32_t ow, uint32_t oh) {
    dl.w = b->width; dl.h = b->height; dl.ow = ow; dl.oh = oh;
    // (jitter only for a frame the upscaler takes: with an image larger than its place in the window - 1440p in a
    // window 1377 pixels tall - the scaling filter showed the jittered frames as they were, and the picture shook, issue #211)
    dl.ready = dlss_fits(b, ow, oh) && dlss_depth_for(b) != NULL && !dl.broken;
    dl.jx = dl.jy = 0;
    dl.depth = NULL; dl.drawn = false; dl.inv = dl.norm = 0; dl.snap_valid = false; dl.jit_done = false;
    memcpy(dl.vp_prev, dl.vp, sizeof dl.vp);
    dl.vp_prev_ok = dl.vp_ok;
    dl.vp_ok = false;
    dl.hud_valid = false;
    if (b != dl.shown[0]) dl.shown[2] = dl.shown[1], dl.shown[1] = dl.shown[0], dl.shown[0] = b;
}

// The view the present samples: the game image, or its anti-aliased / upscaled version. ow x oh: the whole image's
// size in the window (its crop is drawn into the viewport). *pq: (an HDR frame) the view holds PQ (hdr_encode).
static VkImageView post_process(VkCommandBuffer cb, TexBackend *b, double ow_d, double oh_d, bool *pq) {
    VkImageView v = raw_view(b);
    uint32_t ow = (uint32_t)lround(ow_d), oh = (uint32_t)lround(oh_d);
    if (ow > 16384) ow = 16384;
    if (oh > 16384) oh = 16384;
    // A temporal upscaler - DLSS, FSR 3 / 4 (anti-aliases and upscales; also at the window's own size: DLAA / native
    // AA) when it is ready and the frame has its depth; else (menus, movies) SMAA if chosen, and FSR 1 for an upscale
    // unless Bilinear is chosen
    int tk = tu_kind();
    TexBackend *dsrc = dlss_fits(b, ow, oh) ? dlss_depth_for(b) : NULL;
    bool dlss = dsrc != NULL;  // (any temporal upscaler: tk says which)
    bool smaa = g_settings.antialias == AA_SMAA && !dlss;
    // the scaling filter (FILTER_*; -1 none: the same size, Bilinear - the present samples it so - or a temporal
    // upscaler's output); FSR 1 scales up only. Down it's Area where the ratio is whole (2:1, 3:1: every screen pixel
    // averages the same block), else Lanczos: Area at 5:4 (900p to a Steam Deck's 1280 x 720) made every 4th column and
    // row of the screen 15-23% sharper than the rest, a grid fixed on the screen that crawled as the camera turned
    // (#104: measured on the Deck and here; Lanczos 5%, as unscaled)
    bool up = ow > b->width + 1 || oh > b->height + 1, down = !up && (ow + 1 < b->width || oh + 1 < b->height);
    int filt = g_settings.scale_filter >= 0 && g_settings.scale_filter < FILTER_COUNT ? g_settings.scale_filter : FILTER_FSR1;
    if (filt == FILTER_FSR1 && down) {
        bool whole = b->width % ow == 0 && b->height % oh == 0 && b->width / ow == b->height / oh;
        filt = whole ? FILTER_AREA : FILTER_LANCZOS;
    }
    int scale = dlss || (!up && !down) || filt == FILTER_BILINEAR ? -1 : filt;
    int sharp = g_settings.sharpness > 0 && g_settings.sharpness <= SHARPNESS_MAX ? g_settings.sharpness : 0;
    *pq = false;
    if (dlss && dl.kind != tk) dl.had = false;  // (another upscaler's history)
    if (!smaa && scale < 0 && !dlss && !sharp) {
        dl.had = false;
        dlss_frame_end(b, ow, oh);
        return v;
    }
    extern void vk_frame_suspend(void);
    extern void vk_frame_resume(void);
    vk_frame_suspend();
    TexBackend *src_tb = b;  // (the image `v` is a view of, and its format: for DLSS)
    VkFormat src_fmt = raw_format(b);
    if (vk_hdr_frame()) {  // an HDR frame: SMAA, FSR and DLSS (made for gamma-encoded pictures) on the image as PQ
        float m[8] = {tex_linear(b) ? 0.0f : 1.0f, vk_hdr_ui_nits()};
        TexBackend *e = post_image(5, b->width, b->height);
        VkImageView in[3] = {v};
        post_pass(cb, "hdr_encode.frag", in, 1, e, m, false);
        v = post_view(e);
        src_tb = e;
        src_fmt = e->format;
        *pq = true;
    }
    if (dlss) {  // DLSS / FSR 3 / 4: the game image + its depth + the camera's motion, jittered as dlss_jitter_viewport drew them
        bool cut;
        TexBackend *mv = dlss_mv(cb, b->width, b->height, dsrc, tk == 1 ? b : NULL, &cut), *o = post_image(3, ow, oh);
        static const VkComponentMapping id = {0};
        TexBackend *dz = tk == 1 ? dsrc : fsr_depth(cb, dsrc);  // (FSR: as R32_SFLOAT)
        VkImageView dv = tk == 1 ? vk_image_view(dsrc, VK_IMAGE_VIEW_TYPE_2D, dsrc->format, 0, 1, 0, 1, id, VK_IMAGE_ASPECT_DEPTH_BIT)
                                 : post_view(dz);
        static int flip = -1;
        if (flip < 0) flip = getenv("LARECOMP_DLSS_JITTER_FLIP") != NULL;
        DlssEval ev = {.cmd = cb, .color_image = src_tb->image, .color_view = v, .color_format = (uint32_t)src_fmt,
                       .in_w = b->width, .in_h = b->height,
                       .depth_image = dz->image, .depth_view = dv, .depth_format = (uint32_t)dz->format,
                       .mv_image = mv->image, .mv_view = post_view(mv), .mv_format = (uint32_t)mv->format,
                       .out_image = o->image, .out_view = post_view(o), .out_format = (uint32_t)o->format, .out_w = ow, .out_h = oh,
                       .jitter_x = flip ? -dl.jx : dl.jx, .jitter_y = flip ? -dl.jy : dl.jy,
                       .fov_y = dl.fov_y, .depth_inverted = dlss_inverted(), .reset = !dl.had || cut};
        vk_full_barrier(cb);
        // (what the color texels are, for FSR: PQ in an HDR frame, else linear float or sRGB-encoded bytes)
        int cs = *pq ? 2 : tex_linear(src_tb) ? 0 : 1;
        TexBackend *re = tk == 1 ? NULL : fsr_reactive(cb, b);
        bool ok = tk == 1 ? dlss_evaluate(&ev) : fsr_evaluate(tk, &ev, cs, re ? (void *)re->image : NULL, re ? (uint32_t)re->format : 0);
        dl.broken = !ok;  // (no jitter while it can't run: the upscaler tries again, the image stays still)
        static int show = -1;  // (LARECOMP_FSR_SHOW_MASK=1: the HUD mask on the screen instead)
        if (show < 0) show = getenv("LARECOMP_FSR_SHOW_MASK") != NULL;
        if (ok) {
            v = post_view(show && re ? re : o);
            if (show && re) sharp = 0;
            dl.had = true;
            dl.kind = tk;
        }
        else {  // (the game image goes on as without it: the scaling filter)
            dl.had = false;
            scale = (!up && !down) || filt == FILTER_BILINEAR ? -1 : filt;
        }
    } else dl.had = false;
    if (smaa) {  // SMAA 1x: luma edges -> blending weights -> neighbourhood blending
        float w = (float)b->width, h = (float)b->height;
        float m[8] = {1.0f / w, 1.0f / h, w, h};
        TexBackend *edges = post_image(0, b->width, b->height), *weights = post_image(1, b->width, b->height);
        TexBackend *out = post_image(2, b->width, b->height);
        VkImageView in[3] = {v};
        post_pass(cb, "smaa_edge.frag", in, 1, edges, m, true);
        VkImageView wi[3] = {post_view(edges), smaa_lut(0), smaa_lut(1)};
        post_pass(cb, "smaa_weight.frag", wi, 3, weights, m, true);
        VkImageView bi[3] = {v, post_view(weights)};
        post_pass(cb, "smaa_blend.frag", bi, 2, out, m, false);
        v = post_view(out);
    }
    // RCAS strength from Sharpening (100%: 0 stops, the most; 90%: AMD's). Off: none, after FSR 1 too - it used to add
    // AMD's own (0.2 stops), which on a picture scaled up from 960 x 540 made fine texture crawl in a faint grid as the
    // camera turned (issue #104, a Deck's 60 fps preset)
    float rcas = exp2f(-2.0f * (1.0f - sharp / (float)SHARPNESS_MAX));
    uint32_t cw = b->width, ch = b->height;  // (the image's size now)
    if (dlss && dl.had) cw = ow, ch = oh;
    if (scale == FILTER_FSR1) {
        float iw = (float)b->width, ih = (float)b->height;
        TexBackend *e = post_image(3, ow, oh), *r = post_image(4, ow, oh);
        float pe[8] = {iw / ow, ih / oh, 0.5f * iw / ow - 0.5f, 0.5f * ih / oh - 0.5f, iw, ih};
        VkImageView ei[3] = {v};
        post_pass(cb, "easu.frag", ei, 1, e, pe, false);
        v = post_view(e);
        if (sharp) {
            float pr[8] = {rcas, 0, 0, 0, (float)ow, (float)oh};
            VkImageView ri_[3] = {post_view(e)};
            post_pass(cb, "rcas.frag", ri_, 1, r, pr, false);
            v = post_view(r);
        }
        cw = ow, ch = oh;
    } else if (scale >= 0) {  // resample.frag: across (to ow x the image's height), then down (to ow x oh)
        int kind = scale == FILTER_NEAREST ? 2 : scale == FILTER_LANCZOS ? 4 : scale == FILTER_GAUSSIAN ? 5 : scale == FILTER_AREA ? 6 : 3;
        float B = scale == FILTER_MITCHELL ? 1 / 3.0f : scale == FILTER_BSPLINE ? 1.0f : 0.0f;  // (Mitchell-Netravali)
        float C = scale == FILTER_MITCHELL ? 1 / 3.0f : scale == FILTER_BICUBIC ? 0.5f : 0.0f;
        TexBackend *hx = post_image(6, ow, b->height), *o2 = post_image(7, ow, oh);
        float p1[8] = {(float)b->width, (float)b->height, (float)ow, 0, (float)kind, B, C};
        VkImageView in1[3] = {v};
        post_pass(cb, "resample.frag", in1, 1, hx, p1, false);
        float p2[8] = {(float)ow, (float)b->height, (float)oh, 1, (float)kind, B, C};
        VkImageView in2[3] = {post_view(hx)};
        post_pass(cb, "resample.frag", in2, 1, o2, p2, false);
        v = post_view(o2);
        cw = ow, ch = oh;
    }
    if (sharp && scale != FILTER_FSR1) {  // Sharpening at the image's size now (scaled, or not)
        TexBackend *r = post_image(8, cw, ch);
        float pr[8] = {rcas, 0, 0, 0, (float)cw, (float)ch};
        VkImageView ri_[3] = {v};
        post_pass(cb, "rcas.frag", ri_, 1, r, pr, false);
        v = post_view(r);
    }
    vk_full_barrier(cb);
    vk_frame_resume();
    {
        static uint32_t piw, pih, pow_, poh;
        static int psm = -1, psc = -2, pdl = -1, psh = -1;
        int udl = dlss ? tk : 0;
        if (b->width != piw || b->height != pih || ow != pow_ || oh != poh || smaa != psm || scale != psc || udl != pdl ||
            sharp != psh)
            LOG("[post] %ux%u%s%s%s%s%s -> %ux%u, sharpening %d%%\n", b->width, b->height, smaa ? " smaa" : "",
                scale >= 0 ? " " : "", scale >= 0 ? g_filter_keys[scale] : "",
                udl == 1 ? " dlss" : udl == 3 ? " fsr3" : udl == 4 ? " fsr4" : "",
                scale < 0 && !udl && (up || down) ? " bilinear" : "", ow, oh, sharp);
        piw = b->width; pih = b->height; pow_ = ow; poh = oh; psm = smaa; psc = scale; pdl = udl; psh = sharp;
    }
    dlss_frame_end(b, ow, oh);
    return v;
}

// Inside the window image's rendering (device.c vk_frame_begin): the game image into (vx, vy, vw, vh) - for an eye, of a
// window of its own, which goes into its part of this one (vk_present_part: from x0 on, kx as wide).
static float part_x0, part_kx = 1;
void vk_present_part(float x0, float kx) { part_x0 = x0, part_kx = kx; }
void vk_present_draw(VkCommandBuffer cb, TexBackend *b, float vx, float vy, float vw, float vh, const float pv[8]) {
    if (!b || !b->image || (b->aspect & ~VK_IMAGE_ASPECT_COLOR_BIT)) return;
    bool pq;
    VkImageView src = post_process(cb, b, pv[6] > 0 ? vw / pv[6] : vw, pv[7] > 0 ? vh / pv[7] : vh, &pq);
    // an HDR frame: into hdr.c's composite, linear (1.0 = the HUD's white); an SDR one of linear texels (HDR just turned
    // off, the display stopped taking it): sRGB-encoded on the way (the SDR path shows the bytes as they are)
    bool lin_sdr = !vk_hdr_frame() && tex_linear(b);
    if (vk_hdr_frame() || lin_sdr) {
        float pc[16];
        memcpy(pc, pv, 32);
        pc[8] = pq ? 2.0f : tex_linear(b) ? 0.0f : 1.0f, pc[9] = vk_hdr_ui_nits(), pc[10] = lin_sdr;
        pc[11] = pc[14] = pc[15] = 0;
        pc[12] = g_settings.gamma, pc[13] = lin_sdr ? 1.0f : g_settings.hdr_hud / 100.0f;  // (present_hdr.frag n)
        VkViewport vp = {part_x0 + vx * part_kx, vy, vw * part_kx, vh, 0, 1};
        vkCmdSetViewport(cb, 0, 1, &vp);
        VkFormat f = lin_sdr ? g_vk.sc_format : VK_FORMAT_R16G16B16A16_SFLOAT;
        vk_hdr_draw(cb, vk_hdr_pipeline("present.vert", "present_hdr.frag", f, false), src, pc);
        VkViewport full = {0, 0, (float)g_vk.sc_extent.width, (float)g_vk.sc_extent.height, 0, 1};
        vkCmdSetViewport(cb, 0, 1, &full);
        return;
    }
    VkPipeline p = present_pipeline(g_vk.sc_format);
    VkDescriptorSet ds = vk_alloc_set(present_set_layout);
    VkDescriptorImageInfo ii = {vk_default_sampler(true), src, VK_IMAGE_LAYOUT_GENERAL};
    VkWriteDescriptorSet w = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = ds, .dstBinding = 0, .descriptorCount = 1,
                              .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, .pImageInfo = &ii};
    vkUpdateDescriptorSets(g_vk.dev, 1, &w, 0, NULL);
    vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, present_layout, 0, 1, &ds, 0, NULL);
    VkViewport vp = {part_x0 + vx * part_kx, vy, vw * part_kx, vh, 0, 1};
    vkCmdSetViewport(cb, 0, 1, &vp);
    float pc[12] = {0};
    memcpy(pc, pv, 32);
    pc[8] = g_settings.gamma;  // (present.frag g: the Display tab's Gamma)
    vkCmdPushConstants(cb, present_layout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, 48, pc);
    vkCmdDraw(cb, 3, 1, 0, 0);
    VkViewport full = {0, 0, (float)g_vk.sc_extent.width, (float)g_vk.sc_extent.height, 0, 1};
    vkCmdSetViewport(cb, 0, 1, &full);
}

// Screenshot of a game texture (presented crop applied to build/frame_* shots), via the present shader into RGBA8.
// (raw: the texture as stored - not flipped for the lower-left origin, no crop: texture mods' dumps, texmods.c;
// alpha: as the screenshot, with the texture's alpha kept - LARECOMP_DEBUG_ALPHA pass dumps)
static void save_texture(TexBackend *b, const char *path, bool raw, bool alpha) {
    if (!b || !b->image || (b->aspect & ~VK_IMAGE_ASPECT_COLOR_BIT)) return;
    extern const float *vk_shot_crop(void);
    float crop[4] = {0, 0, 1, 1};
    if (!raw && strstr(path, "frame_")) memcpy(crop, vk_shot_crop(), sizeof crop);
    uint32_t w = (uint32_t)(b->width * crop[2]), h = (uint32_t)(b->height * crop[3]);
    if (!w || !h) return;
    vk_end_pass();
    VkImage img;
    VmaAllocation mem;
    // (linear texels - the game's targets with HDR on - into an sRGB image: encoded as the bytes of the others are)
    VkFormat sf = tex_linear(b) ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM;
    VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = sf,
                            .extent = {w, h, 1}, .mipLevels = 1, .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT,
                            .tiling = VK_IMAGE_TILING_OPTIMAL, .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &img, &mem, NULL));
    VkCommandBuffer cb = vk_cmd();
    vk_full_barrier(cb);
    vk_image_init_layout(cb, img, VK_IMAGE_ASPECT_COLOR_BIT);
    VkImageViewCreateInfo vci = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = img, .viewType = VK_IMAGE_VIEW_TYPE_2D,
                                 .format = sf, .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}};
    VkImageView tv;
    VK_CHECK(vkCreateImageView(g_vk.dev, &vci, NULL, &tv));
    VkRenderingAttachmentInfo ca = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = tv, .imageLayout = VK_IMAGE_LAYOUT_GENERAL,
                                    .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR, .storeOp = VK_ATTACHMENT_STORE_OP_STORE};
    VkRenderingInfo ri = {.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .renderArea = {{0, 0}, {w, h}}, .layerCount = 1,
                          .colorAttachmentCount = 1, .pColorAttachments = &ca};
    vk_begin_rendering(cb, &ri, &sf, VK_FORMAT_UNDEFINED, 1);
    VkPipeline p = raw || alpha ? present_pipeline_fs(sf, "copy.frag") : present_pipeline(sf);
    VkDescriptorSet ds = vk_alloc_set(present_set_layout);
    VkDescriptorImageInfo ii = {vk_default_sampler(true), raw_view(b), VK_IMAGE_LAYOUT_GENERAL};
    VkWriteDescriptorSet wr = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstSet = ds, .dstBinding = 0, .descriptorCount = 1,
                               .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, .pImageInfo = &ii};
    vkUpdateDescriptorSets(g_vk.dev, 1, &wr, 0, NULL);
    vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, present_layout, 0, 1, &ds, 0, NULL);
    VkViewport vp = {0, 0, (float)w, (float)h, 0, 1};
    VkRect2D sc = {{0, 0}, {w, h}};
    vkCmdSetViewport(cb, 0, 1, &vp);
    vkCmdSetScissor(cb, 0, 1, &sc);
    // (gamma 1: a screenshot or texture dump of the game's image as it is, whatever the Display tab's Gamma)
    float pv[12] = {!raw && renderer_origin_lower_left() && !strstr(path, "window") ? 1.0f : 0.0f, 0, 0, 0, crop[0], crop[1], crop[2], crop[3], 1, 0, 0, 0};
    vkCmdPushConstants(cb, present_layout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0, 48, pv);
    vkCmdDraw(cb, 3, 1, 0, 0);
    vkCmdEndRendering(cb);
    vk_full_barrier(cb);
    VkSpan out = vk_readback((uint64_t)w * h * 4);
    VkBufferImageCopy c = {.bufferOffset = out.off, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .imageExtent = {w, h, 1}};
    vkCmdCopyImageToBuffer(cb, img, VK_IMAGE_LAYOUT_GENERAL, out.buf, 1, &c);
    renderer_flush();
    vk_save_png(path, out.ptr, w, h);
    vkDestroyImageView(g_vk.dev, tv, NULL);
    vmaDestroyImage(g_vk.vma, img, mem);
}
void renderer_save_texture_tex(TexBackend *b, const char *path) { save_texture(b, path, false, false); }
void renderer_save_texture_raw(TexBackend *b, const char *path) { save_texture(b, path, true, false); }
static void renderer_save_texture_alpha(TexBackend *b, const char *path) { save_texture(b, path, false, true); }

// ================================================================== executor (exec_list)
static void exec_list(uint64_t handle, int depth) {
    uint64_t p = handle;
    for (int guard = 0; guard < 10000000; guard++) {
        CmdRec *r = (CmdRec *)(uintptr_t)p;
        void *x = r->extra;
        if (r->op < CMD_COUNT) op_counts[r->op]++;
        if (sv.second && (r->op == CMD_FENCE_SYNC || r->op == CMD_REPORT_COUNTER || r->op == CMD_RESET_COUNTER ||
                          r->op == CMD_COPY_BUFFER_TO_TEXTURE || r->op == CMD_COPY_TEXTURE_TO_BUFFER ||
                          r->op == CMD_COPY_BUFFER_TO_BUFFER || r->op == CMD_XFB_BIND || r->op == CMD_XFB_BEGIN)) {
            p += r->size;  // (the right eye's run: the left one's did these)
            continue;
        }
        switch (r->op) {
        case CMD_END: return;
        case CMD_JUMP: p = r->x[0]; continue;
        case CMD_CALL: {
            const uint64_t *h = x;
            for (uint64_t i = 0; i < r->x[0] && depth < 8; i++) exec_list(h[i], depth + 1);
            break;
        }
        case CMD_BIND_PROGRAM: st.program = (NvnProgram *)(uintptr_t)r->x[0]; break;
        case CMD_BIND_BLEND: { uint8_t *b = x; memcpy(st.blend[b[0] & 7], b, 8); break; }
        case CMD_BIND_CHANNEL_MASK: memcpy(&st.channel_mask, x, 4); break;
        case CMD_BIND_COLOR: memcpy(st.color_state, x, 4); break;
        case CMD_BIND_DEPTH_STENCIL: memcpy(st.ds, x, 8); break;
        case CMD_BIND_MULTISAMPLE: memcpy(st.ms, x, 0x18); break;
        case CMD_BIND_POLYGON: memcpy(st.poly, x, 4); break;
        case CMD_BIND_VERTEX_ATTRIB:
            st.nattrib = (int)r->x[0] > 16 ? 16 : (int)r->x[0];
            memcpy(st.attrib, x, st.nattrib * 4);
            break;
        case CMD_BIND_VERTEX_STREAM:
            st.nstream = (int)r->x[0] > 16 ? 16 : (int)r->x[0];
            memcpy(st.stream, x, st.nstream * 8);
            break;
        case CMD_BIND_VERTEX_BUFFERS:
            for (uint64_t i = 0; i < r->x[1] && r->x[0] + i < 16; i++) memcpy(&st.vbuf[r->x[0] + i], (uint8_t *)x + i * 16, 16);
            break;
        case CMD_BIND_UNIFORM_BUFFERS:
            for (uint64_t i = 0; i < r->x[2] && r->x[1] + i < 18 && r->x[0] < 6; i++)
                memcpy(&st.ubuf[r->x[0]][r->x[1] + i], (uint8_t *)x + i * 16, 16);
            break;
        case CMD_BIND_STORAGE_BUFFERS:
            for (uint64_t i = 0; i < r->x[2] && r->x[1] + i < 16 && r->x[0] < 6; i++)
                memcpy(&st.sbuf[r->x[0]][r->x[1] + i], (uint8_t *)x + i * 16, 16);
            break;
        case CMD_BIND_TEXTURES:
            for (uint64_t i = 0; i < r->x[2] && r->x[1] + i < 32 && r->x[0] < 6; i++)
                memcpy(&st.tex[r->x[0]][r->x[1] + i], (uint8_t *)x + i * 8, 8);
            break;
        case CMD_BIND_IMAGES:
            for (uint64_t i = 0; i < r->x[2] && r->x[1] + i < 8 && r->x[0] < 6; i++)
                memcpy(&st.img[r->x[0]][r->x[1] + i], (uint8_t *)x + i * 8, 8);
            break;
        case CMD_SET_TEXTURE_POOL: st.tpool = (NvnDescPool *)(uintptr_t)r->x[0]; break;
        case CMD_SET_SAMPLER_POOL: st.spool = (NvnDescPool *)(uintptr_t)r->x[0]; break;
        case CMD_SET_RENDER_TARGETS: {
            const struct { uint64_t tex[8]; NvnTextureView views[8]; uint8_t has_view[8]; uint64_t depth;
                           NvnTextureView dview; uint8_t has_dview; } *rt = x;
            RtState prev = st.rt;  // the same targets again: keep the pass (a restart = full barrier + reload)
            memset(&st.rt, 0, sizeof st.rt);
            st.rt.ncolor = (int)r->x[0] > 8 ? 8 : (int)r->x[0];
            for (int i = 0; i < st.rt.ncolor; i++) {
                st.rt.color[i] = (NvnTexture *)(uintptr_t)rt->tex[i];
                st.rt.cview[i] = rt->views[i];
                st.rt.has_cview[i] = rt->has_view[i];
            }
            st.rt.depth = (NvnTexture *)(uintptr_t)rt->depth;
            st.rt.dview = rt->dview;
            st.rt.has_dview = rt->has_dview;
            static int always = -1;
            if (always < 0) always = getenv("LARECOMP_VK_PASS_RESTART") != NULL;
            if (always || memcmp(&prev, &st.rt, sizeof prev)) st.rt_dirty = true;
            break;
        }
        case CMD_SET_VIEWPORTS:
            for (uint64_t i = 0; i < r->x[1] && r->x[0] + i < 16; i++) memcpy(st.viewport[r->x[0] + i], (uint8_t *)x + i * 16, 16);
            break;
        case CMD_SET_SCISSORS:
            for (uint64_t i = 0; i < r->x[1] && r->x[0] + i < 16; i++) memcpy(st.scissor[r->x[0] + i], (uint8_t *)x + i * 16, 16);
            break;
        case CMD_SET_DEPTH_RANGES:
            for (uint64_t i = 0; i < r->x[1] && r->x[0] + i < 16; i++) memcpy(st.depth_range[r->x[0] + i], (uint8_t *)x + i * 8, 8);
            break;
        case CMD_SET_BLEND_COLOR: memcpy(st.blend_color, x, 16); break;
        case CMD_SET_STENCIL: {
            int face = (int)r->x[0];
            for (int f = 0; f < 2; f++) {
                if (!(face & (1 << f))) continue;
                if (r->x[6] == 0) st.stencil_ref[f] = (uint32_t)r->x[1];
                else if (r->x[6] == 1) st.stencil_mask[f] = (uint32_t)r->x[1];
                else st.stencil_vmask[f] = (uint32_t)r->x[1];
            }
            break;
        }
        case CMD_SET_POLYGON_OFFSET: memcpy(st.poly_offset, r->f, sizeof st.poly_offset); break;
        case CMD_SET_PRIMITIVE_RESTART: st.prim_restart = r->x[0] != 0; st.restart_index = (uint32_t)r->x[1]; break;
        case CMD_SET_RASTERIZER_DISCARD: st.raster_discard = r->x[0] != 0; break;
        case CMD_SET_COPY_STRIDES: st.copy_row_stride = r->x[0]; st.copy_image_stride = r->x[1]; break;
        case CMD_CLEAR_COLOR: {
            snap_reason = "clear-color"; snapshots_invalidate(NULL);
            int index = (int)r->x[0];
            if (getenv("LARECOMP_LOG_CLEARS") && index < st.rt.ncolor && st.rt.color[index])
                LOG("[cclear] frame %llu idx %d @%llx %ux%u f%#x target %u mask %#x: %g %g %g %g\n",
                    (unsigned long long)renderer_present_count(), index, (unsigned long long)st.rt.color[index]->addr,
                    st.rt.color[index]->width, st.rt.color[index]->height, st.rt.color[index]->format, st.rt.color[index]->target,
                    (uint32_t)r->x[2], ((const float *)x)[0], ((const float *)x)[1], ((const float *)x)[2], ((const float *)x)[3]);
            if (ct_on() && index < st.rt.ncolor && st.rt.color[index])
                LOG("[ct] clear-color %p mask %#x sc %d %d %d %d\n", (void *)st.rt.color[index], (uint32_t)r->x[2], st.scissor[0][0], st.scissor[0][1],
                    st.scissor[0][2], st.scissor[0][3]);
            if (index < st.rt.ncolor && st.rt.color[index]) alias_before_write(st.rt.color[index], 0, "clear");
            if (index < st.rt.ncolor && st.rt.color[index]) clear(index, (int)r->x[5], x, (uint32_t)r->x[2], false, 0, false, 0, 0);
            break;
        }
        case CMD_CLEAR_TEXTURE: {
            // ClearTexture(cmd, texture, view, region, color, mask): a render-target clear of the texture alone
            const struct { uint64_t tex; NvnTextureView view; uint8_t has_view; int32_t region[6]; float color[4]; } *ct = x;
            NvnTexture *t = (NvnTexture *)(uintptr_t)ct->tex;
            if (!t) break;
            if (getenv("LARECOMP_LOG_CLEARS"))
                LOG("[cclear] frame %llu texture @%llx %ux%u f%#x target %u mask %#x: %g %g %g %g\n",
                    (unsigned long long)renderer_present_count(), (unsigned long long)t->addr, t->width, t->height, t->format,
                    t->target, (uint32_t)r->x[4], ct->color[0], ct->color[1], ct->color[2], ct->color[3]);
            snap_reason = "clear-texture"; snapshots_invalidate(NULL);
            alias_before_write(t, 0, "clear");
            RtState saved = st.rt;
            int32_t sc[4];
            memcpy(sc, st.scissor[0], sizeof sc);
            vk_end_pass();
            memset(&st.rt, 0, sizeof st.rt);
            st.rt.ncolor = 1;
            st.rt.color[0] = t;
            if (ct->has_view) { st.rt.cview[0] = ct->view; st.rt.has_cview[0] = 1; }
            st.rt_dirty = true;
            const int32_t *rg = ct->region;
            if (rg[3] > 0 && rg[4] > 0) { st.scissor[0][0] = rg[0]; st.scissor[0][1] = rg[1]; st.scissor[0][2] = rg[3]; st.scissor[0][3] = rg[4]; }
            else { st.scissor[0][0] = st.scissor[0][1] = 0; st.scissor[0][2] = st.scissor[0][3] = 16384; }
            clear(0, (int)r->x[6], ct->color, (uint32_t)r->x[4] ? (uint32_t)r->x[4] : 0xF, false, 0, false, 0, 0);
            vk_end_pass();
            st.rt = saved;
            memcpy(st.scissor[0], sc, sizeof sc);
            st.rt_dirty = true;
            break;
        }
        case CMD_CLEAR_DEPTH_STENCIL:
            snap_reason = "clear-depth"; snapshots_invalidate(NULL);
            if (ct_on() && st.rt.depth)
                LOG("[ct] clear-depth %p d%d s%d sc %d %d %d %d\n", (void *)st.rt.depth, r->x[0] != 0, r->x[2] != 0, st.scissor[0][0],
                    st.scissor[0][1], st.scissor[0][2], st.scissor[0][3]);
            if (st.rt.depth && naliases) {  // (copy aliases: which aspects of the depth target this clear replaces whole)
                NvnTexture *d = st.rt.depth;
                bool whole = st.scissor[0][0] <= 0 && st.scissor[0][1] <= 0 && (int64_t)st.scissor[0][0] + st.scissor[0][2] >= (int64_t)d->width &&
                             (int64_t)st.scissor[0][1] + st.scissor[0][3] >= (int64_t)d->height &&
                             !(st.rt.has_dview && (((st.rt.dview.setmask & 1) && st.rt.dview.base_level) ||
                                                   ((st.rt.dview.setmask & 2) && st.rt.dview.min_layer)));
                for (int i = 0; i < st.rt.ncolor; i++)  // (the clear covers the smallest attachment only)
                    if (st.rt.color[i] && (st.rt.color[i]->width < d->width || st.rt.color[i]->height < d->height)) whole = false;
                VkImageAspectFlags full = 0;
                if (whole && r->x[0] != 0) full |= VK_IMAGE_ASPECT_DEPTH_BIT;
                if (whole && renderer_format_has_stencil(d->format) && (r->x[2] & 0xFF) == 0xFF) full |= VK_IMAGE_ASPECT_STENCIL_BIT;
                if (!renderer_format_has_stencil(d->format)) full |= VK_IMAGE_ASPECT_STENCIL_BIT;
                if (ct_on())
                    LOG("[ct] alias clear %p full %#x (whole %d, x0 %llu x1 %#llx x2 %#llx, dview %d/%#x, ncolor %d)\n", (void *)d, full, whole,
                        (unsigned long long)r->x[0], (unsigned long long)r->x[1], (unsigned long long)r->x[2], st.rt.has_dview,
                        st.rt.dview.setmask, st.rt.ncolor);
                alias_before_write(d, full, "clear");
            }
            if (st.rt.depth && r->x[0] != 0) dlss_before_depth_clear(st.rt.depth, r->f[0]);
            if (st.rt.depth) {
                bool has_stencil = renderer_format_has_stencil(st.rt.depth->format);
                clear(-1, 0, NULL, 0, r->x[0] != 0, r->f[0], has_stencil && r->x[2] != 0, (uint32_t)r->x[1], (uint32_t)r->x[2]);
            }
            break;
        case CMD_DISPATCH: dispatch_compute((uint32_t)r->x[0], (uint32_t)r->x[1], (uint32_t)r->x[2]); break;
        case CMD_DRAW_ARRAYS: draw(r, false); break;
        case CMD_DRAW_ELEMENTS: draw(r, true); break;
        case CMD_XFB_BIND:
            if (r->x[0] < 4) xfb_buf[r->x[0]].addr = r->x[1], xfb_buf[r->x[0]].size = r->x[2];
            break;
        case CMD_XFB_BEGIN: xfb_begin(r->x[1] != 0); break;
        case CMD_XFB_END: xfb_active = false; break;
        case CMD_UPDATE_UNIFORM_BUFFER:
            memcpy((void *)(uintptr_t)(r->x[0] + r->x[2]), x, r->x[3]);
            guest_copy_flush();  // (cbuf copies shared within the submission are stale now)
            break;
        case CMD_FENCE_SYNC: {
            static int fence_flush = -1;
            if (fence_flush < 0) fence_flush = getenv("LARECOMP_FENCE_FLUSH") ? 1 : 0;
            if (fence_flush) renderer_flush();
            extern void nvn_sync_set_seq(uint64_t guest, uint64_t seq);
            if (r->x[1]) nvn_sync_set_seq(r->x[1], renderer_fence_seq());
            break;
        }
        case CMD_REPORT_COUNTER: {
            // The game times its GPU work with these (two per frame) and drops to 30 fps when that looks slow: the
            // host clock now, replaced by the GPU's time at this point once the submission is done (cq_resolve).
            uint64_t *out = (uint64_t *)(uintptr_t)r->x[1];
            uint32_t type = (uint32_t)r->x[0];
            static uint32_t seen;
            if (type < 32 && !(seen & (1u << type))) { seen |= 1u << type; LOG("[nvn] ReportCounter type %u\n", type); }
            if (type == 1) {  // SAMPLES_PASSED: the occlusion query's end (see oq_resolve)
                oq_end_segment();
                OccQ *q = &oq[cur_sub];
                if (out) {
                    uint64_t *last = oq_last_slot(out);
                    out[0] = *last ? *last : 1u << 20;  // (provisional: the previous count, or visible)
                    static int zero = -1;  // (test) LARECOMP_OCCLUSION_ZERO=1: report 0, as before the queries
                    if (zero < 0) zero = getenv("LARECOMP_OCCLUSION_ZERO") != NULL;
                    if (zero) { out[0] = 0; oq_counting = false; break; }
                    out[1] = ns_to_gpu_ticks(plat_now_ns());
                    pthread_mutex_lock(&cq_lock);
                    if (oq_counting && q->pool && q->nrep < OQ_MAX && q->n >= oq_first)
                        q->rep[q->nrep++] = (OccRep){out, (uint16_t)oq_first, (uint16_t)(q->n - oq_first)};
                    pthread_mutex_unlock(&cq_lock);
                }
                oq_counting = false;
                break;
            }
            if (type == 13 || type == 14) {  // transform feedback's primitives made / written (xfb_report), not a timing
                if (out) {
                    out[0] = 0;
                    out[1] = ns_to_gpu_ticks(plat_now_ns());
                    xfb_report(type, out);
                }
                break;
            }
            int mode = vk_counter_mode();
            static uint64_t frame_seen = ~0ull, frame_ts;
            extern uint64_t vk_frame_counter(void);
            if (mode == 1 && vk_frame_counter() != frame_seen) { frame_seen = vk_frame_counter(); frame_ts = ns_to_gpu_ticks(plat_now_ns()); }
            if (!out) break;
            out[0] = 0;
            out[1] = mode == 1 ? frame_ts : mode == 3 ? SDL_GetTicksNS() : ns_to_gpu_ticks(plat_now_ns());  // (3 legacy: ns, the old bug)
            static uint64_t *prev_out;  // (frame pacing: the pair's start)
            if (mode == 0 || mode == 2) out[1] = pace_end_counter(prev_out, out, out[1]);
            prev_out = out;
            {   // (test) LARECOMP_TEST_COUNTER_DELAY_MS=<ms>: stall the host after a frame's first counter - a slow CPU
                static double delay = -1;
                static uint64_t delayed_frame = ~0ull;
                if (delay < 0) delay = getenv("LARECOMP_TEST_COUNTER_DELAY_MS") ? atof(getenv("LARECOMP_TEST_COUNTER_DELAY_MS")) : 0;
                if (delay > 0 && vk_frame_counter() != delayed_frame) {
                    delayed_frame = vk_frame_counter();
                    SDL_DelayPrecise((Uint64)(delay * 1e6));
                }
            }
            if (mode == 2 && type == 0) {  // (type 0: timestamp)
                VkCommandBuffer cb = vk_cmd();  // (first: may begin the buffer, which resets the slot's queries)
                CounterQ *q = &cq[cur_sub];
                pthread_mutex_lock(&cq_lock);
                if (q->pool && q->n < CQ_MAX) {
                    vkCmdWriteTimestamp2(cb, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, q->pool, q->n);
                    q->out[q->n++] = out;
                }
                pthread_mutex_unlock(&cq_lock);
            }
            break;
        }
        case CMD_RESET_COUNTER:
            if ((uint32_t)r->x[0] == 1) {  // SAMPLES_PASSED: an occlusion query begins (see oq_resolve)
                oq_end_segment();
                oq_counting = true;
                oq_first = oq[cur_sub].n;
                oq_begin_segment();
            }
            break;
        case CMD_COPY_TEXTURE_TO_TEXTURE: { const TexRefRec *t = x; copy_texture(&t[0], &t[1], r->x[6]); break; }
        case CMD_DOWNSAMPLE: { const TexRefRec *t = x; copy_texture(&t[0], &t[1], 1); break; }
        case CMD_COPY_BUFFER_TO_TEXTURE: copy_buffer_to_texture(r->x[0], x); break;
        case CMD_COPY_TEXTURE_TO_BUFFER: copy_texture_to_buffer(x, r->x[3]); break;
        case CMD_COPY_BUFFER_TO_BUFFER:
            wait_why = "buffer -> buffer copy";
            renderer_flush();
            {
                static long nlog = -2;  // (debug) LARECOMP_LOG_XFB also logs these copies (decal geometry)
                if (nlog == -2) nlog = getenv("LARECOMP_LOG_XFB") ? atol(getenv("LARECOMP_LOG_XFB")) : 0;
                if (nlog > 0 && nlog--)
                    LOG("[xfb] frame %llu copy %llx -> %llx, %llu bytes\n", (unsigned long long)renderer_present_count(),
                        (unsigned long long)r->x[0], (unsigned long long)r->x[1], (unsigned long long)r->x[2]);
            }
            memmove((void *)(uintptr_t)r->x[1], (void *)(uintptr_t)r->x[0], r->x[2]);
            break;
        default: break;
        }
        p += r->size;
    }
}

// The frame's right eye (device.c backend_present, before the window's rendering begins): b, the image presented, holds
// the left one - kept aside, then the frame's lists run again. Returns the left eye's picture (b now the right one's),
// or NULL: one picture for both (stereoscopic 3D off, or a frame that wasn't kept whole). t: b's texture.
TexBackend *vk_stereo_frame(const NvnTexture *t, TexBackend *b) {
    static bool have;  // (sv.left holds a frame's left eye)
    TexBackend *d = &sv.left;
    if (sv.mode && sv.n && !sv.over && b && b->image && b->samples == 1 && (b->aspect & VK_IMAGE_ASPECT_COLOR_BIT) && sv.w == t->width && sv.h == t->height) {
        VkFormat f = raw_format(b);
        vk_end_pass();  // (first: the new image's layout barrier can't go inside a pass)
        if (d->image && (d->width != b->width || d->height != b->height || d->format != f)) {
            vk_views_forget(d);
            vk_defer_image(d->image, d->mem);
            d->image = VK_NULL_HANDLE, d->mem = VK_NULL_HANDLE;
        }
        VkCommandBuffer cb = vk_cmd();
        if (!d->image) {
            VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = f,
                                    .extent = {b->width, b->height, 1}, .mipLevels = 1, .arrayLayers = 1,
                                    .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                    .usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT};
            VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
            VK_CHECK(vmaCreateImage(g_vk.vma, &ci, &ai, &d->image, &d->mem, NULL));
            d->format = f; d->width = b->width; d->height = b->height; d->depth = 1; d->layers = 1; d->levels = 1;
            d->samples = 1; d->aspect = VK_IMAGE_ASPECT_COLOR_BIT; d->base_type = VK_IMAGE_VIEW_TYPE_2D;
            vk_image_init_layout(cb, d->image, d->aspect);
        }
        vk_full_barrier(cb);
        VkImageCopy cp = {.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                          .extent = {b->width, b->height, 1}};
        vkCmdCopyImage(cb, b->image, VK_IMAGE_LAYOUT_GENERAL, d->image, VK_IMAGE_LAYOUT_GENERAL, 1, &cp);
        vk_full_barrier(cb);
        __typeof__(st) *now = malloc(sizeof st);
        *now = st;
        sv.second = true;
        guest_copy_flush();
        for (int i = 0; i < sv.n; i++) {
            st = sv.l[i].at;
            st.rt_dirty = true;
            exec_list(sv.l[i].handle, 0);
        }
        vk_end_pass();
        sv.second = false;
        guest_copy_flush();
        st = *now;
        st.rt_dirty = true;
        free(now);
        have = true;
    } else if (sv.mode && sv.n) have = false;
    TexBackend *left = sv.mode && have && d->image && b && d->width == b->width && d->height == b->height ? d : NULL;
    // the next frame
    int want = g_settings.stereo;
    if (want != sv.mode) {
        LOG("[stereo] stereoscopic 3D %s\n", want == STEREO_HALF ? "side by side, half width" : want ? "side by side, full width" : "off");
        if (want && !sv.l) sv.l = malloc(STEREO_LISTS * sizeof *sv.l);
        if (!want) free(sv.l), sv.l = NULL;
        have = false;
    }
    static float depth, screen;
    if (want && (depth != g_settings.stereo_depth || screen != g_settings.stereo_screen)) {
        depth = g_settings.stereo_depth, screen = g_settings.stereo_screen;
        LOG("[stereo] 3D depth %d%%, the screen %.2f m away%s, %d command lists a frame\n", g_settings.stereo_depth,
            g_settings.stereo_screen, g_settings.stereo_swap ? ", eyes swapped" : "", sv.n);
    }
    sv.mode = sv.l ? want : 0;
    sv.n = 0, sv.over = false;
    sv.w = t->width, sv.h = t->height;
    return left;
}

void backend_execute(uint64_t handle) {
    if (sv.mode) {  // (kept for the right eye)
        if (sv.n < STEREO_LISTS) sv.l[sv.n].handle = handle, sv.l[sv.n].at = st, sv.n++;
        else sv.over = true;
    }
    gmem_grow();  // (macOS: the heap window grown before this list records anything)
    PROF_T0();
    exec_list(handle, 0);
    PROF_ADD(prof_exec);
    if (prof) cum_exec += SDL_GetTicksNS() - prof_t0_;
    static int sync_submit = -1;
    if (sync_submit < 0) sync_submit = getenv("LARECOMP_SYNC_SUBMIT") ? 1 : 0;
    if (sync_submit) renderer_flush();
    else renderer_submit();
}
