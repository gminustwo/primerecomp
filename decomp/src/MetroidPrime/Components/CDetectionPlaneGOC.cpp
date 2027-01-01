#include "MetroidPrime/Components/CDetectionPlaneGOC.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/COcclusionGOC.hpp"
#include "MetroidPrime/Components/CRoomControllerGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDetectionPlane.hpp"
#include "rstl/reserve_more.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_InFront = {0xb3a8ec22};
static const NScriptMsg::EScriptEvent skSE_Behind = {0x5fa695ce};

COMPONENT_CASTS_SOURCE(CDetectionPlaneGOC, 0x69091b92)

CDetectionPlaneGOC::CDetectionPlaneGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CDetectionPlaneGOC::~CDetectionPlaneGOC() {}

COMPONENT_TYPE_SOURCE(CDetectionPlaneGOC, 0x69091b92)

COMPONENT_INTERFACE_SOURCE(CDetectionPlaneGOC, 0x69091b92)

void CDetectionPlaneGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CDetectionPlaneGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CDetectionPlaneGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

inline rstl::vector< CDetectionPlaneGOC::SObject >::iterator CDetectionPlaneGOC::FindObject(TUniqueId id) {
  rstl::vector< SObject >::iterator it = mObjects.begin();
  for (; it != mObjects.end(); ++it) {
    if (it->mId == id) {
      break;
    }
  }
  return it;
}

inline bool CDetectionPlaneGOC::IsInFront(const CVector3f& point) const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  const CVector3f normal = xf.GetColumn(2);
  return CVector3f::Dot(normal, point) >= CVector3f::Dot(xf.GetColumn(3), normal);
}

void CDetectionPlaneGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mObjectAddedSlot.reset();
  mObjectRemovedSlot.reset();
  mObjectIdleSlot.reset();
  mObjectChangedSlot.reset();
}

void CDetectionPlaneGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const TUniqueId id = FindLinkedComponent(mgr.ObjectManager(), NScriptMsg::EScriptLink{0xb445928c},
                                           EComponentInterfaceType(0x3f069be4));
  CTouchableTriggerGOC& trigger = *static_cast< CTouchableTriggerGOC* >(mgr.ObjectManager().ComponentById(id));
  mObjectAddedSlot = trigger.AddObjectAddedCallback(
      TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& >(this, &CDetectionPlaneGOC::ObjectAddedCallback));
  mObjectRemovedSlot = trigger.AddObjectRemovedCallback(
      TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& >(this, &CDetectionPlaneGOC::ObjectRemovedCallback));
  mObjectIdleSlot = trigger.AddObjectIdleCallback(TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float >(
      this, &CDetectionPlaneGOC::ObjectIdleCallback));
  mObjectChangedSlot = trigger.AddObjectChangedCallback(
      TFunctorR< void, CStateManager&, const TUniqueId, const TUniqueId >(this, &CDetectionPlaneGOC::ObjectChangedCallback));
  UpdateTouchableTrigger(trigger);
}

void CDetectionPlaneGOC::UpdateTouchableTrigger(CTouchableTriggerGOC& trigger) {
  const CTransform4f identity = CTransform4f::skIdentity;
  trigger.SetOBBBoundingBox(COBBox(identity, EntityGOC()->Placement().mScale));
}

void CDetectionPlaneGOC::ObjectAddedCallback(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {
  if (FindObject(id) != mObjects.end()) {
    return;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return;
  }
  const bool inFront = IsInFront(component->EntityGOC()->Placement().mTranslation);
  rstl::reserve_more(mObjects, 1);
  SObject added;
  added.mId = id;
  added.mInFront = inFront;
  mObjects.push_back(added);
}

void CDetectionPlaneGOC::ObjectRemovedCallback(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {
  const rstl::vector< SObject >::iterator it = FindObject(id);
  if (it != mObjects.end()) {
    *it = mObjects.back();
    mObjects.pop_back();
  }
}

void CDetectionPlaneGOC::ObjectIdleCallback(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger, float time) {
  const rstl::vector< SObject >::iterator it = FindObject(id);
  if (it == mObjects.end()) {
    return;
  }
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(it->mId);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return;
  }
  const bool inFront = IsInFront(component->EntityGOC()->Placement().mTranslation);
  if (it->mInFront != inFront) {
    if (IsReallyActive()) {
      const NScriptMsg::EScriptEvent event = inFront ? skSE_InFront : skSE_Behind;
      QueueScriptMsgs(event, mgr,
                      NScriptMsg::SOriginator(it->mId, component->EntityGOC()->Placement().mTransform));
      const SLdrDetectionPlane& properties = Properties< SLdrDetectionPlane >();
      if ((properties.x8_ && event.mValue == skSE_InFront.mValue) || (properties.x9_ && event.mValue == skSE_Behind.mValue)) {
        DeactivateWholeObject(*this);
        trigger.IgnoreTouches();
      }
    }
    it->mInFront = inFront;
  }
}

void CDetectionPlaneGOC::ObjectChangedCallback(CStateManager& mgr, TUniqueId from, TUniqueId to) {
  const rstl::vector< SObject >::iterator it = FindObject(from);
  if (it != mObjects.end()) {
    it->mId = to;
  }
}

void CDetectionPlaneGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateOcclusionBounds(mgr);
}

void CDetectionPlaneGOC::UpdateOcclusionBounds(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  COcclusionGOC* const occlusion = static_cast< COcclusionGOC* >(objects.ComponentById(
      FindLinkedComponent(objects, NScriptMsg::EScriptLink{0xd13d41f0}, EComponentInterfaceType(-0x95cfcbb))));
  if (occlusion == nullptr) {
    return;
  }
  bool isPortal = false;
  for (const SConnection& connection : GetConnections()) {
    if (CRoomControllerGOC* const room = CRoomControllerGOC::CastToPtr(objects.ComponentById(connection.mTarget.mUniqueId))) {
      room->AddOcclusionPortal(occlusion->GetUniqueId());
      isPortal = true;
    }
  }
  if (isPortal) {
    static const CAABox skUnitBox(CVector3f(-0.5f, -0.5f, -0.5f), CVector3f(0.5f, 0.5f, 0.5f));
    occlusion->UpdateOcclusionQueryBounds(mgr, skUnitBox.GetTransformedAABox(ScaledTransformOf(*EntityGOC())));
    occlusion->UpdateOcclusionQueryState(mgr, IsReallyActive());
  }
}

bool CDetectionPlaneGOC::IsPlaneFacingPoint(const CVector3f& point) const { return IsInFront(point); }

COMPONENT_CONSTRUCT(CDetectionPlaneGOC)
COMPONENT_SIZE(CDetectionPlaneGOC)
