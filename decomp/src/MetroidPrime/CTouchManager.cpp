#include "MetroidPrime/CTouchManager.hpp"

#include "Kyoto/CLooseDataObject.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CSpecialCaseTouchVisitor.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"

static const EComponentInterfaceType kTouchable = EComponentInterfaceType(0x3f069be4);

static inline ITouchableGOC* AsTouchable(CGameObjectComponent* component) {
  return component != nullptr && component->GetInterfaceType() == kTouchable ? static_cast< ITouchableGOC* >(component)
                                                                             : nullptr;
}

static inline bool IsTested(const TTestedTouchables& tested, const TUniqueId& id) { return tested.test(id.Value()); }

namespace {

// Collects what one object may touch.
class CTouchableCollector : public IGameObjectComponentVisitorNc {
public:
  inline CTouchableCollector(const TTestedTouchables& tested, const ITouchableGOC& touchable,
                             const CStateManagerObject& objects)
  : mTested(tested), mTouchable(touchable), mNearList(objects) {}

  void Visit(CStateManager& mgr, CGameObjectComponent& component) override {
    const ITouchableGOC* const other =
        component.GetInterfaceType() == kTouchable ? static_cast< const ITouchableGOC* >(&component) : nullptr;
    if (other->IsReallyActive() && mTouchable.IsTouchable(mgr, *other) &&
        !IsTested(mTested, mTouchable.GetUniqueId())) {
      mNearList.Add(other->GetUniqueId());
    }
  }

  inline const NTouchableUtils::CGameNearList& GetNearList() const { return mNearList; }

private:
  const TTestedTouchables& mTested;
  const ITouchableGOC& mTouchable;
  NTouchableUtils::CGameNearList mNearList;
};

} // namespace

// Each of two that overlap is told, unless it doesn't want to be or has been tested already.
static void DoTouches(CStateManager& mgr, ITouchableGOC& touchable, const NTouchableUtils::CGameNearList& nearList,
                      TTestedPairs& pairs, const TTestedTouchables& tested) {
  const TUniqueId id = touchable.GetUniqueId();
  typedef rstl::reserved_vector< TUniqueId, 128 > TIds;
  for (TIds::const_iterator it = nearList.GetIds().begin(); it != nearList.GetIds().end(); ++it) {
    ITouchableGOC* const other = AsTouchable(mgr.ObjectManager().ComponentById(*it));
    if (other == nullptr) {
      continue;
    }
    const TUniqueId otherId = other->GetUniqueId();
    const rstl::pair< TUniqueId, TUniqueId > pair(rstl::min_val(id, otherId), rstl::max_val(id, otherId));
    if (pairs.find(pair) != pairs.end()) {
      continue;
    }
    const bool tellOther = other->IsTouchable(mgr, touchable) && !IsTested(tested, other->GetUniqueId());
    const bool tell = touchable.IsTouchable(mgr, *other) && !IsTested(tested, touchable.GetUniqueId());
    if ((tellOther || tell) && NTouchableUtils::DoBoundsOverlap(mgr, touchable, *other)) {
      if (tellOther) {
        other->Touch(mgr, touchable);
      }
      if (tell) {
        touchable.Touch(mgr, *other);
      }
    }
    pairs.insert(pair);
  }
}

CSpecialCaseTouchVisitor::CSpecialCaseTouchVisitor(TTestedTouchables& tested, TTestedPairs& pairs)
: mTested(tested), mPairs(pairs) {}

void CSpecialCaseTouchVisitor::DoTouchTests(CStateManager& mgr, TUniqueId id) {
  ITouchableGOC* const touchable = AsTouchable(mgr.ObjectManager().ComponentById(id));
  if (touchable != nullptr && !IsTested(mTested, touchable->GetEntityUniqueId())) {
    CTouchableCollector collector(mTested, *touchable, mgr.ObjectManager());
    for (rstl::vector< TUniqueId >::const_iterator it = mCandidates.begin(); it != mCandidates.end(); ++it) {
      CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(*it);
      if (component != nullptr && component->EntityGOC() != nullptr) {
        component->EntityGOC()->VisitComponentsByInterfaceType(mgr, kTouchable, collector);
      }
    }
    DoTouches(mgr, *touchable, collector.GetNearList(), mPairs, mTested);
    mTested.set(touchable->GetUniqueId().Value());
  }
  mCandidates.clear();
}

