#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDependencyGroupManager;
class IResourceCollection;

// Loads what the chosen game always needs and keeps it: a list of resources in each file below "Preload".
// The names of the fields and the values are guesses.
class CGamePreloadIOWin : public CIOWin {
public:
  CGamePreloadIOWin();
  ~CGamePreloadIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;

  static rstl::string GetIOWinName();
  static CGamePreloadIOWin* Instance();
  static bool ArePreloadsLoaded(); // true without an instance too

  void DiscoverPreloadPakFiles();
  void DiscoverDepGroups();
  bool UpdateLoading();

private:
  enum EState {
    kS_Unload, // what the game before needed
    kS_ReleaseAreas,
    kS_WaitForMemory,
    kS_FindFiles,
    kS_LoadFiles,
    kS_LoadResources,
    kS_Loaded,
  };

  static CGamePreloadIOWin* spInstance;

  rstl::vector< IResourceCollection* > mFiles;
  rstl::key_value_vector< CObjectId, rstl::ncrc_ptr< CDependencyGroupManager > > mGroups;
  CFourCC mGameType;
  EState mState;
  bool mGameTypeChanged;
  bool mShutdown;
};
CHECK_SIZEOF(CGamePreloadIOWin, 0x68);
