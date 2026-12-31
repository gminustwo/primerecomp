#include "MetroidPrime/Components/CNavigationAreaLinkGOC.hpp"

#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNavigationAreaLink.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSource = {0xb43e29eb};
static const NScriptMsg::EScriptLink skTarget = {0x24d01aa9};
static const SPathFindObstructionEntityIdSet skNoEntities;

COMPONENT_CASTS_SOURCE(CNavigationAreaLinkGOC, 0x676a5ac4)

COMPONENT_TYPE_SOURCE(CNavigationAreaLinkGOC, 0x676a5ac4)

COMPONENT_INTERFACE_SOURCE(CNavigationAreaLinkGOC, 0x676a5ac4)

void CNavigationAreaLinkGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xb20bfb90:
    OnAction_ClearObstructed(mgr, msg);
    break;
  case 0xceab111b:
    OnAction_ForceSetupLinks(mgr, msg);
    break;
  case 0xdd0c5f50:
    OnAction_SetObstructed(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CNavigationAreaLinkGOC)
COMPONENT_SIZE(CNavigationAreaLinkGOC)

CNavigationAreaLinkGOC::CNavigationAreaLinkGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mStateManager(nullptr)
, mBeforeThinkSlot(*this, &CNavigationAreaLinkGOC::BeforeThink)
, mSourceId(kInvalidUniqueId)
, mTargetId(kInvalidUniqueId)
, mLinkedSourceArea(-1)
, mSourceArea(-1)
, mLinkedTargetArea(-1)
, mTargetArea(-1)
, mSourceRegion(-1)
, mTargetRegion(-1)
, mLinkId(-1)
, mReturnLinkId(-1)
, mName(Properties< SLdrNavigationAreaLink >().x14_ == CStringCRC32::Empty()
            ? CStringCRC32(uint(ushort(info.mUniqueId.Value())))
            : Properties< SLdrNavigationAreaLink >().x14_)
, mObstructed(Properties< SLdrNavigationAreaLink >().x30_ && Properties< SLdrNavigationAreaLink >().x31_)
, mLinked(false) {}

CNavigationAreaLinkGOC::~CNavigationAreaLinkGOC() {}

void CNavigationAreaLinkGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mStateManager = &mgr;
}

void CNavigationAreaLinkGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(IsReallyActive());
  mAreaUnloadSlot = mgr.AreaManager()->ConnectPathFindAreaUnloaded(
      TFunctorR< void, CStateManager&, const CPFArea& >(this, &CNavigationAreaLinkGOC::OnPathFindAreaUnload));
}

void CNavigationAreaLinkGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const uint flags = NPathFind::build_region_flags(Properties< SLdrNavigationAreaLink >().mPathFindRegionFlags);
  mSearch.reset(NEW CPathFindSearch(mgr.AreaManager()->PathFindAreaManager(), GetEntityUniqueId(), flags,
                                    TPathFindObstructions(), TPathFindObstructions(), 1.f, 1.f, 2.f, 2.f, 8.f, 0.5f,
                                    3.5f, -3.5f, 5.f, 5.f, 100.f, 10.f, 1, EPathFindBuilderType(0), 0,
                                    CPFRegion::kRP_Unknown0, 0.f, CPFArea::ENearGroundCheckFilter(0), 0.f));
  mSourceId = FindLinkedObject(mgr.ObjectManager(), skSource);
  mTargetId = FindLinkedObject(mgr.ObjectManager(), skTarget);
}

void CNavigationAreaLinkGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  mTriedInFrame.clear();
  if (!IsReallyActive()) {
    RemovePathFindAreaLinks(mgr);
    ForgetAreas();
  }
  mBeforeThinkSlot.SetActive(IsReallyActive());
}

void CNavigationAreaLinkGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  mBeforeThinkSlot.Disconnect();
  mObstructed = false;
  RemovePathFindAreaLinks(mgr);
  ForgetAreas();
  mAreaUnloadSlot.reset();
}

