#include "Kyoto/FileSystem/NFSUtility.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CCharExtras.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Basics/CUser.hpp"
#include "Kyoto/Basics/CFnvHash.hpp"
#include "Kyoto/FileSystem/CFSAllocator.hpp"
#include "Kyoto/FileSystem/CFSBuffer.hpp"
#include "Kyoto/FileSystem/CFSCache.hpp"
#include "Kyoto/FileSystem/CFSDevice.hpp"
#include "Kyoto/FileSystem/CFSDirectory.hpp"
#include "Kyoto/FileSystem/CFSFile.hpp"
#include "Kyoto/FileSystem/CFSHandleCache.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "nn/fs.hpp"
#include "rstl/new.hpp"

extern "C" {
void* memset(void* dest, int value, size_t len);
char* strchr(const char* text, int c);
char* strcpy(char* dest, const char* src);
int strncmp(const char* a, const char* b, size_t len);
}

namespace {

const ulong kMaxPathLength = 0x300;
const ulong kPoolLen = 0x100000;
const ulong kBufferLen = 0x20000;
const ulong kNumBuffers = 256;
const ulong kMaxOpen = 28; // at a time

class CReadBuffer : public CFSBuffer, public IFSNode {
public:
  inline CReadBuffer() : mData() {}
  void* GetMemory() const override { return const_cast< uchar* >(mData); }
  ulong GetMaxSize() const override { return sizeof(mData); }
  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }

private:
  uchar mData[kBufferLen];
  SFSHook mHook;
};
CHECK_SIZEOF(CReadBuffer, 0x20048);

// An entry with its path and the system's handle.
template < typename Base, typename Handle >
class TEntry : public Base {
public:
  inline TEntry(const ulong& handle, const rstl::string& path)
  : Base(handle)
  , mSystem()
  , mPath(rstl::string_l(NFSUtility::build_os_path(mSystem.mPath, path, kMaxPathLength))) {}
  const rstl::string& GetPath() override { return mPath; }
  void* GetSystemHandle() override { return &mSystem.mHandle; }

private:
  struct SSystem {
    Handle mHandle;
    char mPath[kMaxPathLength];
  };

  SSystem mSystem;
  rstl::string mPath;
};

typedef TEntry< CFSDirectoryReadOnly, nn::fs::DirectoryHandle > CDataDirectory;
typedef TEntry< CFSFileReadOnly, nn::fs::FileHandle > CDataFile;
typedef TEntry< CFSDirectoryWritable, nn::fs::DirectoryHandle > CSaveDirectory;
typedef TEntry< CFSFileWritable, nn::fs::FileHandle > CSaveFile;
CHECK_SIZEOF(CDataDirectory, 0x360);
CHECK_SIZEOF(CDataFile, 0x358);
CHECK_SIZEOF(CSaveDirectory, 0x360);
CHECK_SIZEOF(CSaveFile, 0x358);

const ulong kEntryLen = sizeof(CDataDirectory);

// For what the system allocates while files are used: from below while the game's data is mounted,
// later from above, which is freed each time.
struct SSystemMemory {
  inline SSystemMemory(void* memory, ulong size) : mStack(memory, size), mMounting(false) {}

  CFSAllocatorStack mStack;
  bool mMounting;
};
CHECK_SIZEOF(SSystemMemory, 0x28);

} // namespace

