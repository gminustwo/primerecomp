#pragma once
// A port's whole save sync, on top of the client (recomp_saves_client.h): a worker thread asks the
// server before the game starts, downloads a newer save or uploads this device's, waits for the
// player when both changed, and uploads every save the game writes during play. Copy
// recomp_saves_client.h/.cpp and recomp_saves_sync.h/.cpp (and recomp_saves_c.h for a C port) into
// the port's source unchanged; a C port uses recomp_saves_c.h instead of this header.
//
// What the port calls:
//   start(setup)        at startup, once its user folder is known. Sync is on only when
//                       <userDir>/save_server.json exists; without it nothing changes and the
//                       port's menu shows nothing (status().phase == Off).
//   beforeBoot()        just before the game first reads its save: waits for the start check (a
//                       few seconds at most). From then on the save is the game's: a download is
//                       no longer put in place (it waits for the next start).
//   writeBegin/End()    around the game's save writes (or saveWritten() after each): a save is
//                       uploaded once its writes have been quiet for 3 s. writeBegin() waits
//                       while the engine is reading the save's files (milliseconds), so a
//                       commit that renames a file over the save never finds it open.
//   finish()            at a clean quit: uploads a save that changed, waiting a few seconds at most.
//   pause()/resume()    a launcher that starts the game as another process: around that process
//                       (pause() sets RECOMP_SAVES_CHECKED=1 for it, so its start() skips the
//                       check the launcher just made, unless the player left a conflict open).
//   status()            for the port's menu, which shows a "Save sync" line only when it is on;
//   keepLocal()         on a conflict, the player's two answers: "Keep this device's save" goes
//   useServer()         up to the server; "Use the server's save" replaces the local one before
//                       boot, or, once the game has its save, at the next start (it waits in
//                       save-sync/ and nothing goes up meanwhile; the menu says to restart).
//
// What a device keeps, under <userDir>/save-sync/: <game>-<set>.json (the revision and SHA-256 it
// last synced) and backups/ (each save a download replaced, as a zip; the newest 10).
#include "recomp_saves_client.h"

#include <functional>
#include <string>
#include <vector>

namespace recomp_saves {

// The save as it is on this device now
struct LocalSave {
    bool readable = true;           // false: it cannot be read right now (asked again later)
    std::vector<BundleFile> files;  // empty: there is no save here
    bool keep = true;               // false: nothing in it worth keeping (a fresh, empty save)
    std::string when;               // its last change, local time ("2026-11-28 16:35"), for the conflict question
    std::string error;              // not empty: this is no save (a folder far too big for one): sync stops and touches nothing
};

struct SyncSetup {
    std::string game;           // the server's name for the game: "msr2ds", "red_two", ...
    std::string set = "saves";  // the save set
    std::string userDir;        // the port's user folder: save_server.json, and save-sync/ for the state
    std::string portVersion;    // sent with uploads and logged: "Twin Snakes 1.0.1"
    HttpFn http;                // empty: plainHttp

    // The save's files: every file under saveDir (recursively, '/' between folders in the
    // bundle) except those matching a skip pattern ('*' matches anything, '/' included: "*.bak",
    // "cache/*"). Or, for saves that are not simply a folder, readLocal and install.
    std::string saveDir;
    std::vector<std::string> skip;
    std::function<LocalSave()> readLocal;
    // Puts the server's files in place of the local save (after the engine backed the local one up).
    // Called with the engine's lock held, before boot only.
    std::function<bool(const std::vector<BundleFile>& files, std::string& err)> install;

    // The port's launcher, another process, did the start check just before starting this one:
    // start() skips it, and beforeBoot() does not wait.
    bool checkedByLauncher = false;

    std::function<std::string()> note;                // where the player is, sent with uploads ("World 2-3")
    std::function<void(const std::string& line)> log;  // a line for the port's log; empty: stderr "[sync] ..."
};

enum class Phase { Off, Checking, Synced, Uploading, Downloading, Conflict, Offline, Failed };
const char* phaseName(Phase p);

struct SyncStatus {
    Phase phase = Phase::Off;
    std::string text;  // one line for the menu ("Up to date with the server: revision 12, from PC at ...")
    // a conflict's two saves
    std::string localWhen;                             // this device's, last changed (local time)
    std::string serverDevice, serverWhen, serverNote;  // the server's newest
    int serverRev = 0;
    bool booted = false;  // the game has its save: the server's can only come at the next start
};

// false: sync stays off (no save_server.json, or it could not be read: status() says why)
bool start(const SyncSetup& setup);
bool active();
void beforeBoot();
void writeBegin();
void writeEnd();
void saveWritten();  // writeBegin() + writeEnd(), for ports that only learn a save was written
void finish();
SyncStatus status();
void keepLocal();
void useServer();
// asks the server again now (a menu's "Try again" after Offline or Failed)
void retry();
// For a launcher that starts the game as another process: pause() just before starting it (that
// process syncs while it plays, with its own start() and checkedByLauncher), resume() once it has
// ended (the launcher asks the server again, as at its start).
void pause();
void resume();

// The folder reader and writer start() uses for saveDir, for ports that sync a folder plus more.
// A folder with more than kMaxSaveFiles files or kMaxSaveBytes bytes is not taken for a save:
// readFolder() says so in LocalSave::error and installFolder() refuses to write into it, so a
// port that names the wrong folder can never replace or delete the game's files or settings.
constexpr size_t kMaxSaveFiles = 2000;
constexpr uint64_t kMaxSaveBytes = 512ull << 20;
LocalSave readFolder(const std::string& dir, const std::vector<std::string>& skip);
bool installFolder(const std::string& dir, const std::vector<std::string>& skip, const std::vector<BundleFile>& files,
                   std::string& err);
// '*' matches any run of characters
bool wildcardMatch(const std::string& pattern, const std::string& name);

}  // namespace recomp_saves
