// A port's save sync (recomp_saves_sync.h, recomp_saves_c.h), shared by the ports.
#include "recomp_saves_sync.h"

#include "recomp_saves_c.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <mutex>
#include <set>
#include <thread>

namespace recomp_saves {
namespace {
namespace fs = std::filesystem;
using namespace std::chrono;

constexpr milliseconds kQuiet{3000};   // a save is finished once its writes stop this long
constexpr seconds kRetryLauncher{15};  // an unreachable server is asked again this often before boot
constexpr seconds kRetryPlaying{60};   // and during play
constexpr seconds kBootWait{3};        // the game's start waits this long at most for the check
constexpr seconds kFinishWait{4};      // and quitting for the last upload
constexpr size_t kBackupsKept = 10;
constexpr const char* kCheckedEnv = "RECOMP_SAVES_CHECKED";  // pause() tells the game's process its launcher checked

void setEnv(const char* name, const char* value) {
#ifdef _WIN32
    _putenv_s(name, value ? value : "");
#else
    if (value)
        setenv(name, value, 1);
    else
        unsetenv(name);
#endif
}

// (made once and never destroyed: the worker thread may still be waiting when the program exits,
// and glibc's condition variable destructor would wait for it forever)
template <typename T>
T& forever() {
    return *new T();
}
std::mutex& s_mu = forever<std::mutex>();  // everything here but the atomics
std::condition_variable& s_cv = forever<std::condition_variable>();
bool s_on = false;
SyncSetup& s_setup = forever<SyncSetup>();
SyncStatus& s_status = forever<SyncStatus>();
Server& s_server = forever<Server>();
std::string& s_statePath = forever<std::string>();
std::string& s_backupDir = forever<std::string>();
SyncState& s_state = forever<SyncState>();      // what this device last synced (s_statePath)
Revision& s_serverHead = forever<Revision>();  // a conflict's other side
// requests to the worker, and what it is doing
bool s_wantCheck = false, s_wantKeepLocal = false, s_wantUseServer = false, s_wantFinish = false, s_wantUpload = false;
bool s_busy = false, s_checkDone = false, s_finished = false, s_paused = false;
// the player chose the server's save after the game had started: it waits in save-sync/ for the
// next start (s_pendingZip, and its revision in s_pendingMeta), and nothing goes up meanwhile
bool s_pending = false;
std::string& s_pendingZip = forever<std::string>();
std::string& s_pendingMeta = forever<std::string>();
steady_clock::time_point s_nextRetry{};
unsigned s_seenSeq = 0;  // the write count the last read of the save saw (worker)

// Held while the engine reads the save's files (milliseconds), and taken by writeBegin(): the game
// never starts a write while a file is open here (on Windows an open file cannot be replaced by a
// rename, the way many ports commit a save), and a read never sees half a write.
std::mutex& s_ioMu = forever<std::mutex>();
std::atomic<unsigned> s_writeSeq{0};    // odd while the game writes its save
std::atomic<int64_t> s_lastWriteMs{0};  // when it last did
std::atomic<int> s_depth{0};            // nested writeBegin()s

int64_t nowMs() { return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count(); }

std::string utf8(const fs::path& p) {
    const auto s = p.u8string();
    return std::string(s.begin(), s.end());
}
fs::path u8path(const std::string& s) {
#if defined(__cpp_char8_t)
    return fs::path(std::u8string(s.begin(), s.end()));
#else
    return fs::u8path(s);
#endif
}

void logLine(const std::string& line) {
    if (s_setup.log) {
        s_setup.log(line);
    } else {
        fprintf(stderr, "[sync] %s\n", line.c_str());
        fflush(stderr);
    }
}
void logf(const char* line) { logLine(line); }
template <typename... A>
void logf(const char* fmt, A... args) {
    char buf[1024];
    snprintf(buf, sizeof buf, fmt, args...);
    logLine(buf);
}

std::string kb(size_t bytes) {
    char buf[32];
    if (bytes >= 10u << 20)
        snprintf(buf, sizeof buf, "%.0f MB", double(bytes) / 1048576.0);
    else
        snprintf(buf, sizeof buf, "%.0f KB", double(bytes) / 1024.0);
    return buf;
}

std::string localStamp(time_t t, const char* fmt) {
    struct tm tm = {};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[64];
    strftime(buf, sizeof buf, fmt, &tm);
    return buf;
}

time_t toTimeT(fs::file_time_type t) {
    const auto sys = time_point_cast<system_clock::duration>(t - fs::file_time_type::clock::now() + system_clock::now());
    return system_clock::to_time_t(sys);
}

bool sameNameFolded(const std::string& a, const std::string& b) {
    return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) {
               return tolower(static_cast<unsigned char>(x)) == tolower(static_cast<unsigned char>(y));
           });
}

