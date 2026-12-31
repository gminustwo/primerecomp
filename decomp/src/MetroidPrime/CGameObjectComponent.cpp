#include "MetroidPrime/CGameObjectComponent.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CValidConnectionPredicate.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/back_insert_iterator.hpp"

void CGameObjectComponent::AreaLoadedCallback(CStateManager&) {}

CValidConnectionPredicate::~CValidConnectionPredicate() {}

IGameObjectComponentVisitorNc::~IGameObjectComponentVisitorNc() {}

bool CValidConnectionPredicate::IsValid(const CStateManagerObject&, TUniqueId) const { return true; }

CGameObjectComponent::SCreateInfo::SCreateInfo(TUniqueId entityId, TUniqueId x4,
                                               const NGeneration::SGenerationInfo& generation, CGameArea& area,
                                               EIsGeneratedObject generated, EIsLayerActive layerActive,
                                               EIsAreaRelativeTransform areaRelative)
: mEntityId(entityId)
, x4_(x4)
, mGeneration(generation)
, mArea(&area)
, mGenerated(generated == kIGO_Yes)
, mLayerActive(layerActive == kILA_Yes)
, mAreaRelative(areaRelative == kIART_Yes) {}

CGameObjectComponent::SCreateInfo::SCreateInfo(TUniqueId entityId, const SCreateInfo& other)
: mEntityId(entityId)
, x4_(other.x4_)
, mGeneration(other.mGeneration)
, mArea(other.mArea)
, mGenerated(other.mGenerated)
, mLayerActive(other.mLayerActive)
, mAreaRelative(other.mAreaRelative) {}

CGameObjectComponent::SEntityLoadedInfo::SEntityLoadedInfo() {}

void CGameObjectComponent::DestroyComponent(CGameObjectComponent& component) {
  SGOComponentInstanceData& instance = *component.mInstance;
  if (instance.mArena.get() != nullptr) {
    // The component itself is in the arena, so that must outlive it.
    const rstl::ncrc_ptr< rstl::owned_memory_arena_allocator > arena(instance.mArena);
    component.mInstance->mArena = rstl::ncrc_ptr< rstl::owned_memory_arena_allocator >();
    component.~CGameObjectComponent();
  } else {
    delete &component;
  }
}

CGameObjectComponent::CGameObjectComponent(SGOComponentInfo& info)
: mInstance(info.mInstance), mUniqueId(info.mUniqueId), mEntity(nullptr), mProperties(info.mProperties) {
  SetLoadState(kLS_Constructed);
  SetComponentActive(info.mActive);
  SetGameObjectActive(true);
  SetLayerActive(true);
  SetTemplateActive(true);
}

CGameObjectComponent::~CGameObjectComponent() {}

void CGameObjectComponent::Create(CStateManager& mgr, const SCreateInfo& info) {
  // An entity is its own; not even the first of its components can be found by its id yet.
  mEntity = CEntityGOC::CastToPtr(GetComponentType() == EGOComponentType(0x749749f1)
                                      ? this
                                      : mgr.ObjectManager().ComponentByIdEvenIfInLimbo(info.mEntityId));
  SetGameObjectActive(mEntity->IsComponentActive());
  SetLayerActive(info.mLayerActive);
  SScriptLinkList& links = mInstance->mLinks;
  for (SScriptLinkList::iterator it = links.begin(); it != links.end();) {
    if (it->mKeep) {
      ++it;
    } else {
      it = links.erase(it);
    }
  }
}

void CGameObjectComponent::EntityLoaded(CStateManager&, const SEntityLoadedInfo&) {}

void CGameObjectComponent::ConnectAreaFunctors(CStateManager& mgr) { ConnectAreaFunctorsInternal(mgr); }

void CGameObjectComponent::ConnectAreaFunctorsInternal(CStateManager&) {}

