#include "MetroidPrime/CLoadUnitManager.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/CScriptLoadUnit.hpp"
#include "MetroidPrime/CScriptLoadUnitResourceData.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUniverseStateManager.hpp"
#include "MetroidPrime/NScriptLoadUnitUtils.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/algorithm.hpp"

static inline bool IsOneOf(const CScriptLoadUnit& unit, const rstl::vector< CGuid >& units) {
  return rstl::find(units.begin(), units.end(), unit.GetData().mId) != units.end();
}

CLoadUnitManager::CLoadUnitManager() : mPreloadWorldModels(false) {}

CLoadUnitManager::~CLoadUnitManager() {}

void CLoadUnitManager::AddLoadUnit(const rstl::ncrc_ptr< CScriptLoadUnit >& unit) {
  if (unit.get() != nullptr) {
    mUnits.reserve(uint(mUnits.size() + 1));
    mUnits.push_back(unit);
  }
}

rstl::ncrc_ptr< CScriptLoadUnit > CLoadUnitManager::GetLoadUnit(CGuid id) const {
  for (const rstl::ncrc_ptr< CScriptLoadUnit >& unit : mUnits) {
    if (unit->GetData().mId == id) {
      return unit;
    }
  }
  return rstl::ncrc_ptr< CScriptLoadUnit >();
}

bool CLoadUnitManager::ProcessLoads(int most, int& budget) {
  const bool preloading = ProcessPreloads();
  if (preloading || most == 0) {
    return true;
  }
  bool done = true;
  for (const rstl::ncrc_ptr< CScriptLoadUnit >& unit : mUnits) {
    int busy = 0;
    const bool unitDone = unit->ProcessLoads(most, busy);
    budget += busy;
    most -= busy;
    if (most <= 0) {
      return true;
    }
    done &= unitDone;
  }
  return !done;
}

// Up to three at a time.
bool CLoadUnitManager::ProcessPreloads() {
  if (!mPreloadWorldModels) {
    return false;
  }
  bool busy = false;
  int left = 3;
  for (rstl::vector< CToken* >::iterator it = mPreloadTokens.begin(); it != mPreloadTokens.end(); ++it) {
    CToken& token = **it;
    if (!token.IsLocked()) {
      token.Lock();
    } else if (token.HasLoaded()) {
      continue;
    }
    busy = true;
    if (--left == 0) {
      return true;
    }
  }
  if (busy) {
    return true;
  }
  mPreloadWorldModels = false;
  mPreloadTokens = rstl::vector< CToken* >();
  return mPreloadWorldModels;
}

bool CLoadUnitManager::ProcessUnloads() {
  bool done = true;
  for (rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > >::iterator it = mUnits.begin(); it != mUnits.end(); ++it) {
    done &= (*it)->ProcessUnloads();
  }
  return !done;
}

bool CLoadUnitManager::ProcessUnloads(const rstl::vector< CGuid >& units) {
  bool done = true;
  for (rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > >::iterator it = mUnits.begin(); it != mUnits.end(); ++it) {
    if (IsOneOf(**it, units)) {
      done &= (*it)->ProcessUnloads();
    }
  }
  return !done;
}

// Of the loaded ones: their ids in order, and all of their tokens.
void CLoadUnitManager::CopyTokenList(rstl::vector< CGuid >& units, rstl::vector< CToken >& tokens) const {
  ulong unitCount = 0;
  ulong tokenCount = 0;
  for (rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > >::const_iterator it = mUnits.begin(); it != mUnits.end();
       ++it) {
    if ((*it)->GetLoadState() == CScriptLoadUnit::kLS_Loaded) {
      ++unitCount;
      tokenCount += long((*it)->GetTokens().size());
    }
  }
  units.clear();
  units.reserve(unitCount);
  tokens.clear();
  tokens.reserve(tokenCount);
  for (rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > >::const_iterator it = mUnits.begin(); it != mUnits.end();
       ++it) {
    if ((*it)->GetLoadState() == CScriptLoadUnit::kLS_Loaded) {
      const rstl::vector< CToken >& own = (*it)->GetTokens();
      const CGuid& id = (*it)->GetData().mId;
      units.insert(rstl::lower_bound(units.begin(), units.end(), id, rstl::less< CGuid >()), id);
      tokens.insert_into(tokens.end(), ulong(long(own.size())), own.begin());
    }
  }
}

