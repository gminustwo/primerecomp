#include "MetroidPrime/Components/CPhazonDriverMP1GOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

// The name is a guess.
static const NScriptMsg::EScriptLink skPhaseLink = {0xc15b202a};

COMPONENT_CASTS_SOURCE(CPhazonDriverMP1GOC, 0x73a6d8f1)

CPhazonDriverMP1GOC::CPhazonDriverMP1GOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPhazonDriverMP1GOC::Think)
, mPhaseUtil(nullptr)
, mPhazonLevel(0.f) {}

COMPONENT_TYPE_SOURCE(CPhazonDriverMP1GOC, 0x73a6d8f1)

COMPONENT_INTERFACE_SOURCE(CPhazonDriverMP1GOC, 0x73a6d8f1)

void CPhazonDriverMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CPhazonDriverMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

CPhazonDriverMP1GOC::~CPhazonDriverMP1GOC() {}

void CPhazonDriverMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mPhazonLevel = 0.f;
  RebuildPhaseUtil(mgr);
  UpdateThinkHandle();
}

void CPhazonDriverMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mPhaseUtil.get() != nullptr) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhazonLevel, msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
    }
  } else if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
  UpdateThinkHandle();
}

void CPhazonDriverMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
  mPhaseUtil.reset();
}

void CPhazonDriverMP1GOC::Think(CStateManager& mgr, float dt) {
  const float level = GetPhazonLevel(mgr);
  if (level != mPhazonLevel) {
    UpdatePhaseResponders(mgr, level);
    mPhazonLevel = level;
  }
}

void CPhazonDriverMP1GOC::RebuildPhaseUtil(CStateManager& mgr) {
  if (mPhaseUtil.get() == nullptr) {
    mPhaseUtil.reset(NEW CPhaseDriverUtil());
  }
  if (HasLinkedObject(mgr.GetObjectManager(), skPhaseLink)) {
    mPhaseUtil->ClearCachedEntries();
    mPhaseUtil->AddCacheEntriesByLink(mgr, *this, skPhaseLink);
    if (IsReallyActive()) {
      mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mPhaseUtil->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, mPhazonLevel, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
    }
  } else {
    mPhaseUtil->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CPhazonDriverMP1GOC::UpdateThinkHandle() {
  mThinkSlot.SetActive(IsReallyActive());
}

void CPhazonDriverMP1GOC::UpdatePhaseResponders(CStateManager& mgr, float phase) {
  if (mPhaseUtil.get() != nullptr) {
    mPhaseUtil->SetPhaseOnCachedEntries(mgr, *this, phase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
  }
}

float CPhazonDriverMP1GOC::GetPhazonLevel(CStateManager& mgr) {
  return static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetPlayer()->GetPhazonLevel();
}

COMPONENT_CONSTRUCT(CPhazonDriverMP1GOC)
COMPONENT_SIZE(CPhazonDriverMP1GOC)
