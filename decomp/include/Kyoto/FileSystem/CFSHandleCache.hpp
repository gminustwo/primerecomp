#pragma once

#include "Kyoto/FileSystem/CFSCache.hpp"
#include "rstl/string.hpp"

class CFSEntry;

// What is open. Only a number of entries at a time have the system's file or directory open; the
// others open it again when they are used.
class CFSHandleCache {
public:
  typedef CFSEntry* const (*FCreate)(const ulong&, const rstl::string&);
  typedef void (*FDestroy)(CFSEntry*);

  CFSHandleCache(FCreate create, FDestroy destroy, ulong maxActive);
  ~CFSHandleCache();

  bool AddRef(const ulong& handle, const rstl::string& path);
  bool DecRef(const ulong& handle);
  bool DelRef(const ulong& handle); // destroys the entry with the last one
  CFSEntry* GetRef(const ulong& handle);
  void CleanRefs(); // closes all, and destroys those without references
  const char* GetPath(const ulong& handle);

private:
  FCreate mCreate;
  FDestroy mDestroy;
  CFSCache mActive;
  CFSCache mInactive;
};
CHECK_SIZEOF(CFSHandleCache, 0x50);