// --- the local save -------------------------------------------------------------------------
struct Local {
    bool read = false;  // false: could not be read (the game kept writing it, or an error)
    std::string bundle;
    std::string sha;   // "" when there is no save, or nothing in it worth keeping
    std::string when;  // its last change, local time
    size_t files = 0;
    unsigned seq = 0;
    std::string error;  // LocalSave::error: no save, and nothing to touch
};

LocalSave readNow() {
    if (s_setup.readLocal) return s_setup.readLocal();
    return readFolder(s_setup.saveDir, s_setup.skip);
}

// reads the save between the game's writes
Local readLocal() {
    Local l;
    LocalSave save;
    for (int attempt = 0; attempt < 60 && !l.read; attempt++) {
        {
            std::lock_guard io(s_ioMu);
            const unsigned before = s_writeSeq.load();
            if (!(before & 1)) {
                save = readNow();
                if (save.readable && s_writeSeq.load() == before) {
                    l.read = true;
                    l.seq = before;
                    break;
                }
            }
        }
        std::this_thread::sleep_for(milliseconds(50));
    }
    if (!l.read) return l;
    l.error = save.error;
    if (!l.error.empty()) return l;
    l.files = save.files.size();
    if (!save.files.empty()) {
        l.bundle = makeBundle(save.files);
        if (save.keep) l.sha = sha256Hex(l.bundle);
    }
    l.when = save.when;
    return l;
}

std::string describe(const Local& l) {
    if (!l.read) return "unreadable";
    if (l.files == 0) return "no save";
    if (l.sha.empty()) return "nothing worth keeping";
    return std::to_string(l.files) + (l.files == 1 ? " file" : " files") + ", " + kb(l.bundle.size()) +
           (l.when.empty() ? "" : ", changed " + l.when);
}

// Backs the local save up, then puts the server's in its place. Before boot only.
bool installBundle(const std::string& bundle, std::string& err) {
    std::vector<BundleFile> files;
    if (!readBundle(bundle, files, err)) return false;
    if (files.empty()) {
        err = "the server's save is empty";
        return false;
    }
    if (files.size() > kMaxSaveFiles) {
        err = "the server's save has too many files to be one";
        return false;
    }
    const Local current = readLocal();
    if (!current.error.empty()) {
        err = current.error;
        return false;
    }
    if (current.read && current.files > 0) {
        std::error_code ec;
        fs::create_directories(u8path(s_backupDir), ec);
        const std::string prefix = s_setup.game + "-" + s_setup.set + "-";
        const std::string stamp = prefix + localStamp(time(nullptr), "%Y%m%d-%H%M%S");
        std::string name = stamp + ".zip";
        for (int n = 2; fs::exists(u8path(s_backupDir) / u8path(name), ec) && n < 100; n++)
            name = stamp + "-" + std::to_string(n) + ".zip";
        if (!writeFileAtomic(utf8(u8path(s_backupDir) / u8path(name)), current.bundle)) {
            err = "could not back up this device's save in " + s_backupDir;
            return false;
        }
        std::vector<fs::path> backups;
        for (const auto& e : fs::directory_iterator(u8path(s_backupDir), ec)) {
            const std::string n = utf8(e.path().filename());
            if (n.rfind(prefix, 0) == 0 && e.path().extension() == ".zip") backups.push_back(e.path());
        }
        std::sort(backups.begin(), backups.end());  // (the names sort by time)
        for (size_t i = 0; i + kBackupsKept < backups.size(); i++) fs::remove(backups[i], ec);
        logf("this device's save backed up as %s", utf8(u8path(s_backupDir) / u8path(name)).c_str());
    }
    std::lock_guard lk(s_mu);
    if (s_status.booted) {
        err = "the game has already started";
        return false;
    }
    return s_setup.install ? s_setup.install(files, err) : installFolder(s_setup.saveDir, s_setup.skip, files, err);
}

// --- results ------------------------------------------------------------------------------
void setStatus(Phase p, const std::string& text) {
    std::lock_guard lk(s_mu);
    s_status.phase = p;
    s_status.text = text;
}