void CGameObjectComponent::AreaEntitiesLoaded(CStateManager& mgr) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  for (SConnection& connection : mInstance->mConnections) {
    if (connection.mResolve && connection.mTarget.mUniqueId == kInvalidUniqueId) {
      connection.mTarget.mUniqueId = objects.GetUniqueIdForEditorId(connection.mTarget.mEditorId);
    }
  }
  for (SScriptLinkList::iterator it = mInstance->mLinks.begin(); it != mInstance->mLinks.end(); ++it) {
    if (it->mResolve && it->mTarget.mUniqueId == kInvalidUniqueId) {
      it->mTarget.mUniqueId = objects.GetUniqueIdForEditorId(it->mTarget.mEditorId);
    }
  }
  SetLoadState(kLS_AreaLoaded);
}

void* CGameObjectComponent::TypesMatch(int type) const {
  return type == 0 ? const_cast< CGameObjectComponent* >(this) : nullptr;
}

// Inline in the game, like the next one.
bool CGameObjectComponent::IsActive() const { return IsReallyActive(); }

CEntityGOC* CGameObjectComponent::GetEntityGOC() const { return mEntity; }

void CGameObjectComponent::AreaMoved(CStateManager&, const CVector3f&) {}

void CGameObjectComponent::PostAreaMoved(CStateManager&, const CVector3f&) {}

const TUniqueId& CGameObjectComponent::GetEntityUniqueId() const {
  return mEntity == nullptr ? kInvalidUniqueId : mEntity->mUniqueId;
}

SConnectionList& CGameObjectComponent::ConnectionListOwnedCopy() {
  if (!mInstance.owns()) {
    mInstance = mInstance->Clone();
  }
  return mInstance->mConnections;
}

SScriptLinkList& CGameObjectComponent::LinkListOwnedCopy() {
  if (!mInstance.owns()) {
    mInstance = mInstance->Clone();
  }
  return mInstance->mLinks;
}

const NGeneration::SGenerationInfo& CGameObjectComponent::GetGenerationInfo() const {
  return mEntity->GetGeneration();
}

void CGameObjectComponent::OnAction_ActivateGameObject(CStateManager& mgr, const CScriptMsg& msg) {
  OnActivationStateChange(mgr, msg);
}

void CGameObjectComponent::OnAction_DeactivateGameObject(CStateManager& mgr, const CScriptMsg& msg) {
  OnActivationStateChange(mgr, msg);
}

void CGameObjectComponent::OnAction_ActivateComponent(CStateManager& mgr, const CScriptMsg& msg) {
  const bool wasActive = IsReallyActive();
  SetComponentActive(true);
  if (mEntity == this) {
    SetGameObjectActive(true);
  }
  if (IsReallyActive() != wasActive) {
    OnActivationStateChange(mgr, msg);
  }
}

void CGameObjectComponent::OnAction_DeactivateComponent(CStateManager& mgr, const CScriptMsg& msg) {
  const bool wasActive = IsReallyActive();
  SetComponentActive(false);
  if (mEntity == this) {
    SetGameObjectActive(false);
  }
  if (wasActive) {
    OnActivationStateChange(mgr, msg);
  }
}

void CGameObjectComponent::QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr) {
  const rstl::rc_ptr< const SLdrActionPayload > payload;
  const NScriptMsg::SOriginator originator(mUniqueId, mEntity->Placement().mTransform);
  QueueScriptMsgs(event, mgr, originator, payload);
}

void CGameObjectComponent::QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr,
                                           const NScriptMsg::SOriginator& originator) {
  const rstl::rc_ptr< const SLdrActionPayload > payload;
  QueueScriptMsgs(event, mgr, originator, payload);
}

void CGameObjectComponent::QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr,
                                           const NScriptMsg::SOriginator& originator,
                                           const rstl::rc_ptr< const SLdrActionPayload >& payload) {
  for (const SConnection& connection : GetConnections()) {
    if (connection.mEvent == event) {
      QueueScriptMessagesForConnection(mgr, connection, payload, originator);
    }
  }
}

void CGameObjectComponent::QueueScriptMsgs(NScriptMsg::EScriptEvent event, const CStateManager& mgr,
                                           const rstl::rc_ptr< const SLdrActionPayload >& payload) {
  const NScriptMsg::SOriginator originator(mUniqueId, mEntity->Placement().mTransform);
  QueueScriptMsgs(event, mgr, originator, payload);
}

