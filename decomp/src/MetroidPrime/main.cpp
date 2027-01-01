#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/CMemorySys.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Basics/NCPUProfiler.hpp"
#include "Kyoto/FileSystem/NFSUtility.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/NGraphicsClientUtils_NVN.hpp"
#include "MetroidPrime/CGameArchitecture.hpp"
#include "MetroidPrime/NDefaultSetup.hpp"
#include "MetroidPrime/NMP1Setup.hpp"
#include "MetroidPrime/NMPTSetup.hpp"
#include "nn/init.hpp"
#include "nn/movie.hpp"
#include "nn/os.hpp"
#include "rstl/auto_resize_check.hpp"
#include "rstl/string.hpp"

class CMain {
public:
  CMain(COsContext& context, CMemorySys& memory);
  ~CMain();
  int RsMain(int argc, const char* const* argv);

private:
  COsContext& mContext;
  CMemorySys& mMemory;
};

CMain::CMain(COsContext& context, CMemorySys& memory) : mContext(context), mMemory(memory) {}

CMain::~CMain() {}

int CMain::RsMain(int, const char* const*) {
  NGameFile::init(mContext);
  NDefaultSetup::Initialize();
  NMP1Setup::Initialize();
  NMPTSetup::Initialize();
  {
    CGameArchitecture game(mContext);
    game.Run();
  }
  NDefaultSetup::Shutdown();
  NMP1Setup::Shutdown();
  NMPTSetup::Shutdown();
  NGameFile::shutdown();
  return 0;
}

// The memory of the console's movie player.
static void* movie_allocate(ulong size, ulong alignment, void*) {
  return CMemory::Alloc(size, IAllocator::EHint(2), IAllocator::EScope(1), alignment, nullptr, nullptr);
}

static void movie_free(void* memory, void*) { CMemory::Free(memory); }

static void* movie_reallocate(void* memory, ulong size, void*) {
  return CMemory::Realloc(memory, size, IAllocator::EHint(2), IAllocator::EScope(1), 8, nullptr, nullptr);
}

static inline CMemorySys::EDebugLayers GetDebugLayers(int argc, const char* const* argv) {
  for (int i = 0; i < argc; ++i) {
    if (rstl::string_l("-disableMemoryDebugLayers").compare(argv[i]) == 0) {
      return CMemorySys::kDL_None;
    }
  }
  return CMemorySys::kDL_Default;
}

// The console calls this before nnMain: the memory of malloc and its relatives.
extern "C" void nninitStartup() {
  CMemory::InitHeap();
  size_t size;
  void* const memory = CMemory::AllocateHeapBlock(0x1000000, size);
  nn::init::InitializeAllocator(memory, size);
}

extern "C" void nnMain() {
  const int argc = nn::os::GetHostArgc();
  char** const argv = nn::os::GetHostArgv();
  rstl::set_enable_auto_resize_check(true);
  NCPUProfiler::nx_reserve_mem_block();
  NGraphicsClientUtils_NVN::SNvBlock graphicsMemory;
  NGraphicsClientUtils_NVN::nv_reserve_mem_block(&graphicsMemory);

  COsContext context;
  IAllocator& allocator = CMemorySys::GetGameAllocator();
  CMemorySys memory(&allocator, GetDebugLayers(argc, argv));
  NCPUProfiler::nx_setup();

  static rstl::string sWorkDir; // instead of the game's own files
  for (int i = 0; i < argc; ++i) {
    if (rstl::string_l("-nxWorkDir").compare(argv[i]) == 0 && i + 1 < argc) {
      sWorkDir = rstl::string_l(argv[i + 1]);
      NFSUtility::set_override_root(&sWorkDir);
    }
  }

  NGameFile::init(context);
  NGraphicsClientUtils_NVN::nv_setup(&graphicsMemory, nullptr);
  movie::SetAllocator(&movie_allocate, &movie_free, &movie_reallocate, nullptr);
  movie::SetCoreMask(1 << 2);
  {
    CMain main(context, memory);
    main.RsMain(argc, argv);
    NGameFile::shutdown();
    NGraphicsClientUtils_NVN::nv_shutdown();
    NCPUProfiler::nx_shutdown();
  }
  context.Shutdown();
}