void synced(const Revision& head, const std::string& text) {
    std::lock_guard lk(s_mu);
    s_state = {head.rev, head.sha256};
    if (!saveState(s_statePath, s_state)) logf("could not write %s", s_statePath.c_str());
    s_status.phase = Phase::Synced;
    s_status.text = text;
}

std::string from(const Revision& r) {
    return "revision " + std::to_string(r.rev) + ", from " + (r.device.empty() ? "?" : r.device) + " at " +
           localTime(r.uploaded) + (r.note.empty() ? "" : ", " + r.note);
}

void conflict(const Revision& head, const Local& l) {
    logf("conflict: the server's save (%s) and this device's (%s) both changed since revision %d", from(head).c_str(),
         describe(l).c_str(), s_state.rev);
    std::lock_guard lk(s_mu);
    s_serverHead = head;
    s_status.phase = Phase::Conflict;
    s_status.text = (head.device.empty() ? std::string("Another device") : head.device) +
                    " and this device both changed the save since they last synced.";
    s_status.localWhen = l.when;
    s_status.serverDevice = head.device;
    s_status.serverWhen = localTime(head.uploaded);
    s_status.serverNote = head.note;
    s_status.serverRev = head.rev;
}

void failed(Status st, const std::string& err, const char* doing) {
    logf("%s: %s (%s)", doing, statusName(st), err.c_str());
    if (st == Status::Offline) {
        {
            std::lock_guard lk(s_mu);
            s_nextRetry = steady_clock::now() + (s_status.booted ? kRetryPlaying : kRetryLauncher);
        }
        setStatus(Phase::Offline,
                  "The save server is not reachable: this device's save is used, and goes up when the server is back.");
    } else {
        setStatus(Phase::Failed, "Save sync failed: " + err + ".");
    }
}

std::string note() {
    if (!s_setup.note) return {};
    std::string n = s_setup.note();
    if (n.size() > 200) n.resize(200);
    return n;
}

void upload(const Local& l, int base, bool force, const char* why) {
    setStatus(Phase::Uploading, "Uploading the save...");
    Revision head;
    std::string err;
    const auto t0 = steady_clock::now();
    const Status st = s_server.upload(s_setup.game, s_setup.set, l.bundle, base, force, note(), head, err);
    const long ms = long(duration_cast<milliseconds>(steady_clock::now() - t0).count());
    if (st == Status::Created || st == Status::Unchanged) {
        logf("%s: uploaded as revision %d (%s, %s, %ld ms)%s", why, head.rev, kb(l.bundle.size()).c_str(),
             statusName(st), ms, force ? ", over the server's newer one" : "");
        synced(head, "Saved to the server at " + localTime(utcNow()) + " (revision " + std::to_string(head.rev) + ").");
    } else if (st == Status::Conflict) {
        conflict(head, l);
    } else {
        failed(st, err, why);
    }
}

bool download(const Revision& head, const char* why) {
    setStatus(Phase::Downloading, "Downloading the save from " + (head.device.empty() ? "the server" : head.device) + "...");
    std::string bundle, err;
    const auto t0 = steady_clock::now();
    const Status d = s_server.download(s_setup.game, s_setup.set, head, bundle, err);
    const long ms = long(duration_cast<milliseconds>(steady_clock::now() - t0).count());
    if (d != Status::Ok) {
        failed(d, err, "download");
        return false;
    }
    if (!installBundle(bundle, err)) {
        logf("the server's save was not put in place: %s", err.c_str());
        setStatus(Phase::Failed, "The server's save was not used: " + err + ".");
        return false;
    }
    logf("%s: downloaded the server's save (%s, %s, %ld ms)", why, from(head).c_str(), kb(bundle.size()).c_str(), ms);
    {
        std::lock_guard lk(s_mu);
        s_seenSeq = s_writeSeq.load();
    }
    synced(head, "Using the save from the server (" + from(head) + ").");
    return true;
}

// --- the worker's jobs ----------------------------------------------------------------------
void applyPending();