static void SendConnectionMsg(CGameObjectComponent& component, const CStateManager&, const CScriptMsg& msg) {
  component.QueueScriptMsg(msg);
}

static void DropConnectionMsg(CGameObjectComponent&, const CStateManager&, const CScriptMsg&) {}

void CGameObjectComponent::QueueScriptMessagesForConnection(const CStateManager& mgr, const SConnection& connection,
                                                            const rstl::rc_ptr< const SLdrActionPayload >& payload,
                                                            const NScriptMsg::SOriginator& originator) {
  // What comes along only counts if the connection wants something of that kind.
  const rstl::rc_ptr< const SLdrActionPayload >* used = &connection.mPayload;
  if (connection.mPayload.get() != nullptr && payload.get() != nullptr &&
      payload->GetTypedefInterfaceType() == connection.mPayload->GetTypedefInterfaceType()) {
    used = &payload;
  }
  CScriptMsg msg = CScriptMsg::CreateWithOriginator(connection.mAction, mUniqueId, kInvalidUniqueId, originator, *used,
                                                    connection.mEvent);
  const TFunctorR< void, CGameObjectComponent&, const CStateManager&, const CScriptMsg& > queue(
      connection.mSend ? &SendConnectionMsg : &DropConnectionMsg);
  if (connection.mTarget.mUniqueId == kInvalidUniqueId) {
    const CStateManagerObject& objects = mgr.GetObjectManager();
    CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(connection.mTarget);
    while (ids.HasNext()) {
      const TUniqueId id = ids.GetNext();
      if (allow_communication_by_editor_id(objects, *mEntity, id)) {
        msg.SetTarget(id);
        queue(*this, mgr, msg);
      }
    }
  } else {
    msg.SetTarget(connection.mTarget.mUniqueId);
    queue(*this, mgr, msg);
  }
}

void CGameObjectComponent::QueueScriptMsg(const CScriptMsg& msg) { mEntity->GetArea()->QueueScriptMsg(msg); }

void CGameObjectComponent::QueueScriptMsgToSelf(NScriptMsg::EScriptAction action,
                                                const rstl::rc_ptr< const SLdrActionPayload >& payload) {
  CGameArea* const area = mEntity->GetArea();
  area->QueueScriptMsg(CScriptMsg::Create(action, mUniqueId, mUniqueId, payload, NScriptMsg::skNoEvent));
}

void CGameObjectComponent::QueueScriptMsgToGameObject(NScriptMsg::EScriptAction action,
                                                      const rstl::rc_ptr< const SLdrActionPayload >& payload) {
  CGameArea* const area = mEntity->GetArea();
  area->QueueScriptMsg(
      CScriptMsg::Create(action, mUniqueId, GetEntityUniqueId(), payload, NScriptMsg::skNoEvent));
}

SConnectionRange CGameObjectComponent::GetConnectionRange(NScriptMsg::EScriptEvent event,
                                                          ETypedefInterfaceType type) const {
  return SConnectionRange(GetConnections(), event, type);
}

// The first thing a range has.
template < typename Range >
static inline TUniqueId FirstOf(Range range) {
  const typename Range::const_iterator it = range.begin();
  const typename Range::const_iterator end = range.end();
  return it != end ? *it : kInvalidUniqueId;
}

TUniqueId CGameObjectComponent::FindConnectedObject(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                                    NScriptMsg::EScriptAction action) const {
  return FirstOf(ConnectedObjectRange(objects, event, action, nullptr));
}

NGOCIter::CConnectedObjectRange
CGameObjectComponent::ConnectedObjectRange(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                           NScriptMsg::EScriptAction action,
                                           const CValidConnectionPredicate* predicate) const {
  return NGOCIter::CConnectedObjectRange(*this, objects, event, action, predicate);
}

TUniqueId CGameObjectComponent::FindConnectedObject_if(const CStateManagerObject& objects,
                                                       NScriptMsg::EScriptEvent event,
                                                       NScriptMsg::EScriptAction action,
                                                       const CValidConnectionPredicate& predicate) const {
  return FirstOf(ConnectedObjectRange(objects, event, action, &predicate));
}

