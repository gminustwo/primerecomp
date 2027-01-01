#include "MetroidPrime/NGOCIter.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CValidConnectionPredicate.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

bool allow_communication_by_editor_id(const CStateManagerObject& objects, const CEntityGOC& entity, TUniqueId id) {
  if (entity.GetGeneration().mGeneratorId == kInvalidUniqueId) {
    return true;
  }
  const CGameObjectComponent* component = objects.GetComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return false;
  }
  const CEntityGOC* other = component->EntityGOC();
  if (other->GetGeneration().mGeneratorId == kInvalidUniqueId) {
    return true;
  }

  // Objects can be made by generated ones: compare each step up from here with each from there.
  const CEntityGOC* self = &entity;
  while (self != nullptr && self->GetGeneration().mGeneratorId != kInvalidUniqueId) {
    const NGeneration::SGenerationInfo& own = self->GetGeneration();
    const CEntityGOC* theirs = other;
    while (theirs != nullptr && theirs->GetGeneration().mGeneratorId != kInvalidUniqueId) {
      const NGeneration::SGenerationInfo& info = theirs->GetGeneration();
      if (own.mSetId == info.mSetId) {
        return own.mGeneratorId == info.mGeneratorId && own.x14_ == info.x14_;
      }
      const CGameObjectComponent* generator = objects.GetComponentById(info.mGeneratorId);
      theirs = generator != nullptr ? generator->EntityGOC() : nullptr;
    }
    const CGameObjectComponent* generator = objects.GetComponentById(own.mGeneratorId);
    self = generator != nullptr ? generator->EntityGOC() : nullptr;
  }
  return true;
}

CUniqueIdEnumerator::CUniqueIdEnumerator(TUniqueId id, const TRange& range) : mId(id), mRange(range) {}

bool CUniqueIdEnumerator::HasNext() const { return mId != kInvalidUniqueId || !Same(mRange.first, mRange.second); }

TUniqueId CUniqueIdEnumerator::GetNext() {
  if (!Same(mRange.first, mRange.second)) {
    const TUniqueId id = mRange.first->second;
    ++mRange.first;
    return id;
  }
  const TUniqueId id = mId;
  mId = kInvalidUniqueId;
  return id;
}

ulong CUniqueIdEnumerator::RemainingCount() const {
  const ulong single = mId != kInvalidUniqueId;
  ulong count = 0;
  for (TEditorIdMap::const_iterator it = mRange.first; !Same(it, mRange.second); ++it) {
    ++count;
  }
  return count + single;
}

CEntityComponentsHelper::CEntityComponentsHelper()
: mEntityId(uint(-1)), mLoops(0), mLoop(0), mIndex(0), mHadComponent(false) {}

void CEntityComponentsHelper::PrepareForEntity(const CEntityGOC& entity, ulong loops) {
  mEntityId = entity.GetUniqueId();
  mLoops = loops;
  mLoop = 0;
  mIndex = 0;
}

void CEntityComponentsHelper::Clear() { *this = CEntityComponentsHelper(); }

bool CEntityComponentsHelper::HasComponent() const { return mLoop < mLoops; }

bool CEntityComponentsHelper::HadComponent() const { return mHadComponent; }

const TUniqueId& CEntityComponentsHelper::GetNext(const CStateManagerObject& objects) const {
  if (const CGameObjectComponent* component = objects.GetComponentById(mEntityId)) {
    if (const CEntityGOC* entity = component->EntityGOC()) {
      if (mIndex < ulong(entity->GetComponentIds().size())) {
        return entity->GetComponentIds()[mIndex];
      }
    }
  }
  return kInvalidUniqueId;
}

ulong CEntityComponentsHelper::GetLoop() const { return mLoop; }

ulong CEntityComponentsHelper::GetPreviousLoop() const {
  if (mLoop == 0) {
    return 0;
  }
  return mIndex == 0 ? mLoop - 1 : mLoop;
}

void CEntityComponentsHelper::Advance(const CStateManagerObject& objects) {
  mHadComponent = HasComponent();
  if (const CGameObjectComponent* component = objects.GetComponentById(mEntityId)) {
    if (const CEntityGOC* entity = component->EntityGOC()) {
      if (mIndex < ulong(entity->GetComponentIds().size())) {
        ++mIndex;
        return;
      }
    }
  }
  ++mLoop;
  mIndex = 0;
}

