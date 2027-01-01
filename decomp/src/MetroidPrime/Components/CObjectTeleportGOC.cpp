#include "MetroidPrime/Components/CObjectTeleportGOC.hpp"

#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectTeleport.hpp"
#include "rstl/optional_object.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Follower = {0xf0b8a4e8};
static const EGOComponentType skCreatureMovementType = EGOComponentType(0xa60a6693);
// Values of the properties.
static const ELdrObjectFollowOrientation kFO_Own = ELdrObjectFollowOrientation(0);
static const ELdrObjectFollowOrientation kFO_AsInLevel = ELdrObjectFollowOrientation(1);
static const ELdrObjectFollowOrientation kFO_TurnedInTarget = ELdrObjectFollowOrientation(3);
static const ELdrObjectFollowOrientation kFO_TurnedInWorld = ELdrObjectFollowOrientation(4);
static const ELdrObjectFollowInitialOffsetSpace kOS_Target = ELdrObjectFollowInitialOffsetSpace(1);
static const ELdrObjectFollowInitialOffsetSpace kOS_World = ELdrObjectFollowInitialOffsetSpace(2);
static const ELdrObjectFollowInitialOffsetSpace kOS_AsInLevel = ELdrObjectFollowInitialOffsetSpace(4);

COMPONENT_CASTS_SOURCE(CObjectTeleportGOC, 0xe1c825c9)

CObjectTeleportGOC::~CObjectTeleportGOC() {}

COMPONENT_TYPE_SOURCE(CObjectTeleportGOC, 0xe1c825c9)

COMPONENT_INTERFACE_SOURCE(CObjectTeleportGOC, 0xe1c825c9)

void CObjectTeleportGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x93898bc1:
    OnAction_TeleportToThisObject(mgr, msg);
    break;
  case 0xe7051dfd:
    OnAction_TeleportToOriginator(mgr, msg);
    break;
  }
}

void CObjectTeleportGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CObjectTeleportGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CObjectTeleportGOC::CObjectTeleportGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mInverseAreaTransform(CTransform4f::skIdentity) {}

void CObjectTeleportGOC::OnAction_TeleportToOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    rstl::optional_object< CTransform4f > target = msg.GetOriginator().mTransform;
    if (!target.valid()) {
      const CGameObjectComponent* const originator = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
      if (originator == nullptr || originator->EntityGOC() == nullptr) {
        return;
      }
      target = originator->EntityGOC()->Placement().mTransform;
    }
    TeleportToTransform(mgr, *target);
  }
}

void CObjectTeleportGOC::OnAction_TeleportToThisObject(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TeleportToTransform(mgr, EntityGOC()->Placement().mTransform);
  }
}

void CObjectTeleportGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mInverseAreaTransform = EntityGOC()->GetAreaTransform().GetQuickInverse();
}

void CObjectTeleportGOC::TeleportToTransform(CStateManager& mgr, const CTransform4f& xf) {
  for (const TUniqueId& id : LinkedObjectRange(mgr.GetObjectManager(), skSL_Follower, nullptr)) {
    MoveFollower(mgr, id, xf);
  }
}

void CObjectTeleportGOC::MoveFollower(CStateManager& mgr, const TUniqueId& follower, const CTransform4f& xf) {
  CEntityGOC* const entity = NGOCUtils::RepresentativeEntity(follower, mgr);
  if (entity == nullptr) {
    return;
  }
  CVector3f offset = CVector3f::skZeroVector;
  CTransform4f target = xf;
  const CVector3f& angles = Properties< SLdrObjectTeleport >().x14_;
  const CEulerAngles turn =
      CEulerAngles::FromXYZ(CRelAngle::FromDegrees(angles.GetX()), CRelAngle::FromDegrees(angles.GetY()),
                            CRelAngle::FromDegrees(angles.GetZ()), CEulerAngles::kRO_PitchYawRoll);
  switch (Properties< SLdrObjectTeleport >().mObjectFollowOrientation) {
  case kFO_Own:
    target.SetRotation(entity->Placement().mTransform * CEulerAngles::ToTransform4f(turn, CVector3f::skZeroVector));
    break;
  case kFO_AsInLevel:
    target.SetRotation(xf * mInverseAreaTransform * entity->GetAreaTransform());
    break;
  case kFO_TurnedInTarget:
    target.SetRotation(target * CEulerAngles::ToTransform4f(turn, CVector3f::skZeroVector));
    break;
  case kFO_TurnedInWorld:
    target.SetRotation(CEulerAngles::ToTransform4f(turn, CVector3f::skZeroVector) * target);
    break;
  default:
    break;
  }
  switch (Properties< SLdrObjectTeleport >().mObjectFollowInitialOffsetSpace) {
  case kOS_Target:
    offset = target.Rotate(Properties< SLdrObjectTeleport >().x8_);
    break;
  case kOS_World:
    offset = Properties< SLdrObjectTeleport >().x8_;
    break;
  case kOS_AsInLevel: {
    const CTransform4f& theirs = entity->GetAreaTransform();
    const CTransform4f& ours = EntityGOC()->GetAreaTransform();
    const CVector3f apart(theirs.Get(0, 3) - ours.Get(0, 3), theirs.Get(1, 3) - ours.Get(1, 3),
                          theirs.Get(2, 3) - ours.Get(2, 3));
    offset = target.Rotate(mInverseAreaTransform.TransposeRotate(apart));
    break;
  }
  default:
    break;
  }
  target.AddTranslation(offset);
  const TUniqueId movementId = entity->GetFirstComponentByComponentType(skCreatureMovementType);
  if (movementId != kInvalidUniqueId) {
    if (CCreatureMovementGOC* const movement =
            static_cast< CCreatureMovementGOC* >(mgr.ObjectManager().ComponentById(movementId))) {
      movement->Teleport(mgr, target,
                         Properties< SLdrObjectTeleport >().x29_ ? CPhysicsObject::kRP_No : CPhysicsObject::kRP_Yes);
      return;
    }
  }
  if (CPhysicsObject* const object = NEntityUtils::PhysicsObject(mgr, *entity)) {
    object->TeleportObject(target, CPhysicsObject::kRP_No);
  }
  entity->SetTransform(target);
}

COMPONENT_CONSTRUCT(CObjectTeleportGOC)
COMPONENT_SIZE(CObjectTeleportGOC)
