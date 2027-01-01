#include "MetroidPrime/Components/CObjectSelectorGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectSelector.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSelected = {0x1cea3ee3};
static const NScriptMsg::EScriptEvent skNothingSelected = {0x74f1d139};
static const NScriptMsg::EScriptLink skSL_Fallback = {0xf9252ccf};
static const NScriptMsg::EScriptLink skSL_Representative = {0x9f9686d2};
static const NScriptMsg::EScriptLink skSL_Objects = {0x2270a505};
static const EComponentInterfaceType skWaypointInterface = EComponentInterfaceType(0xd898656d);

namespace {
// Pings the waypoints of the object.
class CPingVisitor : public IGameObjectComponentVisitorNc {
public:
  inline explicit CPingVisitor(TUniqueId sender)
  : mSender(sender) {}
  void Visit(CStateManager& mgr, CGameObjectComponent& component) override {
    component.QueueScriptMsg(CScriptMsg::Create(CWaypointGOC::GetPingAction(), mSender, component.GetUniqueId(),
                                                rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
  }

private:
  TUniqueId mSender;
};
} // namespace

COMPONENT_CASTS_SOURCE(CObjectSelectorGOC, 0xed02de02)

COMPONENT_TYPE_SOURCE(CObjectSelectorGOC, 0xed02de02)

COMPONENT_INTERFACE_SOURCE(CObjectSelectorGOC, 0xed02de02)

void CObjectSelectorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CObjectSelectorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1f9f4b12:
    OnAction_Select(mgr, msg);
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
  }
}

void CObjectSelectorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CObjectSelectorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CObjectSelectorGOC::CObjectSelectorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mMethod(IObjectSelectionMethod::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrIObjectSelectionMethod >& >(Properties< SLdrObjectSelector >().x8_)))
, mSelectedId(kInvalidUniqueId)
, mFallbackId(kInvalidUniqueId) {}

CObjectSelectorGOC::~CObjectSelectorGOC() {}

void CObjectSelectorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mFallbackId = FindLinkedObject(mgr.GetObjectManager(), skSL_Fallback);
  FindLinkedObjects(mgr.GetObjectManager(), skSL_Objects, mConnectedObjects);
}

void CObjectSelectorGOC::OnAction_Select(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Select(mgr);
  }
}

TUniqueId CObjectSelectorGOC::Select(CStateManager& mgr) {
  IObjectSelectionMethod* const method = mMethod.get();
  if (method == nullptr) {
    return mSelectedId;
  }
  if (method->RebuildObjectListOnSelect()) {
    FindLinkedObjects(mgr.GetObjectManager(), skSL_Objects, mConnectedObjects);
  }
  const IObjectSelectionMethod::SSelectionResult result = method->SelectObject(mgr, *this);
  mSelectedId = result.mObject;
  if (mSelectedId == kInvalidUniqueId && result.mTransform.valid()) {
    CGameObjectComponent* const fallback = mgr.ObjectManager().ComponentById(mFallbackId);
    CEntityGOC* const entity = fallback != nullptr ? fallback->EntityGOC() : nullptr;
    if (entity != nullptr) {
      entity->SetTransform(*result.mTransform);
      mSelectedId = mFallbackId;
    }
  }
  CGameObjectComponent* const selected = mgr.ObjectManager().ComponentById(mSelectedId);
  CEntityGOC* const entity = selected != nullptr ? selected->EntityGOC() : nullptr;
  if (entity == nullptr) {
    QueueScriptMsgs(skNothingSelected, mgr,
                    NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform));
    return mSelectedId;
  }
  QueueScriptMsgs(skSelected, mgr, NScriptMsg::SOriginator(mSelectedId, entity->Placement().mTransform));
  if (Properties< SLdrObjectSelector >().x18_) {
    CPingVisitor visitor(GetUniqueId());
    entity->VisitComponentsByInterfaceType(mgr, skWaypointInterface, visitor);
  }
  return mSelectedId;
}

TUniqueId CObjectSelectorGOC::GetRepresentativeObjectId(const CStateManager& mgr) const {
  return FindLinkedObject(mgr.GetObjectManager(), skSL_Representative);
}

COMPONENT_CONSTRUCT(CObjectSelectorGOC)
COMPONENT_SIZE(CObjectSelectorGOC)
