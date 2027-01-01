#include "MetroidPrime/Components/CCounterAdapterGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCounterAdapter.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skCounter = {0x79686cf3};
static const NScriptMsg::EScriptLink skTarget = {0x89f64ac5};

// Only a component of one type counts.
class CIsComponentTypePredicate : public NGOCUtils::CIsActiveGOCPredicate {
public:
  inline explicit CIsComponentTypePredicate(EGOComponentType type) : mType(type) {}
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override {
    if (!NGOCUtils::CIsActiveGOCPredicate::IsValid(objects, id)) {
      return false;
    }
    const CGameObjectComponent* const component = objects.GetComponentById(id);
    return component != nullptr && component->GetComponentType() == mType;
  }

private:
  EGOComponentType mType;
};

COMPONENT_CASTS_SOURCE(CCounterAdapterGOC, 0x4812e080)

CCounterAdapterGOC::CCounterAdapterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CCounterAdapterGOC::Think)
, mTargetId(TUniqueId(~0u)) {}

COMPONENT_TYPE_SOURCE(CCounterAdapterGOC, 0x4812e080)

COMPONENT_INTERFACE_SOURCE(CCounterAdapterGOC, 0x4812e080)

void CCounterAdapterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCounterAdapterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CCounterAdapterGOC::~CCounterAdapterGOC() {}

void CCounterAdapterGOC::Think(CStateManager& mgr, float dt) {
  CStateManagerObject& objects = mgr.ObjectManager();
  CCounterGOC* const counter = CCounterGOC::CastToPtr(
      objects.ComponentById(FindOneLinkedComponent(objects, skCounter, EComponentInterfaceType(0xa7db53c1))));
  if (counter != nullptr) {
    const int count = mLogic->GetCurrent(mgr, mTargetId);
    counter->SetCount(mgr, count, NScriptMsg::SOriginator(GetUniqueId()), CCounterGOC::kQVOC_Yes);
  }
}

void CCounterAdapterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) { UpdateThink(); }

void CCounterAdapterGOC::UpdateThink() {
  mThinkSlot.SetActive(IsReallyActive() && mTargetId != TUniqueId(~0u) && mLogic.get() != nullptr);
}

void CCounterAdapterGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  BuildLogic();
  CacheTarget(mgr);
  UpdateThink();
}

void CCounterAdapterGOC::BuildLogic() {
  ICounterAdapterLogic::RefreshFromScriptData(
      mLogic, InterfaceOf< SLdrICounterAdapterLogic >(Properties< SLdrCounterAdapter >().x8_));
}

void CCounterAdapterGOC::CacheTarget(CStateManager& mgr) {
  if (const ICounterAdapterLogic* const logic = mLogic.get()) {
    // Two numbers each: the interface and the type of a component that it knows.
    const int* it = logic->begin();
    const int* const end = logic->end();
    for (; it != end; it += 2) {
      mTargetId = FindLinkedComponent_if(mgr.ObjectManager(), skTarget, EComponentInterfaceType(uint(it[0])),
                                         CIsComponentTypePredicate(EGOComponentType(uint(it[1]))));
      if (mTargetId != TUniqueId(~0u)) {
        break;
      }
    }
  }
}

COMPONENT_CONSTRUCT(CCounterAdapterGOC)
COMPONENT_SIZE(CCounterAdapterGOC)