// Before the game starts: what the server has against what this device has
void check() {
    applyPending();
    {
        std::lock_guard lk(s_mu);
        s_state = loadState(s_statePath);  // (another process, the game's, may have synced since)
    }
    setStatus(Phase::Checking, "Asking the save server...");
    Revision head;
    std::string err;
    const auto t0 = steady_clock::now();
    const Status st = s_server.head(s_setup.game, s_setup.set, head, err);
    const long ms = long(duration_cast<milliseconds>(steady_clock::now() - t0).count());
    const Local l = readLocal();
    {
        std::lock_guard lk(s_mu);
        s_seenSeq = l.seq;
    }
    if (st != Status::Ok && st != Status::NotFound) {
        failed(st, err, "start check");
        return;
    }
    if (!l.error.empty()) {
        logf("start check: %s; save sync stops", l.error.c_str());
        setStatus(Phase::Failed, "Save sync is off: " + l.error + ".");
        return;
    }
    if (!l.read) {
        logf("start check: this device's save could not be read; asked again in a moment");
        std::lock_guard lk(s_mu);
        s_nextRetry = steady_clock::now() + seconds(2);
        s_status.phase = Phase::Offline;
        s_status.text = "Reading this device's save...";
        return;
    }
    const Revision* server = st == Status::Ok ? &head : nullptr;
    const Plan p = plan(l.sha, s_state, server);
    logf("start check (%ld ms): server %s; this device %s, last synced revision %d -> %s", ms,
         server ? from(head).c_str() : "has none", describe(l).c_str(), s_state.rev, planName(p));
    switch (p) {
    case Plan::Nothing:
        setStatus(Phase::Synced, "Nothing saved yet, here or on the server.");
        break;
    case Plan::InSync:
        synced(head, "Up to date with the server (" + from(head) + ").");
        break;
    case Plan::Upload:
        upload(l, server ? s_state.rev : 0, false, "start check");
        break;
    case Plan::Download:
        if (status().booted) {  // (the check outlasted beforeBoot's wait)
            logf("the game started before the download: the server's save waits for the next start");
            setStatus(Phase::Synced, "The server has a newer save (" + from(head) + "): it is used from the next start.");
            break;
        }
        download(head, "start check");
        break;
    case Plan::Conflict:
        conflict(head, l);
        break;
    }
}

// During play (and quitting): a save the game changed goes up
void syncPlayed(bool quitting) {
    {
        std::lock_guard lk(s_mu);
        if (s_status.phase == Phase::Conflict) return;  // the player picks first (keepLocal, or the next start)
        if (s_pending) return;                         // (the server's save replaces this one at the next start)
        if (quitting && s_status.phase == Phase::Offline) {
            logf("quitting while the server is not reachable: the save goes up at the next start");
            return;
        }
    }
    const Local l = readLocal();
    if (!l.error.empty()) {
        setStatus(Phase::Failed, "Save sync is off: " + l.error + ".");
        return;
    }
    {
        std::lock_guard lk(s_mu);
        if (!l.read || l.sha.empty()) return;
        if (l.sha == s_state.sha256 && s_status.phase != Phase::Offline && s_status.phase != Phase::Failed) return;
    }
    upload(l, s_state.rev, false, quitting ? "quitting" : "save written");
}

void keepLocalNow() {
    const Local l = readLocal();
    if (!l.error.empty()) {
        setStatus(Phase::Failed, "Save sync is off: " + l.error + ".");
        return;
    }
    if (!l.read || l.sha.empty()) {
        setStatus(Phase::Failed, "This device has no save to keep.");
        return;
    }
    int base;
    {
        std::lock_guard lk(s_mu);
        base = s_serverHead.rev > 0 ? s_serverHead.rev : s_state.rev;
        s_seenSeq = l.seq;
    }
    logf("conflict: the player kept this device's save");
    upload(l, base, true, "kept this device's save");
}

void useServerNow() {
    Revision head;
    bool booted;
    {
        std::lock_guard lk(s_mu);
        head = s_serverHead;
        booted = s_status.booted;
    }
    logf("conflict: the player chose the server's save (%s)%s", from(head).c_str(), booted ? ", for the next start" : "");
    if (!booted) {
        download(head, "chose the server's save");
        return;
    }
    // the game has its save already: the server's waits in save-sync/ and takes its place at the next start
    setStatus(Phase::Downloading, "Downloading the save from " + (head.device.empty() ? "the server" : head.device) + "...");
    std::string bundle, err;
    const Status d = s_server.download(s_setup.game, s_setup.set, head, bundle, err);
    if (d != Status::Ok || !writeFileAtomic(s_pendingZip, bundle) || !saveState(s_pendingMeta, {head.rev, head.sha256})) {
        if (d == Status::Ok) err = "could not write " + s_pendingZip;
        logf("the server's save was not kept for the next start: %s", err.c_str());
        std::lock_guard lk(s_mu);
        s_status.phase = Phase::Conflict;
        s_status.text = "The server's save could not be downloaded (" + err + "). Pick again, or start the game again later.";
        return;
    }
    logf("the server's save (%s, %s) replaces this device's at the next start", from(head).c_str(), kb(bundle.size()).c_str());
    std::lock_guard lk(s_mu);
    s_pending = true;
    s_status.phase = Phase::Synced;
    s_status.text = "The server's save (" + from(head) + ") replaces this device's at the next start: quit and start the game again.";
}