inline void CNavigationAreaLinkGOC::SetLinksObstructed(CStateManager& mgr, bool setUp) {
  CPFArea* const source = mgr.AreaManager()->PathFindAreaManager().AreaById(mSourceArea);
  CPFArea* const target = mgr.AreaManager()->PathFindAreaManager().AreaById(mTargetArea);
  if (source != nullptr && target != nullptr) {
    CPFAreaLink* const link = const_cast< CPFAreaLink* >(source->GetAreaLinkById(mLinkId));
    if (link != nullptr) {
      link->SetX42(mObstructed);
    }
    CPFAreaLink* const returnLink = const_cast< CPFAreaLink* >(target->GetAreaLinkById(mReturnLinkId));
    if (returnLink != nullptr) {
      returnLink->SetX42(mObstructed);
    }
    if (returnLink != nullptr && link != nullptr && !setUp) {
      return;
    }
  }
  SetupPathFindAreaLinks(mgr);
}

void CNavigationAreaLinkGOC::OnAction_SetObstructed(CStateManager& mgr, const CScriptMsg&) {
  if (!IsReallyActive() || !Properties< SLdrNavigationAreaLink >().x30_) {
    return;
  }
  const bool known = AreAreasKnown();
  if (!known) {
    TryToFindAreaIds(mgr);
  }
  if (!mObstructed) {
    mObstructed = true;
    SetLinksObstructed(mgr, !known);
  }
}

void CNavigationAreaLinkGOC::OnAction_ClearObstructed(CStateManager& mgr, const CScriptMsg&) {
  if (!IsReallyActive()) {
    return;
  }
  const bool known = AreAreasKnown();
  if (known && !mObstructed) {
    return;
  }
  mObstructed = false;
  if (!known) {
    TryToFindAreaIds(mgr);
  }
  SetLinksObstructed(mgr, !known);
}

void CNavigationAreaLinkGOC::OnAction_ForceSetupLinks(CStateManager&, const CScriptMsg&) {
  RemovePathFindAreaLinks(*mStateManager);
  ForgetAreas();
  mTriedInFrame.clear();
}

void CNavigationAreaLinkGOC::OnPathFindAreaUnload(CStateManager& mgr, const CPFArea& area) {
  RemovePathFindAreaLinks(mgr, area);
}

inline void CNavigationAreaLinkGOC::OnDynamicRegionChange(const CPFArea& area, const CPFRegion& region) {
  if (IsReallyActive() &&
      ((mLinkedSourceArea == area.GetIndex() && mSourceRegion == region.GetDynamicData()->mStaticRegion) ||
       (mLinkedTargetArea == area.GetIndex() && mTargetRegion == region.GetDynamicData()->mStaticRegion))) {
    RemovePathFindAreaLinks(*mStateManager);
    ForgetAreas();
    mTriedInFrame.clear();
  }
}

void CNavigationAreaLinkGOC::OnPathFindDynamicRegionAdded(const CPFArea& area, const CPFRegion& region) {
  OnDynamicRegionChange(area, region);
}

void CNavigationAreaLinkGOC::OnPathFindDynamicRegionRemoved(const CPFArea& area, const CPFRegion& region) {
  OnDynamicRegionChange(area, region);
}

void CNavigationAreaLinkGOC::RemovePathFindAreaLinks(CStateManager& mgr) {
  if (mLinked) {
    CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
    if (CPFArea* const source = areas.AreaById(mSourceArea)) {
      source->RemoveAreaLink(mLinkId);
    }
    if (Properties< SLdrNavigationAreaLink >().x32_) {
      if (CPFArea* const target = areas.AreaById(mTargetArea)) {
        target->RemoveAreaLink(mReturnLinkId);
      }
    }
    mLinked = false;
  }
}