void CGameObjectComponent::FindConnectedObjects(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                                NScriptMsg::EScriptAction action,
                                                rstl::vector< TUniqueId >& out) const {
  rstl::vector< TUniqueId > found;
  found.reserve(BuildConnectedUniqueObjectCount(objects, event, action));
  NGOCIter::CConnectedObjectRange range = ConnectedObjectRange(objects, event, action, nullptr);
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(found));
  out.swap(found);
}

uint CGameObjectComponent::BuildConnectedUniqueObjectCount(const CStateManagerObject& objects,
                                                           NScriptMsg::EScriptEvent event,
                                                           NScriptMsg::EScriptAction action) const {
  uint count = 0;
  for (const SConnection& connection : GetConnections()) {
    if (connection.mEvent == event && (action == NScriptMsg::skNoAction || connection.mAction == action)) {
      CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(connection.mTarget);
      while (ids.HasNext()) {
        if (allow_communication_by_editor_id(objects, *mEntity, ids.GetNext())) {
          ++count;
        }
      }
    }
  }
  return count;
}

void CGameObjectComponent::FindConnectedObjects_if(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                                   NScriptMsg::EScriptAction action,
                                                   const CValidConnectionPredicate& predicate,
                                                   rstl::vector< TUniqueId >& out) const {
  rstl::vector< TUniqueId > found;
  found.reserve(BuildConnectedUniqueObjectCount(objects, event, action));
  NGOCIter::CConnectedObjectRange range = ConnectedObjectRange(objects, event, action, &predicate);
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(found));
  out.swap(found);
}

TUniqueId CGameObjectComponent::FindLinkedObject(const CStateManagerObject& objects,
                                                 NScriptMsg::EScriptLink link) const {
  return FirstOf(LinkedObjectRange(objects, link, nullptr));
}

NGOCIter::CLinkedObjectRange
CGameObjectComponent::LinkedObjectRange(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                        const CValidConnectionPredicate* predicate) const {
  return NGOCIter::CLinkedObjectRange(*this, objects, link, predicate);
}

TUniqueId CGameObjectComponent::FindLinkedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                    const CValidConnectionPredicate& predicate) const {
  return FirstOf(LinkedObjectRange(objects, link, &predicate));
}

TUniqueId CGameObjectComponent::FindOneLinkedObject(const CStateManagerObject& objects,
                                                    NScriptMsg::EScriptLink link) const {
  return FirstOf(LinkedObjectRange(objects, link, nullptr));
}

TUniqueId CGameObjectComponent::FindOneLinkedObject_if(const CStateManagerObject& objects,
                                                       NScriptMsg::EScriptLink link,
                                                       const CValidConnectionPredicate& predicate) const {
  return FirstOf(LinkedObjectRange(objects, link, &predicate));
}

void CGameObjectComponent::FindLinkedObjects(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                             rstl::vector< TUniqueId >& out) const {
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  NGOCIter::CLinkedObjectRange range = LinkedObjectRange(objects, link, nullptr);
  out.reserve(ulong(range.items().size()));
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(out));
}

uint CGameObjectComponent::BuildLinkedUniqueObjectCount(const CStateManagerObject& objects,
                                                        NScriptMsg::EScriptLink link) const {
  uint count = 0;
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (it->mLink == link) {
      CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(it->mTarget);
      while (ids.HasNext()) {
        if (allow_communication_by_editor_id(objects, *mEntity, ids.GetNext())) {
          ++count;
        }
      }
    }
  }
  return count;
}

void CGameObjectComponent::FindLinkedObjects(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                             rstl::growable_reserved_vector< TUniqueId, 32 >& out) const {
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  NGOCIter::CLinkedObjectRange range = LinkedObjectRange(objects, link, nullptr);
  out.reserve(ulong(range.items().size()));
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(out));
}