// The server's save the player chose during the last session goes in place (before boot)
void applyPending() {
    std::error_code ec;
    if (s_pendingZip.empty() || !fs::exists(u8path(s_pendingZip), ec)) return;
    const SyncState meta = loadState(s_pendingMeta);
    std::string bundle, err;
    if (!readFile(s_pendingZip, bundle) || meta.rev <= 0) {
        err = "it cannot be read";
    } else if (sha256Hex(bundle) != meta.sha256) {
        err = "it is damaged";
    } else if (installBundle(bundle, err)) {
        std::lock_guard lk(s_mu);
        s_state = meta;
        if (!saveState(s_statePath, s_state)) logf("could not write %s", s_statePath.c_str());
        s_seenSeq = s_writeSeq.load();
        s_pending = false;
    }
    if (err.empty())
        logf("the server's save chosen last time (revision %d) is in place", meta.rev);
    else
        logf("the server's save chosen last time was not put in place: %s", err.c_str());
    fs::remove(u8path(s_pendingZip), ec);
    fs::remove(u8path(s_pendingMeta), ec);
}

void worker() {
    std::unique_lock lk(s_mu);
    for (;;) {
        s_cv.wait_for(lk, milliseconds(500), [] {
            return s_wantCheck || s_wantKeepLocal || s_wantUseServer || s_wantFinish || s_wantUpload;
        });
        void (*job)() = nullptr;
        if (s_paused) continue;  // (the game's process syncs meanwhile)
        if (s_wantCheck) {
            s_wantCheck = false;
            if (!s_status.booted) job = check;
        } else if (s_wantKeepLocal) {
            s_wantKeepLocal = false;
            job = keepLocalNow;
        } else if (s_wantUseServer) {
            s_wantUseServer = false;
            if (!s_pending) job = useServerNow;
        } else if (!s_status.booted && !s_wantFinish && s_status.phase == Phase::Offline &&
                   steady_clock::now() >= s_nextRetry) {
            job = check;  // (before boot: the server may be back)
        } else if (s_status.booted || s_wantFinish || s_wantUpload) {
            // a finished save write, or a server that was away
            const unsigned seq = s_writeSeq.load();
            const bool written = seq != s_seenSeq && !(seq & 1);
            const bool quiet = nowMs() - s_lastWriteMs.load() >= kQuiet.count();
            const bool retry = s_status.phase == Phase::Offline && steady_clock::now() >= s_nextRetry;
            if (s_wantFinish || s_wantUpload || (written && quiet) || retry) {
                if (!(seq & 1)) s_seenSeq = seq;  // (whatever syncPlayed finds: no retry before the next write)
                if (retry) s_nextRetry = steady_clock::now() + kRetryPlaying;
                const bool quitting = s_wantFinish;
                s_wantUpload = false;
                s_busy = true;
                lk.unlock();
                syncPlayed(quitting);
                lk.lock();
                s_busy = false;
                if (quitting) {
                    s_wantFinish = false;
                    s_finished = true;
                }
                s_cv.notify_all();
                continue;
            }
        }
        if (!job) continue;
        s_busy = true;
        lk.unlock();
        job();
        lk.lock();
        s_busy = false;
        if (job == check) s_checkDone = true;
        s_cv.notify_all();
    }
}

}  // namespace

// --- the folder reader and writer ---------------------------------------------------------------
bool wildcardMatch(const std::string& pattern, const std::string& name) {
    size_t p = 0, n = 0, star = std::string::npos, mark = 0;
    while (n < name.size()) {
        if (p < pattern.size() && pattern[p] == '*') {
            star = p++;
            mark = n;
        } else if (p < pattern.size() && pattern[p] == name[n]) {
            p++;
            n++;
        } else if (star != std::string::npos) {
            p = star + 1;
            n = ++mark;
        } else {
            return false;
        }
    }
    while (p < pattern.size() && pattern[p] == '*') p++;
    return p == pattern.size();
}

