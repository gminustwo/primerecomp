#include "MetroidPrime/Components/CCreatureTargetableGOC.hpp"

#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "rstl/reserve_more.hpp"

COMPONENT_CASTS_SOURCE(CCreatureTargetableGOC, 0xefed81f1)

CCreatureTargetableGOC::CCreatureTargetableGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mTargetable(true) {}

COMPONENT_TYPE_SOURCE(CCreatureTargetableGOC, 0xefed81f1)

void CCreatureTargetableGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1e0f7465:
    OnAction_EnableTargetable(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x89168eed:
    OnAction_DisableTargetable(mgr, msg);
    break;
  }
}

void CCreatureTargetableGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureTargetableGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureTargetableGOC::OnAction_EnableTargetable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTargetable = true;
  }
}

void CCreatureTargetableGOC::OnAction_DisableTargetable(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mTargetable = false;
  }
}

CCreatureTargetableGOC::~CCreatureTargetableGOC() {}

void CCreatureTargetableGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureTargetableGOC::Reset});
  }
}

void CCreatureTargetableGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mTargetable = true;
}

NGeneration::EResetResult CCreatureTargetableGOC::ResetForGeneration(CStateManager& mgr,
                                                                     const NGeneration::SGenerateOptions& options) {
  mTargetable = true;
  return NGeneration::EResetResult(0);
}

void CCreatureTargetableGOC::ConnectIsTargetable(const TIsTargetableCallback& callback) {
  rstl::reserve_more(mIsTargetable, 1);
  mIsTargetable.push_back(callback);
}

const bool CCreatureTargetableGOC::IsTargetable() const {
  if (!mTargetable) {
    return false;
  }
  for (const TIsTargetableCallback& callback : mIsTargetable) {
    if (!callback()) {
      return false;
    }
  }
  return true;
}

COMPONENT_CONSTRUCT(CCreatureTargetableGOC)
COMPONENT_SIZE(CCreatureTargetableGOC)
