#include "MetroidPrime/Components/CTriggerForceGOC.hpp"

#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NTriggerForceUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerForce.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Trigger = {0x0dd3159c};
static const NScriptMsg::EScriptLink skSL_CollisionLogic = {0x70deb8e4};
static const NScriptMsg::EScriptLink skSL_Target = {0x8ea4e4b9};

COMPONENT_CASTS_SOURCE(CTriggerForceGOC, 0xbd4cfa2f)

COMPONENT_TYPE_SOURCE(CTriggerForceGOC, 0xbd4cfa2f)

COMPONENT_INTERFACE_SOURCE(CTriggerForceGOC, 0xbd4cfa2f)

void CTriggerForceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTriggerForceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CTriggerForceGOC::CTriggerForceGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mForceField(IForceField::BuildFromScriptData(InterfaceOf< SLdrIForceField >(Properties< SLdrTriggerForce >().x8_))) {}

CTriggerForceGOC::~CTriggerForceGOC() {}

void CTriggerForceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mObjectAddedSlot.reset();
  mObjectIdleSlot.reset();
  mForceObjectSlot.reset();
}

void CTriggerForceGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CStateManagerObject& objects = mgr.ObjectManager();
  const TUniqueId triggerId = FindLinkedObject(objects, skSL_Trigger);
  if (triggerId != kInvalidUniqueId) {
    if (CTouchableTriggerGOC* const trigger = CTouchableTriggerGOC::CastToPtr(objects.ComponentById(triggerId))) {
      mObjectAddedSlot = trigger->AddObjectAddedCallback(
          TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& >(
              this, &CTriggerForceGOC::ObjectAddedInTrigger));
      mObjectIdleSlot = trigger->AddObjectIdleCallback(
          TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float >(
              this, &CTriggerForceGOC::UpdateObjectInTrigger));
      return;
    }
  }
  const TUniqueId logicId = FindLinkedObject(objects, skSL_CollisionLogic);
  if (logicId == kInvalidUniqueId) {
    return;
  }
  CGameObjectComponent* const object = objects.ComponentById(logicId);
  if (object == nullptr || object->EntityGOC() == nullptr) {
    return;
  }
  if (CCollisionLogicGOC* const logic = FindComponent< CCollisionLogicGOC >(mgr, *object->EntityGOC(), 0x4368e960)) {
    mForceObjectSlot = logic->ConnectForceObjectCallback(
        TFunctorR< void, CStateManager&, const TUniqueId& >(this, &CTriggerForceGOC::UpdateObject));
  }
}

void CTriggerForceGOC::ObjectAddedInTrigger(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {
  UpdateObjectAndApplyForce(mgr, id, *trigger.EntityGOC());
}

void CTriggerForceGOC::UpdateObjectInTrigger(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger,
                                             float dt) {
  UpdateObjectAndApplyForce(mgr, id, *trigger.EntityGOC());
}

void CTriggerForceGOC::UpdateObject(CStateManager& mgr, const TUniqueId& id) {
  UpdateObjectAndApplyForce(mgr, id, *EntityGOC());
}

void CTriggerForceGOC::UpdateObjectAndApplyForce(CStateManager& mgr, TUniqueId id, const CEntityGOC& entity) {
  if (mForceField.get() == nullptr) {
    return;
  }
  CGameObjectComponent* const object = mgr.ObjectManager().ComponentById(id);
  if (object == nullptr) {
    return;
  }
  CEntityGOC* const other = object->EntityGOC();
  const ITouchableGOC* const touchable =
      object->GetInterfaceType() == EComponentInterfaceType(0x3f069be4) ? static_cast< ITouchableGOC* >(object) : nullptr;
  const CVector3f force =
      mForceField->GetObjectForce(mgr, entity, touchable, *this, AsReal(Properties< SLdrTriggerForce >().x18_));
  ApplyForce(*other, mgr, force, mgr.PhysicsWorld()->GetScaledTimeStep());
}

void CTriggerForceGOC::ApplyForce(CEntityGOC& entity, CStateManager& mgr, CVector3f force, float dt) {
  CStateManagerObject& objects = mgr.ObjectManager();
  rstl::vector< TUniqueId > ids;
  entity.GetAllComponentsByInterfaceType(objects, EComponentInterfaceType(0x0fbbdacd), ids);
  for (rstl::vector< TUniqueId >::const_iterator id = ids.begin(); id != ids.end(); ++id) {
    if (CDynamicActorCollisionGOC* const collision =
            CDynamicActorCollisionGOC::CastToPtr(objects.ComponentById(*id))) {
      const TUniqueId trigger = FindLinkedObject(objects, skSL_Trigger);
      const SLdrTriggerForce& properties = Properties< SLdrTriggerForce >();
      NTriggerForceUtils::ApplyForceToPhysicsObject(mgr, *collision, force, AsReal(properties.x1c_),
                                                    entity.IsPlayer() ? AsReal(properties.x20_) : 0.f, dt, trigger);
    }
  }
}

rstl::optional_object< CVector3f > CTriggerForceGOC::GetForceFieldTarget(CStateManager& mgr, const CVector3f& position,
                                                                         EForceFieldTargetLogic logic) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  rstl::vector< TUniqueId > ids;
  FindLinkedObjects_if(objects, skSL_Target, NEntityUtils::CIsActiveEntityPredicate(), ids);
  if (!ids.empty()) {
    TUniqueId target = kInvalidUniqueId;
    if (logic == kFTL_Nearest) {
      float nearest = 3.4028235e+38f;
      for (rstl::vector< TUniqueId >::const_iterator id = ids.begin(); id != ids.end(); ++id) {
        const CGameObjectComponent* const object = objects.GetComponentById(*id);
        if (object != nullptr && object->EntityGOC() != nullptr) {
          const float distance = (object->EntityGOC()->Placement().mTranslation - position).MagSquared();
          if (distance < nearest) {
            nearest = distance;
            target = *id;
          }
        }
      }
    } else if (logic == kFTL_Random) {
      target = ids[EntityGOC()->GetArea()->Random().RangeI(0, ids.size() - 1)];
    }
    const CGameObjectComponent* const object = objects.GetComponentById(target);
    if (object != nullptr && object->EntityGOC() != nullptr) {
      return object->EntityGOC()->Placement().mTranslation;
    }
  }
  return rstl::optional_object< CVector3f >();
}

COMPONENT_CONSTRUCT(CTriggerForceGOC)
COMPONENT_SIZE(CTriggerForceGOC)