namespace {
bool skipped(const std::string& rel, const std::vector<std::string>& skip) {
    if (rel.size() > 9 && rel.compare(rel.size() - 9, 9, ".sync-tmp") == 0) return true;
    for (const std::string& pat : skip)
        if (wildcardMatch(pat, rel)) return true;
    return false;
}

// the save's files under dir: names relative to it, '/' between folders
bool listFolder(const std::string& dir, const std::vector<std::string>& skip, std::vector<std::pair<std::string, fs::path>>& out,
                fs::file_time_type* newest) {
    out.clear();
    std::error_code ec;
    const fs::path root = u8path(dir);
    if (dir.empty() || !fs::is_directory(root, ec)) return true;  // (no save yet)
    fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end;
    if (ec) return false;
    for (; it != end; it.increment(ec)) {
        if (ec) return false;
        if (!it->is_regular_file(ec)) continue;
        const auto rel = it->path().lexically_relative(root).generic_u8string();
        std::string name(rel.begin(), rel.end());
        std::replace(name.begin(), name.end(), '\\', '/');
        if (skipped(name, skip)) continue;
        if (newest) {
            const auto t = it->last_write_time(ec);
            if (!ec && t > *newest) *newest = t;
        }
        out.emplace_back(name, it->path());
    }
    return true;
}
}  // namespace

LocalSave readFolder(const std::string& dir, const std::vector<std::string>& skip) {
    LocalSave save;
    std::vector<std::pair<std::string, fs::path>> list;
    fs::file_time_type newest = fs::file_time_type::min();
    if (!listFolder(dir, skip, list, &newest)) {
        save.readable = false;
        return save;
    }
    uint64_t total = 0;
    for (const auto& entry : list) {
        std::error_code ec;
        const uintmax_t size = fs::file_size(entry.second, ec);
        if (!ec) total += size;
    }
    if (list.size() > kMaxSaveFiles || total > kMaxSaveBytes) {
        save.error = dir + " holds " + std::to_string(list.size()) + " files, " + std::to_string(total >> 20) +
                     " MB: too much for a save (is it the right folder?)";
        return save;
    }
    for (const auto& [name, path] : list) {
        BundleFile f;
        f.name = name;
        if (!readFile(utf8(path), f.data)) {
            save.readable = false;  // (being replaced right now, or locked)
            return save;
        }
        save.files.push_back(std::move(f));
    }
    save.keep = !save.files.empty();
    if (!save.files.empty() && newest != fs::file_time_type::min())
        save.when = localStamp(toTimeT(newest), "%Y-%m-%d %H:%M");
    return save;
}

bool installFolder(const std::string& dir, const std::vector<std::string>& skip, const std::vector<BundleFile>& files,
                   std::string& err) {
    std::error_code ec;
    const fs::path root = u8path(dir);
    std::vector<std::pair<std::string, fs::path>> before;
    if (!listFolder(dir, skip, before, nullptr)) {
        err = "cannot read " + dir;
        return false;
    }
    if (before.size() > kMaxSaveFiles || files.size() > kMaxSaveFiles) {
        err = dir + " holds too many files to be a save";
        return false;
    }
    for (const BundleFile& f : files) {
        if (skipped(f.name, skip)) continue;  // (not this device's to replace)
        const fs::path path = root / u8path(f.name);
        fs::create_directories(path.parent_path(), ec);
        if (!writeFileAtomic(utf8(path), f.data)) {
            err = "could not write " + utf8(path);
            return false;
        }
    }
    // the local save's files the server's save does not have (names compared without case: on
    // Windows "Save.bin" and "save.bin" are the same file)
    for (const auto& entry : before) {
        const std::string& name = entry.first;
        const bool kept = std::any_of(files.begin(), files.end(), [&](const BundleFile& f) { return sameNameFolded(f.name, name); });
        if (!kept) fs::remove(entry.second, ec);
    }
    return true;
}

// --- the port's calls ---------------------------------------------------------------------------
const char* phaseName(Phase p) {
    switch (p) {
    case Phase::Off: return "off";
    case Phase::Checking: return "checking";
    case Phase::Synced: return "synced";
    case Phase::Uploading: return "uploading";
    case Phase::Downloading: return "downloading";
    case Phase::Conflict: return "conflict";
    case Phase::Offline: return "offline";
    case Phase::Failed: return "failed";
    }
    return "?";
}