namespace NGOCIter {

CLinkedObjectRange::CLinkedObjectRange(const CGameObjectComponent& component, const CStateManagerObject& objects,
                                       NScriptMsg::EScriptLink link, const CValidConnectionPredicate* predicate)
: mLinks(&component.GetLinks()), mComponent(&component), mObjects(&objects), mLink(link), mPredicate(predicate) {}

void CLinkedObjectRange::next_item(TLinkIterator& it, TLinkIterator end, TState& state) {
  while (it != end) {
    if (it->mLink == mLink) {
      if (!state.mIds.valid()) {
        state.mIds = mObjects->GetUniqueIdListForConnection(it->mTarget);
      }
      while (state.mIds->HasNext()) {
        state.mValue = state.mIds->GetNext();
        if (allow_communication_by_editor_id(*mObjects, *mComponent->EntityGOC(), state.mValue) &&
            (mPredicate == nullptr || mPredicate->IsValid(*mObjects, state.mValue))) {
          return;
        }
      }
      state.mIds.clear();
    }
    ++it;
  }
}

CLinkedRepresentativeObjectRange::CLinkedRepresentativeObjectRange(const CGameObjectComponent& component,
                                                                   const CStateManager& mgr,
                                                                   NScriptMsg::EScriptLink link,
                                                                   const CValidConnectionPredicate* predicate)
: mMgr(&mgr), mRange(component, mgr.GetObjectManager(), link, predicate) {}

void CLinkedRepresentativeObjectRange::next_item(TLinkIterator& it, TLinkIterator end,
                                                 TState& state) {
  mRange.next_item(it, end, state);
  while (it != end) {
    if (const CEntityGOC* entity = NGOCUtils::GetRepresentativeEntity(state.mValue, *mMgr)) {
      state.mValue = entity->GetUniqueId();
      return;
    }
    mRange.next_item(it, end, state);
  }
}

CConnectedObjectRange::CConnectedObjectRange(const CGameObjectComponent& component,
                                             const CStateManagerObject& objects, NScriptMsg::EScriptEvent event,
                                             NScriptMsg::EScriptAction action,
                                             const CValidConnectionPredicate* predicate)
: mConnections(&component.GetConnections())
, mComponent(&component)
, mObjects(&objects)
, mEvent(event)
, mAction(action)
, mPredicate(predicate) {}

void CConnectedObjectRange::next_item(TConnectionIterator& it, TConnectionIterator end, TState& state) {
  while (it != end) {
    if (it->mEvent == mEvent && (it->mAction == NScriptMsg::skNoAction || it->mAction == mAction)) {
      if (!state.mIds.valid()) {
        state.mIds = mObjects->GetUniqueIdListForConnection(it->mTarget);
      }
      while (state.mIds->HasNext()) {
        state.mValue = state.mIds->GetNext();
        if (allow_communication_by_editor_id(*mObjects, *mComponent->EntityGOC(), state.mValue) &&
            (mPredicate == nullptr || mPredicate->IsValid(*mObjects, state.mValue))) {
          return;
        }
      }
      state.mIds.clear();
    }
    ++it;
  }
}

CLinkedComponentRange::CLinkedComponentRange(const CGameObjectComponent& component,
                                             const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
                                             EComponentInterfaceType type, const CValidConnectionPredicate* predicate)
: CLinkedObjectRange(component, objects, link, nullptr), mType(type), mComponentPredicate(predicate) {}

void CLinkedComponentRange::next_item(TLinkIterator& it, TLinkIterator end, TState& state) {
  if (!state.mComponents.valid()) {
    state.mComponents = CEntityComponentsHelper();
  }
  next_item_internal(it, end, state);
  while (it != end) {
    if (const CGameObjectComponent* component = mObjects->GetComponentById(state.mValue)) {
      if (component->GetInterfaceType() == mType) {
        if (mComponentPredicate == nullptr || mComponentPredicate->IsValid(*mObjects, state.mValue)) {
          return;
        }
      } else if (const CEntityGOC* entity = CEntityGOC::CastToConstPtr(component)) {
        state.mComponents->PrepareForEntity(*entity, 1);
      }
    }
    next_item_internal(it, end, state);
  }
}

void CLinkedComponentRange::next_item_internal(TLinkIterator& it, TLinkIterator end,
                                               TState& state) {
  if (state.mComponents->HasComponent()) {
    state.mValue = state.mComponents->GetNext(*mObjects);
    state.mComponents->Advance(*mObjects);
  } else {
    CLinkedObjectRange::next_item(it, end, state);
  }
}

CLinkedComponentsPrioritizedRange::CLinkedComponentsPrioritizedRange(
    const CGameObjectComponent& component, const CStateManagerObject& objects, NScriptMsg::EScriptLink link,
    const rstl::vector< EComponentInterfaceType >& types)
: CLinkedObjectRange(component, objects, link, nullptr), mTypes(&types) {}

void CLinkedComponentsPrioritizedRange::next_item(TLinkIterator& it, TLinkIterator end,
                                                  TState& state) {
  if (!state.mComponents.valid()) {
    state.mComponents = CEntityComponentsHelper();
  }
  next_item_internal(it, end, state);
  while (it != end) {
    if (const CGameObjectComponent* component = mObjects->GetComponentById(state.mValue)) {
      if (state.mComponents->HadComponent()) {
        const ulong loop = state.mComponents->GetPreviousLoop();
        if (!state.mComponents->HasComponent()) {
          state.mComponents->Clear();
        }
        if ((*mTypes)[loop] == component->GetInterfaceType()) {
          return;
        }
      } else {
        for (rstl::vector< EComponentInterfaceType >::const_iterator type = mTypes->begin(); type != mTypes->end();
             ++type) {
          if (*type == component->GetInterfaceType()) {
            return;
          }
        }
      }
      if (const CEntityGOC* entity = CEntityGOC::CastToConstPtr(component)) {
        state.mComponents->PrepareForEntity(*entity, ulong(mTypes->size()));
      }
    }
    next_item_internal(it, end, state);
  }
}

void CLinkedComponentsPrioritizedRange::next_item_internal(TLinkIterator& it,
                                                           TLinkIterator end, TState& state) {
  if (state.mComponents->HasComponent()) {
    state.mValue = state.mComponents->GetNext(*mObjects);
    state.mComponents->Advance(*mObjects);
  } else {
    CLinkedObjectRange::next_item(it, end, state);
  }
}

} // namespace NGOCIter