void CGameObjectComponent::FindLinkedObjects_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                const CValidConnectionPredicate& predicate,
                                                rstl::vector< TUniqueId >& out) const {
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  NGOCIter::CLinkedObjectRange range = LinkedObjectRange(objects, link, &predicate);
  out.reserve(ulong(range.items().size()));
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(out));
}

void CGameObjectComponent::FindLinkedObjects_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                const CValidConnectionPredicate& predicate,
                                                rstl::growable_reserved_vector< TUniqueId, 32 >& out) const {
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  NGOCIter::CLinkedObjectRange range = LinkedObjectRange(objects, link, &predicate);
  out.reserve(ulong(range.items().size()));
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(out));
}

void CGameObjectComponent::FindLinkedRepresentativeObjects(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                                           rstl::vector< TUniqueId >& out) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (it->mLink == link) {
      CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(it->mTarget);
      while (ids.HasNext()) {
        const TUniqueId id = ids.GetNext();
        if (allow_communication_by_editor_id(objects, *mEntity, id)) {
          if (const CEntityGOC* entity = NGOCUtils::GetRepresentativeEntity(id, mgr)) {
            out.push_back(entity->GetUniqueId());
          }
        }
      }
    }
  }
}

void CGameObjectComponent::FindLinkedRepresentativeObjects_if(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                                              const CValidConnectionPredicate& predicate,
                                                              rstl::vector< TUniqueId >& out) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (it->mLink == link) {
      CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(it->mTarget);
      while (ids.HasNext()) {
        const TUniqueId id = ids.GetNext();
        if (allow_communication_by_editor_id(objects, *mEntity, id)) {
          const CGameObjectComponent* component = objects.GetComponentById(id);
          const CEntityGOC* entity = component != nullptr ? component->EntityGOC() : nullptr;
          const CEntityGOC* representative = NGOCUtils::GetRepresentativeEntity(id, mgr);
          if (entity != nullptr && representative != nullptr &&
              predicate.IsValid(objects, representative->GetUniqueId()) &&
              (representative == entity || predicate.IsValid(objects, entity->GetUniqueId()))) {
            out.push_back(representative->GetUniqueId());
          }
        }
      }
    }
  }
}

TUniqueId CGameObjectComponent::FindLinkedComponent(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                    EComponentInterfaceType type) const {
  return FirstOf(LinkedComponentRange(objects, link, type, nullptr));
}

NGOCIter::CLinkedComponentRange
CGameObjectComponent::LinkedComponentRange(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                           EComponentInterfaceType type,
                                           const CValidConnectionPredicate* predicate) const {
  return NGOCIter::CLinkedComponentRange(*this, objects, link, type, predicate);
}

TUniqueId CGameObjectComponent::FindLinkedComponent_if(const CStateManagerObject& objects,
                                                       NScriptMsg::EScriptLink link, EComponentInterfaceType type,
                                                       const CValidConnectionPredicate& predicate) const {
  return FirstOf(LinkedComponentRange(objects, link, type, &predicate));
}

TUniqueId CGameObjectComponent::FindLinkedComponentPrioritized_if(
    const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
    const rstl::vector< EComponentInterfaceType >& types, const CValidConnectionPredicate& predicate) const {
  for (rstl::vector< EComponentInterfaceType >::const_iterator type = types.begin(); type != types.end(); ++type) {
    for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
      if (it->mLink == link) {
        CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(it->mTarget);
        while (ids.HasNext()) {
          const TUniqueId id = ids.GetNext();
          if (allow_communication_by_editor_id(objects, *mEntity, id)) {
            if (const CGameObjectComponent* component = objects.GetComponentById(id)) {
              TUniqueId found = kInvalidUniqueId;
              if (component->GetInterfaceType() == *type) {
                found = id;
              } else if (const CEntityGOC* entity = CEntityGOC::CastToConstPtr(component)) {
                found = entity->GetFirstComponentByInterfaceType(objects, *type);
              }
              if (found != kInvalidUniqueId && predicate.IsValid(objects, found)) {
                return found;
              }
            }
          }
        }
      }
    }
  }
  return kInvalidUniqueId;
}

