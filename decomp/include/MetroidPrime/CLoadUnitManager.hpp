#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameState;
class CScriptLoadUnit;
class CStateManager;

namespace NProductionWorkStages {
enum EProductionWorkStage : int;
} // namespace NProductionWorkStages

// The load units of an area. The names of the fields are guesses.
class CLoadUnitManager {
public:
  CLoadUnitManager();
  ~CLoadUnitManager();

  void AddLoadUnit(const rstl::ncrc_ptr< CScriptLoadUnit >& unit);
  rstl::ncrc_ptr< CScriptLoadUnit > GetLoadUnit(CGuid id) const;
  bool ProcessLoads(int most, int& budget); // whether there is more to wait for
  bool ProcessPreloads();
  bool ProcessUnloads();
  bool ProcessUnloads(const rstl::vector< CGuid >& units); // whether there is more to wait for
  void CopyTokenList(rstl::vector< CGuid >& units, rstl::vector< CToken >& tokens) const;
  bool DumpTokenList(float seconds);
  void SetupInitialLoadUnits(const CGameState& state, NProductionWorkStages::EProductionWorkStage stage,
                             const rstl::vector< CGuid >& units);
  void SetupPreloads(const CGameState& state);
  void FilterLoadUnitsForGameMode(const rstl::vector< CGuid >& units, const CGameState& state,
                                  rstl::vector< CGuid >& out) const;
  void BeginLoadingLoadUnits(const rstl::vector< CGuid >& units);
  void SetPreloadWorldModels(bool preload);
  bool HaveLoadUnitsChangedSinceLastLoad(CStateManager& mgr, const CObjectId& area, const CObjectId& parent) const;

private:
  rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > > mUnits;
  rstl::vector< CToken* > mPreloadTokens; // still to load, of the units
  bool mPreloadWorldModels;
};
CHECK_SIZEOF(CLoadUnitManager, 0x28);
