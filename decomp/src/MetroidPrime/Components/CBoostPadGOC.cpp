#include "MetroidPrime/Components/CBoostPadGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTriggerForceGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoostPad.hpp"

COMPONENT_CASTS_SOURCE(CBoostPadGOC, 0x854924d1)

COMPONENT_TYPE_SOURCE(CBoostPadGOC, 0x854924d1)

COMPONENT_INTERFACE_SOURCE(CBoostPadGOC, 0x854924d1)

void CBoostPadGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x19483c5c: // or ForgetLastBoost: they do the same
  case 0x59a0541e: // or ForgetLastBoost: they do the same
    OnAction_ClearLastBoost(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CBoostPadGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
}

void CBoostPadGOC::OnAction_ApplyBoost(CStateManager& mgr, const CScriptMsg& msg) {}

CBoostPadGOC::CBoostPadGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CBoostPadGOC::BeforeThink)
, mData(IBoostPadData::BuildFromScriptData(InterfaceOf< SLdrIBoostPadData >(Properties< SLdrBoostPad >().x8_)))
, mForce(nullptr) {
  mBoosted.reserve(4);
}

CBoostPadGOC::~CBoostPadGOC() {}

void CBoostPadGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  ClearInternals(mgr);
  mBeforeThinkSlot.Disconnect();
}

void CBoostPadGOC::OnAction_ClearLastBoost(CStateManager& mgr, const CScriptMsg& msg) {
  if (!mBoosted.empty()) {
    mBoosted.pop_back();
  }
}

void CBoostPadGOC::OnAction_ForgetLastBoost(CStateManager& mgr, const CScriptMsg& msg) {
  if (!mBoosted.empty()) {
    mBoosted.pop_back();
  }
}

void CBoostPadGOC::BeforeThink(CStateManager& mgr, float dt) {
  for (rstl::vector< SBoosted >::iterator it = mBoosted.begin(); it != mBoosted.end();) {
    if (mForce != nullptr && it->mForceTimeLeft > 0.f) {
      it->mForceTimeLeft = CMath::NeonMax(it->mForceTimeLeft - dt, 0.f);
      if (it->mForceTimeLeft != 0.f) {
        mForce->UpdateObject(mgr, it->mId);
      }
    }
    if (it->mTimeLeft > 0.f) {
      it->mTimeLeft = CMath::NeonMax(it->mTimeLeft - dt, 0.f);
    }
    if (it->mForceTimeLeft == 0.f && it->mTimeLeft == 0.f) {
      it = mBoosted.erase(it);
    } else {
      ++it;
    }
  }
  if (mBoosted.empty()) {
    mBeforeThinkSlot.SetActive(false);
  }
}

void CBoostPadGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CStateManagerObject& objects = mgr.ObjectManager();
  mForce = CTriggerForceGOC::CastToPtr(objects.ComponentById(
      EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xbd4cfa2f))));
}

void CBoostPadGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    ClearInternals(mgr);
  }
}

void CBoostPadGOC::ClearInternals(CStateManager& mgr) {
  mBeforeThinkSlot.SetActive(false);
  mBoosted.clear();
}

const IBoostPadData* CBoostPadGOC::GetBoostPadData() const { return mData.get(); }

COMPONENT_CONSTRUCT(CBoostPadGOC)
COMPONENT_SIZE(CBoostPadGOC)
