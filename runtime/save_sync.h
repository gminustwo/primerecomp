// Save sync with the player's own save server (a small server on their network that keeps every device's saves with
// their history): runtime/save_sync.c starts it; the engine is runtime/savesync/ (shared by the ports, copied in
// unchanged - recomp_saves_c.h documents each call). On only when the data root has save_server.json: without it
// nothing changes and the menus show nothing of it.
#pragma once
#include "savesync/recomp_saves_c.h"

#ifdef __cplusplus
extern "C" {
#endif

// Once the data root is known (runtime/main.c, after rt_paths_init); not in test runs
void save_sync_start(void);

#ifdef __cplusplus
}
#endif
