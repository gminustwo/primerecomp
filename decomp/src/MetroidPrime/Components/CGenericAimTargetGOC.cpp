#include "MetroidPrime/Components/CGenericAimTargetGOC.hpp"

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/COrbitTargetGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenericAimTarget.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_OrbitTarget = {0xe7a417e5};
static const EComponentInterfaceType skOrbitTargetInterface = EComponentInterfaceType(0xceafd99c);

COMPONENT_CASTS_SOURCE(CGenericAimTargetGOC, 0xfa73d359)

CGenericAimTargetGOC::CGenericAimTargetGOC(SGOComponentInfo& info)
: IAimTargetGOC(info) {}

COMPONENT_TYPE_SOURCE(CGenericAimTargetGOC, 0xfa73d359)

void CGenericAimTargetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CGenericAimTargetGOC::~CGenericAimTargetGOC() {}

void CGenericAimTargetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    NotifyParentOrbitTargetIsNoLongerActive(mgr);
  }
}

void CGenericAimTargetGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    NotifyParentOrbitTargetIsActive(mgr);
  }
}

void CGenericAimTargetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    NotifyParentOrbitTargetIsActive(mgr);
  } else {
    NotifyParentOrbitTargetIsNoLongerActive(mgr);
  }
}

void CGenericAimTargetGOC::NotifyParentOrbitTargetIsActive(CStateManager& mgr) {
  for (const TUniqueId& id :
       LinkedComponentRange(mgr.GetObjectManager(), skSL_OrbitTarget, skOrbitTargetInterface, nullptr)) {
    if (COrbitTargetGOC* const target = static_cast< COrbitTargetGOC* >(mgr.ObjectManager().ComponentById(id))) {
      target->NotifyIsParentOfActiveAimTarget();
    }
  }
}

void CGenericAimTargetGOC::NotifyParentOrbitTargetIsNoLongerActive(CStateManager& mgr) {
  for (const TUniqueId& id :
       LinkedComponentRange(mgr.GetObjectManager(), skSL_OrbitTarget, skOrbitTargetInterface, nullptr)) {
    if (COrbitTargetGOC* const target = static_cast< COrbitTargetGOC* >(mgr.ObjectManager().ComponentById(id))) {
      target->NotifyIsNoLongerParentOfActiveAimTarget();
    }
  }
}

IAimTargeting::SAimTargetData CGenericAimTargetGOC::CalculateAimTargetData(const CStateManager& mgr, int index,
                                                                           float time) const {
  IAimTargeting::SAimTargetData data = {EntityGOC()->Placement().mTranslation, CVector3f::skZeroVector,
                                        CVector3f::skZeroVector};
  if (const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, *EntityGOC())) {
    if (time > 0.f) {
      data.mPosition = object->PredictMotionState(*mgr.PhysicsWorld(), time).GetTranslation();
    } else {
      data.mPosition = object->GetState().GetTranslation();
    }
    data.mVelocity = object->GetState().GetVelocity();
  }
  data.mPosition +=
      CQuaternion::FromMatrix(EntityGOC()->Placement().mTransform).Transform(Properties< SLdrGenericAimTarget >().x8_);
  return data;
}

NScriptMsg::EScriptLink CGenericAimTargetGOC::GetOrbitTargetScriptLink() const {
  return skSL_OrbitTarget;
}

COMPONENT_CONSTRUCT(CGenericAimTargetGOC)
COMPONENT_SIZE(CGenericAimTargetGOC)
