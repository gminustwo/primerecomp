#pragma once

#include "Kyoto/TOneStatic.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAiFuncMapMP1;
class CGameState;
class CInGameTweakManagerMP1;
class CObjectId;
class CTweaksMP1;
class CUniverseInfoMP1;

// Makes Prime 1 one of the games that can run.
namespace NMP1Setup {

// What Prime 1 has only once. The names of the fields are guesses.
class CGameGlobalObjectsMP1 : public TOneStatic< CGameGlobalObjectsMP1 > {
public:
  CGameGlobalObjectsMP1(CGameState& state, const CObjectId& area);
  ~CGameGlobalObjectsMP1();

  void OnAssignNewGameState(CGameState& state);
  void SoftReset();
  bool TrySetupPreloads(const CGameState& state); // false while something still has to be loaded

private:
  rstl::single_ptr< CInGameTweakManagerMP1 > mTweakManager;
  rstl::single_ptr< CTweaksMP1 > mTweaks;
  rstl::single_ptr< CUniverseInfoMP1 > mUniverseInfo;
  rstl::single_ptr< CAiFuncMapMP1 > mAiFuncMap;
};
CHECK_SIZEOF(CGameGlobalObjectsMP1, 0x20);

void Initialize();
void Shutdown();

} // namespace NMP1Setup

extern rstl::single_ptr< NMP1Setup::CGameGlobalObjectsMP1 > gpGlobalsMP1;