bool start(const SyncSetup& setup) {
    {
        std::lock_guard lk(s_mu);
        if (s_on) return true;
        s_setup = setup;
    }
    if (setup.game.empty() || setup.userDir.empty() || (setup.saveDir.empty() && !(setup.readLocal && setup.install)))
        return false;
    const fs::path user = u8path(setup.userDir);
    const std::string cfgPath = utf8(user / "save_server.json");
    std::error_code ec;
    if (!fs::exists(u8path(cfgPath), ec)) return false;  // (save sync is off: the menu shows nothing of it)
    if (const char* off = getenv("RECOMP_SAVES_OFF"); off && *off && strcmp(off, "0") != 0) {
        logf("off for this run (RECOMP_SAVES_OFF)");
        return false;
    }
    Config cfg;
    std::string err;
    if (!loadConfig(cfgPath, cfg, err)) {
        logf("%s: %s; save sync is off", cfgPath.c_str(), err.c_str());
        std::lock_guard lk(s_mu);
        s_status.phase = Phase::Failed;
        s_status.text = "Save sync is off: " + cfgPath + ": " + err + ".";
        return false;
    }
    const fs::path dir = user / "save-sync";
    fs::create_directories(dir, ec);
    s_statePath = utf8(dir / u8path(setup.game + "-" + setup.set + ".json"));
    s_backupDir = utf8(dir / "backups");
    s_pendingZip = utf8(dir / u8path(setup.game + "-" + setup.set + ".pending.zip"));
    s_pendingMeta = utf8(dir / u8path(setup.game + "-" + setup.set + ".pending.json"));
    s_state = loadState(s_statePath);
    if (const char* checked = getenv(kCheckedEnv); checked && strcmp(checked, "1") == 0 && !s_setup.checkedByLauncher) {
        s_setup.checkedByLauncher = true;  // (a launcher that paused for this process said so)
        logf("started by the port's launcher, which checked with the server just now");
    }
    s_server.config = cfg;
    s_server.http = setup.http ? setup.http : HttpFn(plainHttp);
    s_server.portVersion = setup.portVersion;
    logf("on: server %s as %s; game %s, set %s, save %s; last synced revision %d", cfg.url.c_str(),
         cfg.device.empty() ? "(unnamed device)" : cfg.device.c_str(), setup.game.c_str(), setup.set.c_str(),
         setup.saveDir.empty() ? "(the port's own)" : setup.saveDir.c_str(), s_state.rev);
    {
        std::lock_guard lk(s_mu);
        s_on = true;
        if (s_setup.checkedByLauncher) {
            s_checkDone = true;
            s_status.phase = Phase::Synced;
            s_status.text = "Checked with the server before the game started.";
        } else {
            s_wantCheck = true;
            s_status.phase = Phase::Checking;
            s_status.text = "Asking the save server...";
        }
    }
    std::thread(worker).detach();
    return true;
}

bool active() {
    std::lock_guard lk(s_mu);
    return s_on;
}

void beforeBoot() {
    std::unique_lock lk(s_mu);
    if (!s_on || s_status.booted) return;
    const auto t0 = steady_clock::now();
    const bool done = s_cv.wait_for(lk, kBootWait, [] {
        return s_checkDone && !s_busy && !s_wantCheck && !s_wantUseServer && !s_wantKeepLocal;
    });
    s_status.booted = true;
    const long ms = long(duration_cast<milliseconds>(steady_clock::now() - t0).count());
    const std::string text = s_status.text;
    lk.unlock();
    logf("the game starts (waited %ld ms%s): %s", ms, done ? "" : ", the check was not done", text.c_str());
}

void writeBegin() {
    std::lock_guard io(s_ioMu);  // (waits only while the engine is reading the save's files)
    if (s_depth.fetch_add(1) == 0) s_writeSeq.fetch_add(1);
}

void writeEnd() {
    s_lastWriteMs = nowMs();
    if (s_depth.fetch_sub(1) == 1) {
        s_writeSeq.fetch_add(1);
        s_cv.notify_all();
    }
}

void saveWritten() {
    writeBegin();
    writeEnd();
}

void finish() {
    std::unique_lock lk(s_mu);
    if (!s_on) return;
    s_finished = false;
    s_wantFinish = true;
    s_cv.notify_all();
    if (!s_cv.wait_for(lk, kFinishWait, [] { return s_finished; })) {
        lk.unlock();
        logf("quitting before the last upload finished: it goes up at the next start");
    }
}

