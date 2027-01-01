#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CJobProcessor.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"

namespace NJobSystem {

namespace {

struct SPriority {
  inline SPriority(const char* name, CThread::ERunHint hint, CThread::EPriority priority)
  : mManager(rstl::make_ncrc_ptr< CJobManager >()), mProcessor(mManager, rstl::string_l(name), hint, priority) {}

  rstl::ncrc_ptr< CJobManager > mManager;
  CJobProcessor mProcessor;
};

struct SPriorities {
  inline SPriorities()
  : mDefault("Default Priority Jobs", CThread::kRH_Core2, CThread::kP_Normal)
  , mKernel("Kernel Priority Jobs", CThread::kRH_Core2, CThread::kP_High) {}

  SPriority mDefault;
  SPriority mKernel;
};
CHECK_SIZEOF(SPriorities, 0x2c0);

} // namespace

static int sReferences = 0;
static rstl::single_ptr< SPriorities > sPriorities;

void add_ref() {
  if (__atomic_fetch_add(&sReferences, 1, __ATOMIC_ACQ_REL) == 0) {
    sPriorities.reset(NEW SPriorities());
  }
}

void dec_ref() {
  if (__atomic_sub_fetch(&sReferences, 1, __ATOMIC_ACQ_REL) == 0) {
    sPriorities.reset();
  }
}

CJobManager& default_priority_manager() { return *sPriorities->mDefault.mManager; }

CJobManager& kernel_priority_manager() { return *sPriorities->mKernel.mManager; }

} // namespace NJobSystem
