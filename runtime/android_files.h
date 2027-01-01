// Android: what the runtime asks the app's Java side for (runtime/android_files.c, android/.../PhoneFiles.java and
// WorkService.java): the player's own files, which an app only gets through the system's pickers (never as paths), and
// keeping Setup alive while another app is open or the screen is off.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __ANDROID__
#ifdef __cplusplus
extern "C" {
#endif

// The app's private folder (programs and libraries in it can be loaded, unlike the shared storage's), NULL: unknown
const char *android_private_dir(void);
// The path of one of the APK's own libraries, which Android unpacks at installation. false: not in this APK.
bool android_app_library(const char *name, char *out, size_t n);

// The system's picker for a folder, or a file (any kind: Android doesn't know .nup). picked: once, on any thread, with
// its "content://" address (not when nothing was chosen).
void android_pick(bool folder, void (*picked)(const char *uri));
// The chosen folder or file as the player knows it ("Download/Prime"), from its address
void android_label(const char *uri, char *out, size_t n);
// A chosen file, to read (-1: can't)
int android_open(const char *uri);

// A chosen folder looked through (4 levels deep): what it holds of the game, as the computers' setup finds it
typedef struct {
    bool exefs, romfs;     // found
    bool unusable;         // packages Reprimed doesn't read (NSP, XCI, ...)
    uint64_t bytes;        // of both
    char package[1024];    // its one .nup package ("": none, or several)
} AndroidTree;
bool android_tree_open(const char *uri, AndroidTree *t);
int android_tree_main(void);  // exefs/main of the folder looked through last, to read (-1: can't)
// Its exefs, or its romfs, copied into the folder to (made here). progress: bytes so far.
bool android_tree_copy(bool romfs, const char *to, void (*progress)(uint64_t done, uint64_t total));

// Setup at work: how far it is, in a notification (percent -1: unknown). android_work_over: done or failed; text: said in
// a notification when the app isn't on the screen.
void android_work(const char *text, int percent);
void android_work_over(const char *text);

#ifdef __cplusplus
}
#endif
#endif