void CNavigationAreaLinkGOC::RemovePathFindAreaLinks(CStateManager& mgr, const CPFArea& area) {
  CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
  if (area.GetIndex() == mSourceArea) {
    mSourceArea = -1;
    mSourceRegionAddedSlot.reset();
    mSourceRegionRemovedSlot.reset();
  } else if (area.GetIndex() == mTargetArea) {
    mTargetArea = -1;
    mTargetRegionAddedSlot.reset();
    mTargetRegionRemovedSlot.reset();
  } else {
    return;
  }
  if (!mLinked) {
    return;
  }
  CPFArea* const source = areas.AreaById(mSourceArea);
  CPFArea* const target = areas.AreaById(mTargetArea);
  bool removed = false;
  if (source != nullptr) {
    source->RemoveAreaLink(mLinkId);
    removed = true;
  }
  if (target != nullptr && Properties< SLdrNavigationAreaLink >().x32_) {
    target->RemoveAreaLink(mReturnLinkId);
    removed = true;
  }
  if (removed) {
    mLinked = false;
    mSourceRegion = -1;
    mTargetRegion = -1;
  }
}

int CNavigationAreaLinkGOC::GetPathFindAreaIdAtWaypoint(CStateManager& mgr, TUniqueId waypoint) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(waypoint);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    const CVector3f point = component->EntityGOC()->Placement().mTranslation;
    if (const CPFArea* const area = mSearch->CPFAreaFromPointWR(point, CPathFindSearch::AreaSearchMode(0))) {
      return area->GetIndex();
    }
  }
  return -1;
}

void CNavigationAreaLinkGOC::TryToFindAreaIds(CStateManager& mgr) {
  if (mSourceArea == -1) {
    mSourceArea = GetPathFindAreaIdAtWaypoint(mgr, mSourceId);
  }
  if (mTargetArea == -1) {
    mTargetArea = GetPathFindAreaIdAtWaypoint(mgr, mTargetId);
  }
}

// The lowest one below the point, null without one.
static inline const CPFRegion* RegionBelow(CPFArea::TRegions& regions, const CVector3f& point) {
  const CPFRegion* nearest = nullptr;
  float height = __FLT_MAX__;
  for (int i = 0; i < regions.size(); ++i) {
    const float regionHeight = regions[i]->PointHeight(point);
    if (regionHeight >= 0.f && regionHeight < height) {
      nearest = regions[i];
      height = regionHeight;
    }
  }
  return nearest;
}

static inline int GetWholeRegionIndex(const CPFRegion& region) {
  return region.IsLeaf() ? region.GetStaticIndex() : region.GetIndex();
}

