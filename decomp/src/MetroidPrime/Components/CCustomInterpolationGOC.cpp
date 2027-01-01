#include "MetroidPrime/Components/CCustomInterpolationGOC.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCustomInterpolation.hpp"
#include "rstl/optional_object.hpp"

static const NScriptMsg::EScriptLink skDestinationHintLink = {0x641a7479}; // the names are guesses
static const NScriptMsg::EScriptLink skPositionPathLink = {0x9bdc722e};
static const NScriptMsg::EScriptLink skOrientationPathLink = {0x19eb6673};
static const NScriptMsg::EScriptLink skRotationPointLink = {0x64dbc2f5};
static const EComponentInterfaceType skPathControlInterface = EComponentInterfaceType(-0xfdbf2dd);

COMPONENT_CASTS_SOURCE(CCustomInterpolationGOC, 0x1349e5ac)

CCustomInterpolationGOC::CCustomInterpolationGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CCustomInterpolationGOC::~CCustomInterpolationGOC() {}

COMPONENT_TYPE_SOURCE(CCustomInterpolationGOC, 0x1349e5ac)

COMPONENT_INTERFACE_SOURCE(CCustomInterpolationGOC, 0x1349e5ac)

void CCustomInterpolationGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x26736165:
    OnAction_InterpolateToCurrentCamera(mgr, msg);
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

void CCustomInterpolationGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCustomInterpolationGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCustomInterpolationGOC::OnAction_InterpolateToCurrentCamera(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.DisplayManager()->CameraManager()->ResetCurrentCameraAndInterpolate(
        mgr, rstl::optional_object< TUniqueId >(GetUniqueId()));
  }
}

bool CCustomInterpolationGOC::IsLinkedToDestinationCameraHint(const CStateManager& mgr, TUniqueId hint) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(hint);
  const TUniqueId& entity = component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId;
  return HasLinkedObject_if(objects, skDestinationHintLink, NGOCUtils::CIsUniqueIdPredicate(entity));
}

TUniqueId CCustomInterpolationGOC::GetPositionPathControlId(const CStateManager& mgr) const {
  return FindLinkedComponent(mgr.GetObjectManager(), skPositionPathLink, skPathControlInterface);
}

TUniqueId CCustomInterpolationGOC::GetOrientationPathControlId(const CStateManager& mgr) const {
  return FindLinkedComponent(mgr.GetObjectManager(), skOrientationPathLink, skPathControlInterface);
}

TUniqueId CCustomInterpolationGOC::GetRotationPointId(const CStateManager& mgr) const {
  return FindLinkedObject(mgr.GetObjectManager(), skRotationPointLink);
}

COMPONENT_CONSTRUCT(CCustomInterpolationGOC)
COMPONENT_SIZE(CCustomInterpolationGOC)

NCameraInterpolation::SInterpolationData CCustomInterpolationGOC::GetInterpolationData() const {
  return NCameraInterpolation::SInterpolationData::FromScriptData(
      Properties< SLdrCustomInterpolation >().mCameraInterpolation);
}