static rstl::string sNoRoot(rstl::string_l("unmounted"));
static rstl::string sDataMountName(rstl::string_l("rom"));
static rstl::string sDataRoot(rstl::string_l("rom:/"));
static rstl::string sSaveMountName(rstl::string_l("user"));
static rstl::string sSaveRoot(rstl::string_l("user:/"));
static rstl::string sCurrentDirectory(rstl::string_l("."));
static rstl::string sHostMountName(rstl::string_l("host"));
static rstl::string sHostDataRoot(rstl::string_l("host:/NX/"));
static rstl::string sHostSaveRoot(rstl::string_l("host:/SaveNX/"));
static rstl::string sHostDebugRoot(rstl::string_l("host:/Debug/"));
static rstl::string sCardMountName(rstl::string_l("sd"));
static rstl::string sCardSaveRoot(rstl::string_l("sd:/RS14/SaveNX/"));
static rstl::string sCardDebugRoot(rstl::string_l("sd:/RS14/Debug/"));
static rstl::string sSystemMountName(rstl::string_l("system"));
static rstl::string sSystemSaveRoot(rstl::string_l("system:/SaveNX/"));
static rstl::string sSystemDebugRoot(rstl::string_l("system:/Debug/"));
static rstl::string sDataPrefix(rstl::string_l("data"));
static rstl::string sHostDataDirectory(rstl::string_l("\\NX\\"));
static rstl::string sSavePrefix(rstl::string_l("save"));
static rstl::string sHostSaveDirectory(rstl::string_l("\\SaveNX\\"));
static rstl::string sDebugPrefix(rstl::string_l("debug"));
static rstl::string sHostDebugDirectory(rstl::string_l("\\Debug\\"));

static bool sDataMounted;
static bool sSaveMounted;
static IFSDevice* spDataDevice;
static IFSDevice* spSaveDevice;
static rstl::string* spOverrideRoot;
static rstl::string* spSaveRoot; // null when it isn't mounted
static rstl::string* spDataRoot; // the same
static ulong sDataCacheSize;
static void* spDataCache;
static nn::account::Uid sUser;

static CFSCache sBufferCache(kNumBuffers);
static CReadBuffer sBuffers[kNumBuffers];

static uchar sDataEntryMemory[kPoolLen];
static uchar sSaveEntryMemory[kPoolLen];
static uchar sDataSystemMemory[kPoolLen];
static uchar sSaveSystemMemory[kPoolLen];
static CFSAllocatorFixed sDataEntries(sDataEntryMemory, kPoolLen, kEntryLen);
static CFSAllocatorFixed sSaveEntries(sSaveEntryMemory, kPoolLen, kEntryLen);

template < typename T >
static inline T* CreateEntry(CFSAllocatorFixed& pool, const ulong& handle,
                             const rstl::string& path) {
  void* memory = pool.Alloc();
  if (memory == nullptr) {
    memory = CMemory::Alloc(sizeof(T), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA",
                            "uint8");
  }
  return ::new (memory) T(handle, path);
}

static inline void DestroyEntry(CFSAllocatorFixed& pool, const uchar (&memory)[kPoolLen],
                                CFSEntry* entry) {
  entry->~CFSEntry();
  const uchar* at = reinterpret_cast< const uchar* >(entry);
  if (at >= memory && at < memory + kPoolLen) {
    pool.Free(entry);
  } else {
    CMemory::Free(entry);
  }
}

static CFSEntry* const CreateDataDirectory(const ulong& handle, const rstl::string& path) {
  return CreateEntry< CDataDirectory >(sDataEntries, handle, path);
}

static void DestroyDataDirectory(CFSEntry* entry) {
  DestroyEntry(sDataEntries, sDataEntryMemory, entry);
}

static CFSEntry* const CreateDataFile(const ulong& handle, const rstl::string& path) {
  return CreateEntry< CDataFile >(sDataEntries, handle, path);
}

static void DestroyDataFile(CFSEntry* entry) {
  DestroyEntry(sDataEntries, sDataEntryMemory, entry);
}

static CFSEntry* const CreateSaveDirectory(const ulong& handle, const rstl::string& path) {
  return CreateEntry< CSaveDirectory >(sSaveEntries, handle, path);
}

static void DestroySaveDirectory(CFSEntry* entry) {
  DestroyEntry(sSaveEntries, sSaveEntryMemory, entry);
}

static CFSEntry* const CreateSaveFile(const ulong& handle, const rstl::string& path) {
  return CreateEntry< CSaveFile >(sSaveEntries, handle, path);
}

static void DestroySaveFile(CFSEntry* entry) {
  DestroyEntry(sSaveEntries, sSaveEntryMemory, entry);
}