static inline rstl::optional_object< TToken< CLooseDataObject > > GetFile(const char* name) {
  const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName(name);
  if (tag == nullptr || tag->GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  return TToken< CLooseDataObject >(gpResourceStore->GetObj(*tag));
}

CTouchManager::CTouchManager() {
  rstl::optional_object< TToken< CLooseDataObject > > file = GetFile("TouchLooseData");
  if (file.valid()) {
    file->Lock();
    const rstl::auto_ptr< CInputStream > in = file->GetT()->GetInputStream();
    CScriptLoadContext context(nullptr, nullptr);
    SLdrTouchLooseData::Load(mData, *in, context);
    mTouchedByTags = mData.x0_;
  }
}

void CTouchManager::UpdateSortedLists(CStateManager& mgr) {
  mTouchedByTags.Clear();
  const TGameObjectSmallLists& areas = mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_Touchables);
  for (TGameObjectSmallLists::const_iterator area = areas.begin(); area != areas.end(); ++area) {
    const TTouchableList& touchables = static_cast< const TTouchableList& >(**area);
    for (ITouchableGOC* it = touchables.GetObjects().first(); it != nullptr; it = it->mLinkTouchableObject.mNext) {
      UpdateGameObjectInSortedList(mgr, it);
      mTouchedByTags.TryToOverrideData(it->GetTouchedByTagsOnOther(), true);
    }
  }
  SortedLists().IncrementRoundRobinUniqueId();
}

void CTouchManager::UpdateGameObjectInSortedList(CStateManager& mgr, ITouchableGOC* touchable) {
  const CAABox bounds = touchable->GetTouchBounds(mgr);
  if (SortedLists().ActorInLists(touchable)) {
    SortedLists().Move(touchable, bounds);
  } else {
    SortedLists().Insert(touchable, bounds);
  }
}

void CTouchManager::DoTouchLogic(CStateManager& mgr) {
  TTestedTouchables tested;
  mTestedPairs.clear();
  TGameObjectIterator< TTouchableList > it(mgr.ObjectManager().GameObjectSmallList(NGameObjectList::kSL_Touchables));
  while (ITouchableGOC* const touchable = it.Next()) {
    if (!touchable->GetSelfTouchTags().AnyMatchingSetBits(mTouchedByTags) && !touchable->IsAlwaysToucher()) {
      continue;
    }
    NTouchableUtils::CGameNearList nearList(mgr.ObjectManager());
    const CAABox bounds = touchable->GetTouchBounds(mgr);
    mSortedLists.BuildNearListForTouch(nearList, *touchable, bounds);
    // Not those of its own entity, nor those that have been tested against this one.
    const TUniqueId& entityId = touchable->GetEntityUniqueId();
    if (!nearList.GetIds().empty()) {
      const TUniqueId entity = entityId;
      for (rstl::reserved_vector< TUniqueId, 128 >::iterator near = nearList.Ids().begin();
           near != nearList.Ids().end();) {
        const ITouchableGOC* const other = AsTouchable(mgr.ObjectManager().ComponentById(*near));
        if (other != nullptr && (other->GetEntityUniqueId() == entity || IsTested(tested, other->GetUniqueId()))) {
          nearList.Remove(near);
        } else {
          ++near;
        }
      }
    }
    DoTouches(mgr, *touchable, nearList, mTestedPairs, tested);
    tested.set(touchable->GetUniqueId().Value());
  }
  CSpecialCaseTouchVisitor visitor(tested, mTestedPairs);
  mgr.AreaManager()->ForEachArea_SpecialCaseTouch(mgr, visitor);
}

void CTouchManager::RemoveFromSortedList(CGameObjectComponent& component) { SortedLists().Remove(component); }