static inline const CEntityGOC* GetEntityOf(const CStateManagerObject& objects, TUniqueId id) {
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

void CNavigationAreaLinkGOC::SetupPathFindAreaLinks(CStateManager& mgr) {
  if (mObstructed || mLinked) {
    return;
  }
  const CEntityGOC* const source = GetEntityOf(mgr.GetObjectManager(), mSourceId);
  const CEntityGOC* const target = GetEntityOf(mgr.GetObjectManager(), mTargetId);
  if (source == nullptr || target == nullptr) {
    return;
  }
  CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
  CPFArea* const sourceArea = areas.AreaById(mSourceArea);
  CPFArea* const targetArea = areas.AreaById(mTargetArea);
  if (sourceArea == targetArea || sourceArea == nullptr || targetArea == nullptr) {
    return;
  }
  const uint flags = NPathFind::build_region_flags(Properties< SLdrNavigationAreaLink >().mPathFindRegionFlags);
  const CVector3f up = CVector3f(0.f, 0.5f, 0.f) * Properties< SLdrNavigationAreaLink >().x1c_;
  CVector3f sourcePoint = source->Placement().mTranslation + up;
  CVector3f targetPoint = target->Placement().mTranslation + up;
  const bool flies = (flags & 2) != 0; // a guess

  CPFArea::TRegions regions;
  CVector3f sourceGround = sourceArea->TransformToAR(sourcePoint);
  sourceArea->FindRegionsAR(regions, sourceGround, flags, 0xffff, flies, TPathFindObstructions(0xff), skNoEntities,
                            CPFArea::ENearGroundCheckFilter(0), CPFArea::EDynamicRegionBehavior(1));
  const CPFRegion* const sourceRegion = RegionBelow(regions, sourceGround);
  CVector3f targetGround = targetArea->TransformToAR(targetPoint);
  regions.clear();
  targetArea->FindRegionsAR(regions, targetGround, flags, 0xffff, flies, TPathFindObstructions(0xff), skNoEntities,
                            CPFArea::ENearGroundCheckFilter(0), CPFArea::EDynamicRegionBehavior(1));
  const CPFRegion* const targetRegion = RegionBelow(regions, targetGround);
  if (sourceRegion == nullptr || targetRegion == nullptr) {
    return;
  }

  sourceRegion->DropToGround(sourceGround);
  targetRegion->DropToGround(targetGround);
  sourcePoint = sourceArea->TransformToWR(sourceGround);
  targetPoint = targetArea->TransformToWR(targetGround);
  if (mLinkId == -1 || mSourceArea != mLinkedSourceArea) {
    mLinkId = areas.AllocateAreaLinkId();
  }
  mSourceRegion = GetWholeRegionIndex(*sourceRegion);
  mTargetRegion = GetWholeRegionIndex(*targetRegion);
  const bool isLongJump = (flags & 0x100) != 0;
  {
    const SLdrNavigationAreaLink& data = Properties< SLdrNavigationAreaLink >();
    sourceArea->AddAreaLink(CPFAreaLink(
        mLinkId, mName, sourceArea->GetIndex(), targetArea->GetIndex(), sourceArea->TransformToAR(sourcePoint),
        targetArea->TransformToAR(targetPoint), sourceRegion->GetIndex(), targetRegion->GetIndex(), data.x18_,
        data.x1c_, data.x20_, data.x2c_, data.x33_, isLongJump, mObstructed, data.x34_));
  }
  typedef TFunctorR< void, const CPFArea&, const CPFRegion& > TRegionFunctor;
  mSourceRegionAddedSlot = sourceArea->ConnectDynamicRegionAdded(
      TRegionFunctor(this, &CNavigationAreaLinkGOC::OnPathFindDynamicRegionAdded));
  mSourceRegionRemovedSlot = sourceArea->ConnectDynamicRegionRemoved(
      TRegionFunctor(this, &CNavigationAreaLinkGOC::OnPathFindDynamicRegionRemoved));
  mTargetRegionAddedSlot = targetArea->ConnectDynamicRegionAdded(
      TRegionFunctor(this, &CNavigationAreaLinkGOC::OnPathFindDynamicRegionAdded));
  mTargetRegionRemovedSlot = targetArea->ConnectDynamicRegionRemoved(
      TRegionFunctor(this, &CNavigationAreaLinkGOC::OnPathFindDynamicRegionRemoved));
  if (Properties< SLdrNavigationAreaLink >().x32_) {
    if (mReturnLinkId == -1 || mTargetArea != mLinkedTargetArea) {
      mReturnLinkId = areas.AllocateAreaLinkId();
    }
    const SLdrNavigationAreaLink& data = Properties< SLdrNavigationAreaLink >();
    targetArea->AddAreaLink(CPFAreaLink(
        mReturnLinkId, mName, targetArea->GetIndex(), sourceArea->GetIndex(), targetArea->TransformToAR(targetPoint),
        sourceArea->TransformToAR(sourcePoint), targetRegion->GetIndex(), sourceRegion->GetIndex(), data.x18_,
        data.x1c_, data.x20_, data.x2c_, data.x33_, isLongJump, mObstructed, data.x34_));
  }
  mLinkedSourceArea = mSourceArea;
  mLinkedTargetArea = mTargetArea;
  mLinked = true;
}

inline bool CNavigationAreaLinkGOC::HasMoved(const CEntityGOC& entity, const CPFArea* area,
                                             const rstl::optional_object< CVector3f >& lastAR,
                                             const rstl::optional_object< CVector3f >& lastWR) const {
  CVector3f moved;
  if (area != nullptr && lastAR.valid()) {
    moved = area->TransformToAR(entity.Placement().mTranslation) - *lastAR;
  } else if (lastWR.valid()) {
    moved = entity.Placement().mTranslation - *lastWR;
  } else {
    return false;
  }
  const float limit = Properties< SLdrNavigationAreaLink >().x24_;
  return moved.MagSquared() > limit * limit;
}

void CNavigationAreaLinkGOC::BeforeThink(CStateManager& mgr, float) {
  if (!IsReallyActive()) {
    return;
  }
  const bool known = AreAreasKnown();
  const bool tried = mTriedInFrame.valid() && mgr.AreaManager()->GetLastAreaLoadedFrame() == *mTriedInFrame;
  const CEntityGOC* const source = GetEntityOf(mgr.GetObjectManager(), mSourceId);
  const CEntityGOC* const target = GetEntityOf(mgr.GetObjectManager(), mTargetId);
  CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
  bool moved = source != nullptr && HasMoved(*source, areas.GetAreaById(mLinkedSourceArea), mSourcePointAR, mSourcePointWR);
  if (target != nullptr && !moved) {
    moved = HasMoved(*target, areas.GetAreaById(mLinkedTargetArea), mTargetPointAR, mTargetPointWR);
  }
  if (moved || (!known && !tried)) {
    if (moved) {
      RemovePathFindAreaLinks(mgr);
      ForgetAreas();
    }
    TryToFindAreaIds(mgr);
    SetupPathFindAreaLinks(mgr);
    mTriedInFrame = mgr.AreaManager()->GetLastAreaLoadedFrame();
    if (const CPFArea* const area = areas.GetAreaById(mLinkedSourceArea)) {
      mSourcePointAR = area->TransformToAR(source->Placement().mTranslation);
    }
    if (const CPFArea* const area = areas.GetAreaById(mLinkedTargetArea)) {
      mTargetPointAR = area->TransformToAR(target->Placement().mTranslation);
    }
    mSourcePointWR = source->Placement().mTranslation; // sic: they may be null
    mTargetPointWR = target->Placement().mTranslation;
  }
  if (mSourceArea == -1 || target == nullptr || source == nullptr || mTargetArea == -1) {
    return;
  }
  CPFArea* const sourceArea = mgr.AreaManager()->PathFindAreaManager().AreaById(mSourceArea);
  CPFArea* const targetArea = mgr.AreaManager()->PathFindAreaManager().AreaById(mTargetArea);
  if (sourceArea == nullptr || targetArea == nullptr) {
    return;
  }
  CPFAreaLink* const link = const_cast< CPFAreaLink* >(sourceArea->GetAreaLinkById(mLinkId));
  CPFAreaLink* const returnLink = const_cast< CPFAreaLink* >(targetArea->GetAreaLinkById(mReturnLinkId));
  CVector3f from, to;
  if (link != nullptr) {
    from = link->GetSourcePointWR(areas);
    to = link->GetTargetPointWR(areas);
  } else {
    from = source->Placement().mTranslation;
    to = target->Placement().mTranslation;
  }
  const float limit = Properties< SLdrNavigationAreaLink >().x28_ + __FLT_EPSILON__;
  const bool isTooLong = (to - from).MagSquared() > limit * limit;
  if (link != nullptr) {
    link->SetX42(isTooLong || mObstructed);
  }
  if (returnLink != nullptr) {
    returnLink->SetX42(isTooLong || mObstructed);
  }
}