static CFSHandleCache sDataDirectories(CreateDataDirectory, DestroyDataDirectory, kMaxOpen);
static CFSHandleCache sDataFiles(CreateDataFile, DestroyDataFile, kMaxOpen);
static CFSHandleCache sSaveDirectories(CreateSaveDirectory, DestroySaveDirectory, ~0ul);
static CFSHandleCache sSaveFiles(CreateSaveFile, DestroySaveFile, ~0ul);
static SSystemMemory sDataSystem(sDataSystemMemory, kPoolLen);
static SSystemMemory sSaveSystem(sSaveSystemMemory, kPoolLen);

static void* AllocateForSystem(size_t size) {
  void* memory = nullptr;
  if (sDataSystem.mMounting) {
    memory = sDataSystem.mStack.AllocLower(size, 8);
  } else if (strncmp(CThread::GetCurrentThreadName(), "Data", 4) == 0) {
    memory = sDataSystem.mStack.AllocUpper(size, 8);
  } else if (strncmp(CThread::GetCurrentThreadName(), "Save", 4) == 0) {
    memory = sSaveSystem.mStack.AllocUpper(size, 8);
  }
  if (memory == nullptr) {
    memory = CMemory::Alloc(size, IAllocator::kHI_Aligned, IAllocator::kSC_Default, 8, "NA",
                            "uint8");
  }
  return memory;
}

static void FreeForSystem(void* memory, size_t) {
  if (sDataSystem.mStack.Contains(memory) || sSaveSystem.mStack.Contains(memory)) {
    return; // the whole end goes at once
  }
  CMemory::Free(memory);
}

// The letters of the file systems, in a handle's upper half.
static const ulong kFS_Data = 0x41544144ul << 32; // DATA
static const ulong kFS_Save = 0x45564153ul << 32; // SAVE
static const ulong kFS_Debug = 0x47554244ul << 32; // DBUG
static const ulong kFS_Host = 0x54534F48ul << 32; // HOST

static inline bool HasPrefix(const rstl::string& path, const rstl::string& prefix) {
  if (path.size() < prefix.size()) {
    return false;
  }
  const char* text = path.data();
  for (uint i = 0; i < prefix.size(); ++i) {
    const uchar c = text[i];
    if (uchar(prefix.data()[i]) !=
        uchar(c + (CCharExtras::skAppCharFlags[c] & CCharExtras::kCF_UpperCase))) {
      return false;
    }
  }
  return true;
}

static inline ulong GetFileSystem(const rstl::string& path) {
  if (HasPrefix(path, sSavePrefix)) {
    return kFS_Save;
  }
  if (HasPrefix(path, sDebugPrefix)) {
    return kFS_Debug;
  }
  if (path.size() >= 2 && path.data()[1] == ':') {
    return kFS_Host;
  }
  return kFS_Data;
}

static inline bool IsIn(const ulong& handle, ulong fileSystem) {
  return (handle & fileSystem) == fileSystem;
}

static inline bool IsSaveDevice(const ulong& handle) {
  return IsIn(handle, kFS_Save) || IsIn(handle, kFS_Debug) || IsIn(handle, kFS_Host);
}