TUniqueId CGameObjectComponent::FindOneLinkedComponent(const CStateManagerObject& objects,
                                                       NScriptMsg::EScriptLink link,
                                                       EComponentInterfaceType type) const {
  return FirstOf(LinkedComponentRange(objects, link, type, nullptr));
}

TUniqueId CGameObjectComponent::FindOneLinkedComponent_if(const CStateManagerObject& objects,
                                                          NScriptMsg::EScriptLink link, EComponentInterfaceType type,
                                                          const CValidConnectionPredicate& predicate) const {
  return FirstOf(LinkedComponentRange(objects, link, type, &predicate));
}

void CGameObjectComponent::FindLinkedComponents(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                EComponentInterfaceType type, rstl::vector< TUniqueId >& out) const {
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  NGOCIter::CLinkedComponentRange range = LinkedComponentRange(objects, link, type, nullptr);
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(out));
}

void CGameObjectComponent::FindLinkedComponents_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                   EComponentInterfaceType type,
                                                   const CValidConnectionPredicate& predicate,
                                                   rstl::vector< TUniqueId >& out) const {
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  NGOCIter::CLinkedComponentRange range = LinkedComponentRange(objects, link, type, &predicate);
  rstl::copy(range.begin(), range.end(), rstl::back_inserter(out));
}

void CGameObjectComponent::FindLinkedComponentsPrioritized(const CStateManagerObject& objects,
                                                           NScriptMsg::EScriptLink link,
                                                           const rstl::vector< EComponentInterfaceType >& types,
                                                           rstl::vector< TUniqueId >& out) const {
  out.clear();
  out.reserve(BuildLinkedUniqueObjectCount(objects, link));
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (it->mLink == link) {
      CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(it->mTarget);
      while (ids.HasNext()) {
        const TUniqueId id = ids.GetNext();
        if (allow_communication_by_editor_id(objects, *mEntity, id)) {
          if (const CGameObjectComponent* component = objects.GetComponentById(id)) {
            TUniqueId found = kInvalidUniqueId;
            for (rstl::vector< EComponentInterfaceType >::const_iterator type = types.begin(); type != types.end();
                 ++type) {
              if (component->GetInterfaceType() == *type) {
                found = id;
                break;
              }
            }
            if (found == kInvalidUniqueId) {
              if (const CEntityGOC* entity = CEntityGOC::CastToConstPtr(component)) {
                for (rstl::vector< EComponentInterfaceType >::const_iterator type = types.begin(); type != types.end();
                     ++type) {
                  found = entity->GetFirstComponentByInterfaceType(objects, *type);
                  if (found != kInvalidUniqueId) {
                    break;
                  }
                }
              }
            }
            if (found != kInvalidUniqueId) {
              out.push_back(found);
            }
          }
        }
      }
    }
  }
}

void CGameObjectComponent::VisitLinkedComponents(CStateManager& mgr, NScriptMsg::EScriptLink link,
                                                 EComponentInterfaceType type,
                                                 IGameObjectComponentVisitorNc& visitor) const {
  NGOCIter::CLinkedComponentRange range = LinkedComponentRange(mgr.GetObjectManager(), link, type, nullptr);
  const NGOCIter::CLinkedComponentRange::const_iterator end = range.end();
  for (NGOCIter::CLinkedComponentRange::const_iterator it = range.begin(); it != end; ++it) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(*it)) {
      visitor.Visit(mgr, *component);
    }
  }
}

bool CGameObjectComponent::HasConnectedEvent(NScriptMsg::EScriptEvent event) const {
  for (const SConnection& connection : GetConnections()) {
    if (connection.mEvent == event) {
      return true;
    }
  }
  return false;
}

bool CGameObjectComponent::HasConnectedObject(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                              NScriptMsg::EScriptAction action) const {
  return FindConnectedObject(objects, event, action) != kInvalidUniqueId;
}

bool CGameObjectComponent::HasConnectedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                                 NScriptMsg::EScriptAction action,
                                                 const CValidConnectionPredicate& predicate) const {
  return FindConnectedObject_if(objects, event, action, predicate) != kInvalidUniqueId;
}

