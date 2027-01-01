#include "MetroidPrime/Components/CDynamicActorControlGOC.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicActorControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUnitVectorPayload.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

static const EComponentInterfaceType kPhysicsType = EComponentInterfaceType(0xfbbdacd); // IPhysicsGOC

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_OnGround = {0x77cd05ca};
static const NScriptMsg::EScriptEvent skSE_OffGround = {0xfab0bd62};
static const NScriptMsg::EScriptEvent skSE_CollidedWithFloor = {0x8d9e6b73};
static const NScriptMsg::EScriptEvent skSE_CollidedWithWall = {0x0feb69cf};
static const NScriptMsg::EScriptEvent skSE_CollidedWithCeiling = {0xbb71fc57};
static const NScriptMsg::EScriptEvent skSE_CollidedWithPlayer = {0xcf5e1cfc};
static const NScriptMsg::EScriptEvent skSE_CollidedWithCreature = {0x469be7c2};
static const NScriptMsg::EScriptLink skActorLink = {0x894108b9};

COMPONENT_CASTS_SOURCE(CDynamicActorControlGOC, 0x5746a908)

CDynamicActorControlGOC::CDynamicActorControlGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CDynamicActorControlGOC, 0x5746a908)

COMPONENT_INTERFACE_SOURCE(CDynamicActorControlGOC, 0x5746a908)

void CDynamicActorControlGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x463ec70b:
    OnAction_Stop(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4e9eaa38:
    OnAction_StopAgainstNormal(mgr, msg, PayloadOf< SLdrUnitVectorPayload >(msg));
    break;
  case 0xa58ea00d:
    OnAction_StopAlongNormal(mgr, msg, PayloadOf< SLdrUnitVectorPayload >(msg));
    break;
  }
}

void CDynamicActorControlGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CDynamicActorControlGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

static inline CPhysicsObject* PhysicsObjectOf(CGameObjectComponent* component, CStateManager& mgr) {
  if (component != nullptr && component->GetInterfaceType() == kPhysicsType) {
    return static_cast< IPhysicsGOC* >(component)->PhysicsObject(mgr);
  }
  return nullptr;
}

CDynamicActorControlGOC::~CDynamicActorControlGOC() {}

void CDynamicActorControlGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const TUniqueId id = FindLinkedComponent(mgr.GetObjectManager(), skActorLink, kPhysicsType);
  if (CPhysicsObject* object = PhysicsObjectOf(mgr.ObjectManager().ComponentById(id), mgr)) {
    object->Stop();
  }
}

void CDynamicActorControlGOC::OnAction_StopAlongNormal(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrUnitVectorPayload& payload) {
  if (!IsReallyActive() || !payload.x8_.IsNormalizable()) {
    return;
  }
  const TUniqueId id = FindLinkedComponent(mgr.GetObjectManager(), skActorLink, kPhysicsType);
  if (CPhysicsObject* object = PhysicsObjectOf(mgr.ObjectManager().ComponentById(id), mgr)) {
    const CUnitVector3f normal(payload.x8_);
    const CVector3f& velocity = object->GetState().GetVelocity();
    object->State().SetVelocity(velocity - normal * CVector3f::Dot(velocity, normal));
  }
}

void CDynamicActorControlGOC::OnAction_StopAgainstNormal(CStateManager& mgr, const CScriptMsg& msg,
                                                         const SLdrUnitVectorPayload& payload) {
  if (!IsReallyActive() || !payload.x8_.IsNormalizable()) {
    return;
  }
  const TUniqueId id = FindLinkedComponent(mgr.GetObjectManager(), skActorLink, kPhysicsType);
  if (CPhysicsObject* object = PhysicsObjectOf(mgr.ObjectManager().ComponentById(id), mgr)) {
    const CUnitVector3f normal(payload.x8_);
    CVector3f velocity = object->GetState().GetVelocity();
    const float speed = CVector3f::Dot(velocity, normal);
    if (speed < 0.f) {
      velocity = velocity - normal * speed;
    }
    object->State().SetVelocity(velocity);
  }
}

void CDynamicActorControlGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  LoadFilter(mgr);
}

void CDynamicActorControlGOC::LoadFilter(CStateManager& mgr) {
  if (Properties< SLdrDynamicActorControl >().x8_.get() == nullptr) {
    return;
  }
  const TUniqueId id = FindLinkedObject(mgr.GetObjectManager(), skActorLink);
  CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id);
  if (component == nullptr || component->GetInterfaceType() != kPhysicsType) {
    return;
  }
  if (CPhysicsObject* object = static_cast< IPhysicsGOC* >(component)->PhysicsObject(mgr)) {
    const rstl::auto_ptr< ICollisionFilterType > type = ICollisionFilterType::BuildFromScriptData(
        InterfaceOf< SLdrICollisionFilterType >(Properties< SLdrDynamicActorControl >().x8_));
    object->State().SetCollisionFilter(type->BuildFilter());
  }
  if (CDynamicActorCollisionGOC* collision = CDynamicActorCollisionGOC::CastToPtr(component)) {
    mMovementTypeChangedConnection =
        collision->AddMovementTypeChangedCallback(TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC& >(
            this, &CDynamicActorControlGOC::OnMovementTypeChanged));
    mCollidedWithConnection = collision->AddCollidedWithCallback(
        TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const CCollisionInfoList& >(
            this, &CDynamicActorControlGOC::CollidedWith));
  }
}

void CDynamicActorControlGOC::OnMovementTypeChanged(CStateManager& mgr, CDynamicActorCollisionGOC& collision) {
  QueueScriptMsgs(collision.GetFramesInAir() == 0 ? skSE_OnGround : skSE_OffGround, mgr);
}

void CDynamicActorControlGOC::CollidedWith(CStateManager& mgr, CDynamicActorCollisionGOC& collision,
                                           const CCollisionInfoList& list) {
  if (list.GetCount() == 0) {
    return;
  }
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& other = impact.GetOtherContact(collision.GetUniqueId());
    const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(other.GetScriptObjectId());
    const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity != nullptr) {
      const NScriptMsg::SOriginator originator(entity->GetUniqueId(), entity->Placement().mTransform);
      if (entity->IsPlayer()) {
        QueueScriptMsgs(skSE_CollidedWithPlayer, mgr, originator);
        return;
      }
      if (entity->HasAnyFlag(0x100)) {
        QueueScriptMsgs(skSE_CollidedWithCreature, mgr, originator);
        return;
      }
    }
    const CUnitVector3f& normal = static_cast< const CUnitVector3f& >(other.GetNormal());
    if (NCollisionUtils::is_floor(other.GetMaterial(), normal)) {
      QueueScriptMsgs(skSE_CollidedWithFloor, mgr, OriginatorOf(*this));
      return;
    }
    if (NCollisionUtils::is_wall(other.GetMaterial(), normal)) {
      QueueScriptMsgs(skSE_CollidedWithWall, mgr, OriginatorOf(*this));
      return;
    }
    if (NCollisionUtils::is_ceiling(other.GetMaterial(), normal)) {
      QueueScriptMsgs(skSE_CollidedWithCeiling, mgr, OriginatorOf(*this));
      return;
    }
  }
}

COMPONENT_CONSTRUCT(CDynamicActorControlGOC)
COMPONENT_SIZE(CDynamicActorControlGOC)