SyncStatus status() {
    std::lock_guard lk(s_mu);
    return s_status;
}

void keepLocal() {
    std::lock_guard lk(s_mu);
    if (!s_on || s_status.phase != Phase::Conflict) return;
    s_wantKeepLocal = true;
    s_cv.notify_all();
}

void useServer() {
    std::lock_guard lk(s_mu);
    if (!s_on || s_status.phase != Phase::Conflict) return;
    s_wantUseServer = true;
    s_cv.notify_all();
}

void retry() {
    std::lock_guard lk(s_mu);
    if (!s_on || s_status.phase == Phase::Conflict || s_busy) return;
    if (s_status.booted)
        s_wantUpload = true;
    else
        s_wantCheck = true;
    s_cv.notify_all();
}

void pause() {
    std::unique_lock lk(s_mu);
    if (!s_on) return;
    s_paused = true;
    s_cv.wait_for(lk, seconds(10), [] { return !s_busy; });  // (an upload or download in flight finishes)
    s_status.booted = true;
    // the game's process skips its own check, unless there is a conflict for it to show
    setEnv(kCheckedEnv, s_status.phase == Phase::Conflict ? nullptr : "1");
}

void resume() {
    std::lock_guard lk(s_mu);
    if (!s_on) return;
    s_paused = false;
    setEnv(kCheckedEnv, nullptr);
    s_status.booted = false;
    s_checkDone = false;
    s_wantCheck = true;
    s_status.phase = Phase::Checking;
    s_status.text = "Asking the save server...";
    s_cv.notify_all();
}

}  // namespace recomp_saves

// --- the C interface (recomp_saves_c.h) -----------------------------------------------------------
namespace {
void copyText(char* out, size_t size, const std::string& s) {
    const size_t n = std::min(size - 1, s.size());
    memcpy(out, s.data(), n);
    out[n] = '\0';
}
}  // namespace

extern "C" {

int recomp_saves_start(const RecompSavesSetup* c) {
    if (!c || !c->game || !c->user_dir || !c->save_dir) return 0;
    recomp_saves::SyncSetup s;
    s.game = c->game;
    if (c->set && *c->set) s.set = c->set;
    s.userDir = c->user_dir;
    s.saveDir = c->save_dir;
    if (c->skip)
        for (const char* const* p = c->skip; *p; p++) s.skip.emplace_back(*p);
    if (c->port_version) s.portVersion = c->port_version;
    if (c->log) {
        void (*log)(const char*) = c->log;
        s.log = [log](const std::string& line) { log(line.c_str()); };
    }
    if (c->note) {
        const char* (*note)(void) = c->note;
        s.note = [note]() {
            const char* n = note();
            return std::string(n ? n : "");
        };
    }
    s.checkedByLauncher = c->checked_by_launcher != 0;
    return recomp_saves::start(s) ? 1 : 0;
}

int recomp_saves_active(void) { return recomp_saves::active() ? 1 : 0; }
void recomp_saves_before_boot(void) { recomp_saves::beforeBoot(); }
void recomp_saves_write_begin(void) { recomp_saves::writeBegin(); }
void recomp_saves_write_end(void) { recomp_saves::writeEnd(); }
void recomp_saves_saved(void) { recomp_saves::saveWritten(); }
void recomp_saves_finish(void) { recomp_saves::finish(); }
void recomp_saves_keep_local(void) { recomp_saves::keepLocal(); }
void recomp_saves_use_server(void) { recomp_saves::useServer(); }
void recomp_saves_retry(void) { recomp_saves::retry(); }
void recomp_saves_pause(void) { recomp_saves::pause(); }
void recomp_saves_resume(void) { recomp_saves::resume(); }

void recomp_saves_status(RecompSavesStatus* out) {
    if (!out) return;
    const recomp_saves::SyncStatus st = recomp_saves::status();
    memset(out, 0, sizeof *out);
    out->phase = int(st.phase);
    out->booted = st.booted ? 1 : 0;
    out->server_rev = st.serverRev;
    copyText(out->text, sizeof out->text, st.text);
    copyText(out->local_when, sizeof out->local_when, st.localWhen);
    copyText(out->server_device, sizeof out->server_device, st.serverDevice);
    copyText(out->server_when, sizeof out->server_when, st.serverWhen);
    copyText(out->server_note, sizeof out->server_note, st.serverNote);
}

}  // extern "C"