bool CGameObjectComponent::HasLinkedObject(const CStateManagerObject& objects, NScriptMsg::EScriptLink link) const {
  return FindLinkedObject(objects, link) != kInvalidUniqueId;
}

bool CGameObjectComponent::HasLinkedObject_if(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                              const CValidConnectionPredicate& predicate) const {
  return FindLinkedObject_if(objects, link, predicate) != kInvalidUniqueId;
}

bool CGameObjectComponent::HasLink(NScriptMsg::EScriptLink link) const {
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (it->mLink == link) {
      return true;
    }
  }
  return false;
}

uint CGameObjectComponent::BuildLinkedEditorIdCount(NScriptMsg::EScriptLink link) const {
  uint count = 0;
  for (SScriptLinkList::const_iterator it = GetLinks().begin(); it != GetLinks().end(); ++it) {
    if (it->mLink == link) {
      ++count;
    }
  }
  return count;
}

NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange >
CGameObjectComponent::LinkedObjectRangeWithData(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                const CValidConnectionPredicate* predicate) const {
  return NGOCIter::TRangeWrapper< NGOCIter::CLinkedObjectRange >(LinkedObjectRange(objects, link, predicate));
}

NGOCIter::CLinkedRepresentativeObjectRange
CGameObjectComponent::LinkedRepresentativeObjectRange(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                                      const CValidConnectionPredicate* predicate) const {
  return NGOCIter::CLinkedRepresentativeObjectRange(*this, mgr, link, predicate);
}

NGOCIter::TRangeWrapper< NGOCIter::CLinkedRepresentativeObjectRange >
CGameObjectComponent::LinkedRepresentativeObjectRangeWithData(const CStateManager& mgr, NScriptMsg::EScriptLink link,
                                                              const CValidConnectionPredicate* predicate) const {
  return NGOCIter::TRangeWrapper< NGOCIter::CLinkedRepresentativeObjectRange >(
      LinkedRepresentativeObjectRange(mgr, link, predicate));
}

NGOCIter::TRangeWrapper< NGOCIter::CLinkedComponentRange >
CGameObjectComponent::LinkedComponentRangeWithData(const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                                   EComponentInterfaceType type,
                                                   const CValidConnectionPredicate* predicate) const {
  return NGOCIter::TRangeWrapper< NGOCIter::CLinkedComponentRange >(
      LinkedComponentRange(objects, link, type, predicate));
}

NGOCIter::TRangeWrapper< NGOCIter::CConnectedObjectRange >
CGameObjectComponent::ConnectedObjectRangeWithData(const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                                   NScriptMsg::EScriptAction action,
                                                   const CValidConnectionPredicate* predicate) const {
  return NGOCIter::TRangeWrapper< NGOCIter::CConnectedObjectRange >(
      ConnectedObjectRange(objects, event, action, predicate));
}

NGOCIter::CLinkedComponentsPrioritizedRange
CGameObjectComponent::LinkedComponentPrioritizedRange(const CStateManagerObject& objects,
                                                      NScriptMsg::EScriptLink link,
                                                      const rstl::vector< EComponentInterfaceType >& types) const {
  return NGOCIter::CLinkedComponentsPrioritizedRange(*this, objects, link, types);
}

NGOCIter::TRangeWrapper< NGOCIter::CLinkedComponentsPrioritizedRange >
CGameObjectComponent::LinkedComponentPrioritizedRangeWithData(
    const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
    const rstl::vector< EComponentInterfaceType >& types) const {
  return NGOCIter::TRangeWrapper< NGOCIter::CLinkedComponentsPrioritizedRange >(
      LinkedComponentPrioritizedRange(objects, link, types));
}

void CGameObjectComponent::IncrementUniqueIdVersion(CStateManagerObject& objects) {
  mUniqueId = objects.IncrementUniqueIdVersion(*this);
}

NGeneration::EResetResult CGameObjectComponent::ResetForGeneration(CStateManager&,
                                                                   const NGeneration::SGenerateOptions&) {
  return NGeneration::kRR_NotSupported;
}