bool CLoadUnitManager::DumpTokenList(float seconds) {
  const long start = CStopwatch::Now();
  for (const rstl::ncrc_ptr< CScriptLoadUnit >& unit : mUnits) {
    if (!unit->ClearTokens(seconds - CStopwatch::ToSeconds(CStopwatch::Now() - start))) {
      return false;
    }
  }
  return true;
}

void CLoadUnitManager::SetupInitialLoadUnits(const CGameState& state, NProductionWorkStages::EProductionWorkStage,
                                             const rstl::vector< CGuid >& units) {
  SetupPreloads(state);
  for (const rstl::ncrc_ptr< CScriptLoadUnit >& unit : mUnits) {
    if (IsOneOf(*unit, units)) {
      unit->BeginLoading();
    }
  }
}

void CLoadUnitManager::SetupPreloads(const CGameState&) {
  if (!mPreloadWorldModels) {
    return;
  }
  mPreloadTokens.reserve(8);
  for (rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > >::iterator it = mUnits.begin(); it != mUnits.end(); ++it) {
    if ((*it)->IsForPreload()) {
      (*it)->GetPreloadTokens(mPreloadTokens);
    }
  }
}

void CLoadUnitManager::FilterLoadUnitsForGameMode(const rstl::vector< CGuid >& units, const CGameState&,
                                                  rstl::vector< CGuid >& out) const {
  out.reserve(uint(mUnits.size()));
  for (rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > >::const_iterator it = mUnits.begin(); it != mUnits.end();
       ++it) {
    if (IsOneOf(**it, units) && (*it)->IsForGameMode()) {
      out.push_back((*it)->GetData().mId);
    }
  }
}

void CLoadUnitManager::BeginLoadingLoadUnits(const rstl::vector< CGuid >& units) {
  for (rstl::vector< rstl::ncrc_ptr< CScriptLoadUnit > >::iterator it = mUnits.begin(); it != mUnits.end(); ++it) {
    if (IsOneOf(**it, units)) {
      (*it)->BeginLoading();
    }
  }
}

void CLoadUnitManager::SetPreloadWorldModels(bool preload) { mPreloadWorldModels = preload; }

// Whether one that is loaded shouldn't be any more, or the other way around.
bool CLoadUnitManager::HaveLoadUnitsChangedSinceLastLoad(CStateManager& mgr, const CObjectId& area,
                                                         const CObjectId& parent) const {
  CUniverseStateManager& universe = mgr.GameState().UniverseState();
  const CAreaState* const state = universe.GetAreaState(area);
  const CGameAreaManager& areas = *mgr.AreaManager();
  for (const rstl::ncrc_ptr< CScriptLoadUnit >& unit : mUnits) {
    const CGuid variable = unit->GetData().GetVariableId();
    if (variable == CGuid::skInvalidGuidBase) {
      continue;
    }
    bool wanted = true;
    const rstl::vector< uchar >* const logic = unit->GetData().mLogic.get();
    if (logic != nullptr) {
      CMemoryInStream in(logic->data(), long(logic->size()));
      wanted = NScriptLoadUnitUtils::EvaluateLoadUnitLogic(in, universe, areas, area, parent);
    }
    const rstl::optional_object< int > value = state->GetEnvironmentVars().GetValue(variable);
    if (!value.valid()) {
      continue;
    }
    if (unit->GetLoadState() == CScriptLoadUnit::kLS_Loaded) {
      if (!(wanted && (*value == 1 || *value == 2))) {
        return true;
      }
    } else if (*value != 0 && wanted) {
      return true;
    }
  }
  return false;
}
