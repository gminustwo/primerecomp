#pragma once
// The recomp-saves client, shared by the ports (copy this file and recomp_saves_client.cpp into a
// port's source; keep them the same everywhere). C++17 and the standard library only (on Windows
// the port links ws2_32 for plainHttp). recomp_saves_sync.h builds a port's whole save sync on
// it; a port can also use these parts directly with its own HTTP function (HttpFn). The server
// and its API: the recomp-saves project's README.
//
// A save set's files travel as one bundle: a zip without compression whose entries have fixed
// times, so the same files always make the same bytes and the same SHA-256. A device remembers
// the revision and SHA-256 it last synced (SyncState); plan() compares that, the local bundle and
// the server's newest revision to decide what to do before the game starts.
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace recomp_saves {

// --- what the port provides -------------------------------------------------------------------
struct HttpRequest {
    std::string url;
    std::string body;                  // a POST with this body (application/zip) when not empty, else a GET
    std::vector<std::string> headers;  // more request headers, "Name: value"
};
struct HttpResponse {
    bool ok = false;  // a response came (any status); false: no connection
    int status = 0;
    std::string body;
};
using HttpFn = std::function<HttpResponse(const HttpRequest&)>;
// The built-in HttpFn: plain http:// over the system's sockets, which is all a server on the home
// network needs (https: pass the port's own HTTP function). Connecting gives up after 3 s, a
// stalled transfer after 30 s.
HttpResponse plainHttp(const HttpRequest& r);

// --- files ------------------------------------------------------------------------------------
// UTF-8 paths on every platform.
bool readFile(const std::string& path, std::string& out);
// written to a temporary file next to it, then renamed over it: readers see the old or the new file
bool writeFileAtomic(const std::string& path, const std::string& data);
std::string sha256Hex(const std::string& data);

// --- bundles ----------------------------------------------------------------------------------
struct BundleFile {
    std::string name;  // relative, '/' between folders ("GSWE64_A.raw", "saves/slot1.sav")
    std::string data;
};
std::string makeBundle(std::vector<BundleFile> files);  // (sorted by name)
// false with err for anything makeBundle would not have made, or a name that leaves the folder
bool readBundle(const std::string& zip, std::vector<BundleFile>& files, std::string& err);

// --- config and state -------------------------------------------------------------------------
// save_server.json in the port's user folder: {"url": "http://192.168.1.2:42420", "token": "...",
// "device": "pc"} (device: only for the log; the server knows the device by its token)
struct Config {
    std::string url, token, device;
};
bool loadConfig(const std::string& path, Config& out, std::string& err);

// What this device last downloaded or uploaded: revision 0 = never synced
struct SyncState {
    int rev = 0;
    std::string sha256;
};
SyncState loadState(const std::string& path);
bool saveState(const std::string& path, const SyncState& s);

// --- the server -------------------------------------------------------------------------------
struct Revision {
    int rev = 0;  // 0: none
    uint64_t size = 0;
    std::string sha256, device, uploaded, note, portVersion;  // uploaded: UTC, "2026-11-28T23:35:31Z"
};

enum class Status { Ok, Created, Unchanged, NotFound, Conflict, Unauthorized, Offline, Error };
const char* statusName(Status s);

struct Server {
    Config config;
    HttpFn http;
    std::string portVersion;  // sent with uploads ("Red Two 1.3.1")

    // the set's newest revision; NotFound: nothing uploaded yet
    Status head(const std::string& game, const std::string& set, Revision& out, std::string& err) const;
    // a revision's bundle, checked against its SHA-256; NotFound: no longer kept
    Status download(const std::string& game, const std::string& set, const Revision& rev, std::string& bundle,
                    std::string& err) const;
    // base: the revision the local save started from (SyncState::rev). Created / Unchanged: head is
    // the server's newest revision now; Conflict: another device uploaded since base (head: its
    // revision); force uploads anyway (the server keeps the other in its history).
    Status upload(const std::string& game, const std::string& set, const std::string& bundle, int base, bool force,
                  const std::string& note, Revision& head, std::string& err) const;
};

// --- what to do before the game starts --------------------------------------------------------
enum class Plan {
    InSync,    // the local save is the server's newest (record its revision)
    Upload,    // only this device changed it: upload with base = state.rev
    Download,  // only the server has something newer: download it over the local save
    Conflict,  // both changed since the last sync: the player picks
    Nothing,   // no save anywhere
};
const char* planName(Plan p);
// localSha: the local bundle's SHA-256, "" when there is no local save (or nothing in it worth
// keeping: a freshly formatted memory card). server: the newest revision, nullptr if there is none.
Plan plan(const std::string& localSha, const SyncState& state, const Revision* server);

// "2026-11-28T23:35:31Z" as local time, "2026-11-28 16:35"; the input unchanged if it is not that form
std::string localTime(const std::string& utc);
// now in UTC in the server's form
std::string utcNow();

}  // namespace recomp_saves
