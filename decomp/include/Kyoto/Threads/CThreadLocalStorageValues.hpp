#pragma once

#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NJobSystem {
class CJobManager;
}

// What the renderer keeps for each thread.
class CRendererThreadLocalValues {
public:
  CRendererThreadLocalValues();
  ~CRendererThreadLocalValues();

  NJobSystem::CJobManager* LocalJobManager(); // made when it is first asked for

private:
  rstl::single_ptr< NJobSystem::CJobManager > mJobManager;
};

// Memory that a thread uses for whatever it does just then. The name is a guess.
typedef rstl::vector< uchar > CScratchMemory;

class CThreadLocalStorageValues {
public:
  static void InitializeThreadValues();
  static void ShutdownThreadValues();
  static CScratchMemory* ScratchMemory0();
  static CScratchMemory* ScratchMemory1();
  static CRendererThreadLocalValues* RendererValues();
};
