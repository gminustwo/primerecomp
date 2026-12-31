#include "MetroidPrime/CUniverseStateManager.hpp"

#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/CUniverseState.hpp"

CUniverseStateManager::CUniverseStateManager(const rstl::ncrc_ptr< CUniverseInfo >& info)
: mUniverseInfo(info), mUniverseState(NEW CUniverseState()) {}

CUniverseStateManager::~CUniverseStateManager() {}

void CUniverseStateManager::LoadStateFromStream(CInputBitStream& in, uint version) {
  if (mUniverseState.get() != nullptr) {
    mUniverseState->ResetFromStream(in, version);
  } else {
    mUniverseState.reset(NEW CUniverseState(in, version));
  }
}

void CUniverseStateManager::PutStateToStream(COutputBitStream& out) const { mUniverseState->PutTo(out); }

void CUniverseStateManager::SetUniverseInfo(const rstl::ncrc_ptr< CUniverseInfo >& info) { mUniverseInfo = info; }

const CAreaInfo* CUniverseStateManager::GetAreaInfo(const CObjectId& area) const {
  return mUniverseInfo->GetAreaInfo(area);
}

const CAreaState* CUniverseStateManager::GetAreaState(const CObjectId& area) const {
  return mUniverseState->GetAreaState(area);
}

CAreaState* CUniverseStateManager::AreaState(const CObjectId& area) { return mUniverseState->AreaState(area); }

CAreaState* CUniverseStateManager::ParentAreaStateByGuid(const CGuid& area) {
  return mUniverseState->AreaState(GetParentRoomByGuid(area));
}

const CGuid& CUniverseStateManager::GetParentRoomByGuid(const CGuid& area) const {
  const CAreaInfo* const info = mUniverseInfo->GetAreaInfo(area);
  return info != nullptr ? info->GetWorldId() : CGuid::skInvalidGuidBase;
}

int CUniverseStateManager::GetOrCreateEnvironmentVar(const CObjectId& area, const CGuid& id, int value,
                                                     const rstl::string& name, int flags, int byDefault, int minimum,
                                                     int maximum) {
  CAreaState* state = mUniverseState->AreaState(area);
  if (state == nullptr) {
    state = &mUniverseState->AddStateForArea(area);
  } else {
    const rstl::optional_object< int > old = state->EnvironmentVars().GetValue(id);
    if (old.valid()) {
      return *old;
    }
  }
  state->EnvironmentVars().AddNewValue(id, value, name, flags, byDefault, minimum, maximum);
  return value;
}

CUniverseState& CUniverseStateManager::UniverseState() { return *mUniverseState; }

bool CUniverseStateManager::SetEnvironmentVar(const CObjectId& area, const CGuid& id, int value,
                                              const rstl::string& name, int flags, int byDefault, int minimum,
                                              int maximum) {
  CAreaState* state = mUniverseState->AreaState(area);
  if (state == nullptr) {
    state = &mUniverseState->AddStateForArea(area);
  } else if (state->EnvironmentVars().SetValue(id, value, nullptr, nullptr)) {
    return true;
  }
  return state->EnvironmentVars().AddNewValue(id, value, name, flags, byDefault, minimum, maximum);
}

void CUniverseStateManager::SetEnvironmentVarName(const CObjectId& area, const CGuid& id, const rstl::string& name) {
  CAreaState* const state = mUniverseState->AreaState(area);
  if (state != nullptr) {
    CEnvironmentVariableManager::SEnvironmentVar* const var = state->EnvironmentVars().Var(id);
    if (var != nullptr) {
      var->mName = name;
    }
  }
}

const CUniverseState& CUniverseStateManager::GetUniverseState() const { return *mUniverseState; }

void CUniverseStateManager::ResetUniverseState() { mUniverseState.reset(NEW CUniverseState()); }

void CUniverseStateManager::ConstructAreaStateIfRequired(const CObjectId& area) {
  if (mUniverseState->GetAreaState(area) != nullptr) {
    return;
  }
  const CAreaInfo* const info = mUniverseInfo->GetAreaInfo(area);
  if (info != nullptr) {
    mUniverseState->AddStateForArea(*info);
  } else {
    mUniverseState->AddStateForArea(area);
  }
}

const CGuid& CUniverseStateManager::GetParentZone(const CObjectId& area) const {
  const CAreaInfo* const zone = mUniverseInfo->GetParentZone(area);
  return zone != nullptr ? zone->GetId() : CGuid::skInvalidGuidBase;
}

const CGuid& CUniverseStateManager::GetParentHubOrLevel(const CObjectId& area) const {
  const CAreaInfo* const parent = mUniverseInfo->GetParentHubOrLevel(area);
  return parent != nullptr ? parent->GetId() : CGuid::skInvalidGuidBase;
}