namespace NFSUtility {

void init(COsContext&) {
  nn::fs::SetAllocator(AllocateForSystem, FreeForSystem);
  for (CReadBuffer& buffer : sBuffers) {
    sBufferCache.Add(buffer);
  }
}

void shutdown() {
  for (uint i = 0; i < kNumBuffers; ++i) {
    sBufferCache.Pop();
  }
}

void mount(COsContext& context) {
  sDataSystem.mMounting = true;
  if (!sDataMounted) {
    nn::fs::QueryMountRomCacheSize(&sDataCacheSize);
    spDataCache = new ("NA", nullptr, IAllocator::kHI_None, IAllocator::kCA_FileSystem)
        uchar[sDataCacheSize];
    sDataMounted =
        nn::fs::MountRom(sDataMountName.data(), spDataCache, sDataCacheSize).IsSuccess();
  }
  if (!sSaveMounted) {
    if (context.User().GetId(sUser).IsSuccess()) {
      nn::fs::EnsureSaveData(sUser);
      sSaveMounted = nn::fs::MountSaveData(sSaveMountName.data(), sUser).IsSuccess();
    }
    if (!sSaveMounted) {
      sUser = nn::account::Uid();
    }
  }
  if (spSaveRoot == nullptr && sSaveMounted) {
    spSaveRoot = &sSaveRoot;
  }
  if (spDataRoot == nullptr && sDataMounted) {
    spDataRoot = &sDataRoot;
  }
  sDataSystem.mMounting = false;
}

void unmount() {
  for (CReadBuffer& buffer : sBuffers) {
    buffer.Invalidate();
  }
  sSaveDirectories.CleanRefs();
  sSaveFiles.CleanRefs();
  sSaveSystem.mStack.FreeUpper();
  sDataDirectories.CleanRefs();
  sDataFiles.CleanRefs();
  sDataSystem.mStack.FreeUpper();
  spDataRoot = nullptr;
  spSaveRoot = nullptr;
  if (sSaveMounted) {
    nn::fs::Unmount(sSaveMountName.data());
    sUser = nn::account::Uid();
    sSaveMounted = false;
  }
  if (sDataMounted) {
    nn::fs::Unmount(sDataMountName.data());
    delete[] static_cast< uchar* >(spDataCache);
    spDataCache = nullptr;
    sDataMounted = false;
  }
  sDataSystem.mStack.FreeLower();
}

void create_devices(COsContext&) {
  if (spDataDevice == nullptr) {
    spDataDevice = new ("NA", nullptr, IAllocator::kHI_None, IAllocator::kCA_FileSystem)
        CFSDeviceThreaded(3, rstl::string_l("Data File System Thread"), CThread::kRH_Core2,
                          CThread::kP_High);
  }
  if (spSaveDevice == nullptr) {
    spSaveDevice = new ("NA", nullptr, IAllocator::kHI_None, IAllocator::kCA_FileSystem)
        CFSDeviceThreaded(3, rstl::string_l("Save File System Thread"), CThread::kRH_Core2,
                          CThread::kP_High);
  }
}

void iterate_devices(bool (*visit)(IFSDevice&, void*), void* context) {
  if (visit(*spDataDevice, context)) {
    return;
  }
  visit(*spSaveDevice, context);
}

void destroy_devices() {
  if (spSaveDevice != nullptr) {
    delete spSaveDevice;
    spSaveDevice = nullptr;
  }
  if (spDataDevice != nullptr) {
    delete spDataDevice;
    spDataDevice = nullptr;
  }
}

void set_override_root(rstl::string* root) { spOverrideRoot = root; }

ulong build_handle(const rstl::string& path) {
  return GetFileSystem(path) |
         CFnvHash::GetStringHash32(path.data(), int(path.size()), 0x811c9dc5);
}

IFSDevice& device(const rstl::string& path) {
  const ulong fileSystem = GetFileSystem(path);
  return IsSaveDevice(fileSystem) ? *spSaveDevice : *spDataDevice;
}

IFSDevice& device(const ulong& handle) {
  return IsSaveDevice(handle) ? *spSaveDevice : *spDataDevice;
}

ulong get_read_chunk(const ulong&) { return 0; }

ulong get_write_chunk(const ulong&) { return 0; }

int get_read_alignment_for_file(const rstl::string&) { return 8; }

int get_write_alignment_for_file(const rstl::string&) { return 8; }

bool is_rom_mounted() { return sDataMounted; }

bool is_host_mounted() { return false; }

bool is_sd_mounted() { return false; }

bool is_valid_read_size(const ulong&, ulong) { return true; }

bool is_valid_write_size(const ulong& handle, ulong len) {
  if (!IsIn(handle, kFS_Save)) {
    return true;
  }
  if (spSaveRoot == &sSaveRoot) {
    if ((sUser.x0_[0] | sUser.x0_[1]) == 0) {
      return false;
    }
    long size;
    long journalSize;
    if (nn::fs::GetSaveDataSize(&size, &journalSize, sUser).IsFailure()) {
      return false;
    }
    return ulong(journalSize + 0x10000) >= len;
  }
  if (len > 0x2010000 && spSaveRoot == &sSystemSaveRoot) {
    return false;
  }
  return true;
}

bool should_flush_save(const rstl::string&) {
  return spSaveRoot == &sSaveRoot || spSaveRoot == &sSystemSaveRoot;
}

bool can_check_timestamp(const rstl::string& path) {
  switch (GetFileSystem(path)) {
  case kFS_Save:
    return spSaveRoot != &sSaveRoot && spSaveRoot != &sSystemSaveRoot;
  case kFS_Data:
    return spDataRoot != &sDataRoot;
  default:
    return true;
  }
}

ulong get_max_path_length() { return kMaxPathLength; }

static inline const rstl::string& OrNoRoot(const rstl::string* root) {
  return root != nullptr ? *root : sNoRoot;
}

static inline const rstl::string& GetRoot(const rstl::string& path) {
  if (HasPrefix(path, sSavePrefix)) {
    return OrNoRoot(spSaveRoot);
  }
  if (HasPrefix(path, sDebugPrefix)) {
    return sNoRoot;
  }
  return OrNoRoot(spDataRoot);
}

static inline const rstl::string& GetHostDirectory(const rstl::string& path) {
  if (HasPrefix(path, sSavePrefix)) {
    return sHostSaveDirectory;
  }
  if (HasPrefix(path, sDebugPrefix)) {
    return sHostDebugDirectory;
  }
  return sHostDataDirectory;
}

static inline long FindColon(const rstl::string& path) {
  const char* text = path.data();
  const char* colon = strchr(text, ':');
  return colon != nullptr ? colon - text : -1;
}

char* build_os_path(char* buf, const rstl::string& path, ulong size) {
  const long colon = FindColon(path);
  if (colon == -1) {
    if (path.size() + sDataRoot.size() < size) {
      strcpy(buf, sDataRoot.data());
      strcpy(buf + sDataRoot.size(), path.data());
      return buf;
    }
  } else if (colon != 1) {
    if (colon + 1 == path.size()) {
      const rstl::string& root = GetRoot(path);
      if (root.size() < size) {
        strcpy(buf, root.data());
        return buf;
      }
    } else if (path.data()[colon + 1] == '/') {
      if (path.size() < size) {
        strcpy(buf, path.data());
        return buf;
      }
    } else {
      const rstl::string& root = GetRoot(path);
      if (path.size() - (colon + 1) + root.size() < size) {
        strcpy(buf, root.data());
        strcpy(buf + root.size(), path.data() + colon + 1);
        return buf;
      }
    }
  }
  buf[0] = 0;
  return buf;
}

char* build_host_path(char* buf, const rstl::string& path, ulong size) {
  if (const rstl::string* root = spOverrideRoot) {
    const long colon = FindColon(path);
    if (colon == -1) {
      if (sHostDataDirectory.size() + root->size() + path.size() < size) {
        strcpy(buf, root->data());
        strcpy(buf + root->size(), sHostDataDirectory.data());
        strcpy(buf + root->size() + sHostDataDirectory.size(), path.data());
        return buf;
      }
    } else if (colon + 1 == path.size()) {
      const rstl::string& directory = GetHostDirectory(path);
      if (directory.size() < size) {
        strcpy(buf, root->data());
        strcpy(buf + root->size(), directory.data());
        return buf;
      }
    } else if (path.data()[colon + 1] == '\\' || path.data()[colon + 1] == '/') {
      if (path.size() < size) {
        strcpy(buf, path.data());
        return buf;
      }
    } else {
      const rstl::string& directory = GetHostDirectory(path);
      if (path.size() - (colon + 1) + directory.size() < size) {
        strcpy(buf, root->data());
        strcpy(buf + root->size(), directory.data());
        strcpy(buf + root->size() + directory.size(), path.data() + colon + 1);
        return buf;
      }
    }
  }
  buf[0] = 0;
  return buf;
}

char* build_root_path(char* buf, ulong size) {
  const rstl::string& root = spOverrideRoot != nullptr ? *spOverrideRoot : sCurrentDirectory;
  if (root.size() < size) {
    strcpy(buf, root.data());
  } else {
    buf[0] = 0;
  }
  return buf;
}

static inline CFSHandleCache& GetDirectories(const ulong& handle) {
  return IsSaveDevice(handle) ? sSaveDirectories : sDataDirectories;
}

static inline CFSHandleCache& GetFiles(const ulong& handle) {
  return IsSaveDevice(handle) ? sSaveFiles : sDataFiles;
}

static inline void CleanSaveRefs() {
  sSaveDirectories.CleanRefs();
  sSaveFiles.CleanRefs();
  sSaveSystem.mStack.FreeUpper();
}

static inline void CleanDataRefs() {
  sDataDirectories.CleanRefs();
  sDataFiles.CleanRefs();
  sDataSystem.mStack.FreeUpper();
}

bool add_ref_directory(const ulong& handle, const rstl::string& path) {
  return GetDirectories(handle).AddRef(handle, path);
}

// What the game reads stays open; what it writes doesn't.
void del_ref_directory(const ulong& handle) {
  if (IsSaveDevice(handle)) {
    sSaveDirectories.DelRef(handle);
    CleanSaveRefs();
  } else {
    sDataDirectories.DecRef(handle);
  }
}

IFSDirectory* get_ref_directory(const ulong& handle) {
  return static_cast< CFSDirectory* >(GetDirectories(handle).GetRef(handle));
}

const char* get_directory_path(const ulong& handle) {
  return GetDirectories(handle).GetPath(handle);
}

bool add_ref_file(const ulong& handle, const rstl::string& path) {
  return GetFiles(handle).AddRef(handle, path);
}

void del_ref_file(const ulong& handle) {
  if (IsSaveDevice(handle)) {
    sSaveFiles.DelRef(handle);
    CleanSaveRefs();
  } else {
    sDataFiles.DecRef(handle);
  }
}

IFSFile* get_ref_file(const ulong& handle) {
  return static_cast< CFSFile* >(GetFiles(handle).GetRef(handle));
}

const char* get_file_path(const ulong& handle) { return GetFiles(handle).GetPath(handle); }

void clean_refs(const rstl::string& path) {
  const ulong fileSystem = GetFileSystem(path);
  if (IsSaveDevice(fileSystem)) {
    CleanSaveRefs();
  } else {
    CleanDataRefs();
  }
}

struct SWanted {
  CReadBuffer* mFound;
  const ulong* mHandle;
  ulong mOffset;
  ulong mLen;
};

static bool HasSome(const IFSNode& node, const void* context) {
  CReadBuffer& buffer = const_cast< CReadBuffer& >(static_cast< const CReadBuffer& >(node));
  SWanted& wanted = *static_cast< SWanted* >(const_cast< void* >(context));
  if (buffer.CalcIntersection(*wanted.mHandle, wanted.mOffset, wanted.mLen)) {
    wanted.mFound = &buffer;
    return true;
  }
  return false;
}

CFSBuffer* acquire_read_buffer(const ulong& handle, ulong offset, ulong len) {
  SWanted wanted = {nullptr, &handle, offset, len};
  if (sBufferCache.FindIf(HasSome, &wanted)) {
    return wanted.mFound;
  }
  if (len >= kBufferLen) {
    return nullptr; // it wouldn't fit
  }
  CReadBuffer& oldest = static_cast< CReadBuffer& >(*sBufferCache.Pop());
  sBufferCache.Add(oldest);
  return &oldest;
}

void release_read_buffer(CFSBuffer*) {}

} // namespace NFSUtility
