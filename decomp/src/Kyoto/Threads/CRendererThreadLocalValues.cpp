#include "Kyoto/Threads/CThreadLocalStorageValues.hpp"

#include "Kyoto/Threads/CJob.hpp"
#include "rstl/new.hpp"

CRendererThreadLocalValues::CRendererThreadLocalValues() {}

CRendererThreadLocalValues::~CRendererThreadLocalValues() {}

NJobSystem::CJobManager* CRendererThreadLocalValues::LocalJobManager() {
  if (mJobManager.get() == nullptr) {
    mJobManager.reset(NEW NJobSystem::CJobManager());
  }
  return mJobManager.get();
}
