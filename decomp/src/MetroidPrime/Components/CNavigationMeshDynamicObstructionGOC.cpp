#include "MetroidPrime/Components/CNavigationMeshDynamicObstructionGOC.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNavigationMeshDynamicObstruction.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"

// The names are guesses.
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);
static const ETypedefInterfaceType skOBBox = ETypedefInterfaceType(0xcef3fcf1);
static const NScriptMsg::EScriptLink skOwner = {0x44e09898};
static const SPathFindObstructionEntityIdSet skNoEntities;
static const float skSamePlace = 0.01f;

COMPONENT_CASTS_SOURCE(CNavigationMeshDynamicObstructionGOC, 0x3536e079)

COMPONENT_TYPE_SOURCE(CNavigationMeshDynamicObstructionGOC, 0x3536e079)

COMPONENT_INTERFACE_SOURCE(CNavigationMeshDynamicObstructionGOC, 0x3536e079)

void CNavigationMeshDynamicObstructionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6adee9e5:
    OnAction_SetObstructed(mgr, msg);
    break;
  case 0x6e89267b:
    OnAction_ClearObstructed(mgr, msg);
    break;
  case 0x94502538:
    OnAction_SetNewRegionOwnerEntity(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CNavigationMeshDynamicObstructionGOC)
COMPONENT_SIZE(CNavigationMeshDynamicObstructionGOC)

CNavigationMeshDynamicObstructionGOC::CNavigationMeshDynamicObstructionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkSlot(*this, &CNavigationMeshDynamicObstructionGOC::BeforeThink)
, mPhysicsId(kInvalidUniqueId)
, mPathFindArea(nullptr)
, mRegionFlags(
      NPathFind::build_region_flags(Properties< SLdrNavigationMeshDynamicObstruction >().mPathFindRegionFlags))
, mRevertedRegions(TRevertedAllocator(mRevertedMemory))
, mTimeAtRest(0.f)
, mOwnerId(kInvalidUniqueId)
, mObstructed(false)
, mShouldBeObstructed(Properties< SLdrNavigationMeshDynamicObstruction >().x48_) {
  const auto& shapes = Properties< SLdrNavigationMeshDynamicObstruction >().x8_;
  mShapes.reserve(ulong(long(shapes.size())));
  for (const auto& data : Properties< SLdrNavigationMeshDynamicObstruction >().x8_) {
    rstl::auto_ptr< IPrimitiveShapeData > made = IPrimitiveShapeData::BuildFromScriptData(data);
    mShapes.push_back(rstl::ncrc_ptr< IPrimitiveShapeData >(made.owns() ? made.release() : nullptr));
  }
}

inline bool CNavigationMeshDynamicObstructionGOC::IsTimeToSplit(CStateManager& mgr) {
  if (!mSplitRequest.valid() || mSplitRequest->IsExpired(mgr)) {
    mSplitRequest = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(EntityGOC()->GetUniqueId(), mgr,
                                                                            EAITaskType(3), 0.f, 0.1f);
  }
  return mSplitRequest.valid() && mSplitRequest->TryExecute(mgr);
}

void CNavigationMeshDynamicObstructionGOC::BeforeThink(CStateManager& mgr, float dt) {
  if (!IsReallyActive()) {
    mRevertedRegions.clear();
    return;
  }
  const CVector3f position = EntityGOC()->Placement().mTranslation;
  if (mLastPosition.valid()) {
    // What it stands on may carry it: that isn't a movement.
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mPhysicsId);
    if (component != nullptr && component->GetInterfaceType() == skPhysicsInterface) {
      if (const CPhysicsObject* const object = static_cast< IPhysicsGOC* >(component)->GetPhysicsObject(mgr)) {
        *mLastPosition += NPhysicsUtils::get_rider_controller_offset(*mgr.PhysicsWorld(), object->GetState());
      }
    }
  }
  if (mLastPosition.valid() && close_enough(position, *mLastPosition, skSamePlace)) {
    mTimeAtRest += dt;
  } else {
    mTimeAtRest = 0.f;
  }
  const auto& properties = Properties< SLdrNavigationMeshDynamicObstruction >();
  if (properties.x4a_) {
    mShouldBeObstructed = mTimeAtRest >= properties.x44_;
  }
  if (!mShouldBeObstructed) {
    if (mObstructed) {
      ClearObstructed(mgr);
    }
  } else if (!mObstructed) {
    TrySetObstructed(mgr);
  } else {
    if (mObstructedPosition.valid() && properties.x49_) {
      const float distanceSquared = (position - *mObstructedPosition).MagSquared();
      if (distanceSquared > properties.x40_ * properties.x40_ || (distanceSquared > 0.0001f && mTimeAtRest > 0.2f)) {
        if (IsTimeToSplit(mgr)) {
          ClearObstructed(mgr);
          SetObstructed(mgr);
        }
      }
    }
    if (mRevertedRegions.size() != 0) {
      for (const int region : mRevertedRegions) {
        SplitRegion(mgr, region);
      }
      mRevertedRegions.clear();
    }
  }
  mLastPosition = EntityGOC()->Placement().mTranslation;
}

CNavigationMeshDynamicObstructionGOC::~CNavigationMeshDynamicObstructionGOC() {}

void CNavigationMeshDynamicObstructionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mPhysicsId = EntityGOC()->GetFirstComponentByInterfaceType(mgr.ObjectManager(), skPhysicsInterface);
}

void CNavigationMeshDynamicObstructionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mAreaUnloadSlot = mgr.AreaManager()->ConnectPathFindAreaUnloaded(TFunctorR< void, CStateManager&, const CPFArea& >(
      this, &CNavigationMeshDynamicObstructionGOC::OnPathFindAreaUnload));
}

void CNavigationMeshDynamicObstructionGOC::OnPathFindAreaUnload(CStateManager& mgr, const CPFArea& area) {
  if (mPathFindArea != nullptr && mPathFindArea->GetIndex() == area.GetIndex()) {
    if (mObstructed) {
      ClearObstructed(mgr);
    }
    mContainedRegions.clear();
    mClippedRegions.clear();
    mRevertedRegions.clear();
    mRegionRevertedSlot.reset();
    mPathFindArea = nullptr;
  }
}

void CNavigationMeshDynamicObstructionGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const TUniqueId owner = FindLinkedObject(mgr.ObjectManager(), skOwner);
  if (owner != kInvalidUniqueId) {
    mOwnerId = owner;
  }
  if (IsReallyActive() && mShouldBeObstructed && !mObstructed) {
    TrySetObstructed(mgr);
  }
}

void CNavigationMeshDynamicObstructionGOC::TrySetObstructed(CStateManager& mgr) {
  if (IsTimeToSplit(mgr)) {
    SetObstructed(mgr);
  }
}

void CNavigationMeshDynamicObstructionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  if (!IsReallyActive()) {
    if (mObstructed) {
      ClearObstructed(mgr);
    }
    CancelSplitRegionRequest(mgr);
  } else if (mShouldBeObstructed && !mObstructed) {
    TrySetObstructed(mgr);
  }
}

void CNavigationMeshDynamicObstructionGOC::ClearObstructed(CStateManager& mgr) {
  if (mPathFindArea == nullptr || !mObstructed) {
    return;
  }
  for (const int index : mContainedRegions) {
    if (CPFRegion* const region = mPathFindArea->GetRegion(index)) {
      region->ModifyObstructionCount(
          *mPathFindArea,
          EPathFindObstructions(Properties< SLdrNavigationMeshDynamicObstruction >().mPathFindObstructionType), -1);
      if (region->GetObstructedBy() == GetObstructingEntityUniqueId()) {
        region->TransferObstructedByEntityId(GetObstructingEntityUniqueId(), kInvalidPFGameUniqueId);
      }
    }
  }
  for (const int index : mClippedRegions) {
    if (CPFRegion* const region = mPathFindArea->GetRegion(index)) {
      region->RevertToStaticRegion(*mPathFindArea);
    }
  }
  mObstructed = false;
  mRevertedRegions.clear();
  CancelSplitRegionRequest(mgr);
}

void CNavigationMeshDynamicObstructionGOC::CancelSplitRegionRequest(CStateManager& mgr) {
  if (mSplitRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mSplitRequest);
    mSplitRequest.clear();
  }
}

static inline NTouchableUtils::SShapeTransformData GetShapeTransform(const CEntityGOC& entity) {
  return NTouchableUtils::SShapeTransformData(entity.Placement().mTransform, entity.Placement().mScale,
                                              CVector3f(0.f, 0.f, 0.f));
}

static inline CPFArea* GetPathFindArea(CStateManager& mgr, const CEntityGOC& entity) {
  rstl::optional_object< TLockedToken< CPFArea > > area = entity.GetArea()->GetPathFindArea();
  if (!area.valid()) {
    const rstl::ncrc_ptr< CGameArea > current = mgr.AreaManager()->CurrentArea();
    if (current.get() != nullptr) {
      area = current->GetPathFindArea();
    }
  }
  return area.valid() ? TToken< CPFArea >(*area).GetT() : nullptr;
}

void CNavigationMeshDynamicObstructionGOC::FindRegions(CStateManager& mgr) {
  mContainedRegions.clear();
  mClippedRegions.clear();
  mRevertedRegions.clear();
  mRegionRevertedSlot.reset();
  const CAABox bounds =
      NTouchableUtils::CalculatePrimitiveShapesBoundingBox(mShapes, GetShapeTransform(*EntityGOC()));
  if (bounds.Invalid() || mShapes.size() < 1) {
    return;
  }
  const CPathFindSearch search(mgr.AreaManager()->PathFindAreaManager(), GetEntityUniqueId(), 0xffffffff,
                               TPathFindObstructions(), TPathFindObstructions(), 0.f, 0.f, 0.f, 2.f, 8.f, 0.5f, 3.5f,
                               -3.5f, 5.f, 5.f, 100.f, 10.f, 1, EPathFindBuilderType(0), 0, CPFRegion::kRP_Unknown0,
                               0.f, CPFArea::ENearGroundCheckFilter(0), 0.f);
  CPFArea* area = nullptr;
  if (mgr.AreaManager()->PathFindAreaManager().GetAreas().size() >= 2) {
    area = search.CPFAreaFromPointWR(EntityGOC()->Placement().mTranslation, CPathFindSearch::AreaSearchMode(1));
  }
  if (area == nullptr) {
    area = GetPathFindArea(mgr, *EntityGOC());
  }
  mPathFindArea = area;
  if (area == nullptr) {
    return;
  }

  mBoxes.clear();
  mBoxes.reserve(ulong(long(mShapes.size())));
  mBoxEdges.clear();
  mBoxEdges.reserve(ulong(long(mShapes.size())));
  CPFArea::TRegions regions;
  mPathFindArea->FindRegionsWR(regions, bounds, mRegionFlags, 0xffff, (mRegionFlags & 2) != 0,
                               TPathFindObstructions(0xff), skNoEntities, CPFArea::ENearGroundCheckFilter(0),
                               CPFArea::EDynamicRegionBehavior(0));
  for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : mShapes) {
    if (shape.get() == nullptr || shape->GetTypedefInterfaceType() != skOBBox) {
      continue;
    }
    const COBBox box = NTouchableUtils::TransformedCOBBoxFromOBBoxShapeData(
        static_cast< const COBBoxShapeData& >(*shape),
        NTouchableUtils::SShapeTransformData(mPathFindArea->GetTransform().GetQuickInverse() *
                                                 EntityGOC()->Placement().mTransform,
                                             EntityGOC()->Placement().mScale, CVector3f(0.f, 0.f, 0.f)));
    mBoxes.push_back(box);

    const CTransform4f& xf = box.GetTransform();
    const CVector3f& extents = box.GetSize();
    TBoxEdges edges;
    edges.push_back(CLineSeg(xf * CVector3f(-extents.GetX(), -extents.GetY(), -extents.GetZ()),
                             xf * CVector3f(extents.GetX(), -extents.GetY(), -extents.GetZ())));
    edges.push_back(CLineSeg(xf * CVector3f(extents.GetX(), -extents.GetY(), -extents.GetZ()),
                             xf * CVector3f(extents.GetX(), -extents.GetY(), extents.GetZ())));
    edges.push_back(CLineSeg(xf * CVector3f(extents.GetX(), -extents.GetY(), extents.GetZ()),
                             xf * CVector3f(-extents.GetX(), -extents.GetY(), extents.GetZ())));
    edges.push_back(CLineSeg(xf * CVector3f(-extents.GetX(), -extents.GetY(), extents.GetZ()),
                             xf * CVector3f(-extents.GetX(), -extents.GetY(), -extents.GetZ())));
    mBoxEdges.push_back(edges);

    for (const CPFRegion* const region : regions) {
      if (region->IsContainedBy(box)) {
        if (mContainedRegions.size() < 32) {
          mContainedRegions.push_back(region->GetIndex());
        }
      } else if (region->IsClippedBy(box, mBoxEdges.back()) && mClippedRegions.size() < 32) {
        mClippedRegions.push_back(region->GetIndex());
      }
    }
  }
  mRegionRevertedSlot = mPathFindArea->ConnectRegionRevertedToStatic(TFunctorR< void, const CPFArea&, const int >(
      this, &CNavigationMeshDynamicObstructionGOC::OnPathFindRegionRevertedToStatic));
}

void CNavigationMeshDynamicObstructionGOC::OnPathFindRegionRevertedToStatic(const CPFArea&, int region) {
  if (!mShouldBeObstructed) {
    return;
  }
  for (const int clipped : mClippedRegions) {
    if (clipped == region) {
      mRevertedRegions.insert(region);
      return;
    }
  }
}

void CNavigationMeshDynamicObstructionGOC::SetObstructed(CStateManager& mgr) {
  if (!mObstructedPosition.valid() ||
      !close_enough(*mObstructedPosition, EntityGOC()->Placement().mTranslation, skSamePlace) ||
      (mContainedRegions.size() == 0 && mClippedRegions.size() == 0)) {
    FindRegions(mgr);
  }
  if (mPathFindArea == nullptr) {
    return;
  }
  for (const int index : mContainedRegions) {
    if (CPFRegion* const region = mPathFindArea->GetRegion(index)) {
      region->ModifyObstructionCount(
          *mPathFindArea,
          EPathFindObstructions(Properties< SLdrNavigationMeshDynamicObstruction >().mPathFindObstructionType), 1);
      mObstructed = true;
      region->TransferObstructedByEntityId(kInvalidPFGameUniqueId, GetObstructingEntityUniqueId());
    }
  }
  for (const int index : mClippedRegions) {
    SplitRegion(mgr, index);
  }
  mObstructedPosition = EntityGOC()->Placement().mTranslation;
  mRevertedRegions.clear();
  mSplitRequest.clear();
}

TUniqueId CNavigationMeshDynamicObstructionGOC::GetObstructingEntityUniqueId() const {
  return mOwnerId != kInvalidUniqueId ? mOwnerId : GetEntityUniqueId();
}

void CNavigationMeshDynamicObstructionGOC::SplitRegion(CStateManager&, int index) {
  CPFRegion* const region = mPathFindArea->GetRegion(index);
  if (region == nullptr) {
    return;
  }
  for (int i = 0; i < mBoxes.size(); ++i) {
    mObstructed |= region->SplitForDynamicObstruction(
        *mPathFindArea, mBoxes[i], mBoxEdges[i],
        EPathFindObstructions(Properties< SLdrNavigationMeshDynamicObstruction >().mPathFindObstructionType),
        GetObstructingEntityUniqueId());
  }
}

bool CNavigationMeshDynamicObstructionGOC::IsPointInside(const CVector3f& point) const {
  const CAABox box(CVector3f(point.GetX() - 0.01f, point.GetY() - 0.01f, point.GetZ() - 0.01f),
                   CVector3f(point.GetX() + 0.01f, point.GetY() + 0.01f, point.GetZ() + 0.01f));
  for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : mShapes) {
    if (shape.get() != nullptr && NTouchableUtils::DoShapesOverlap(box, shape.get(), GetShapeTransform(*EntityGOC()))) {
      return true;
    }
  }
  return false;
}

void CNavigationMeshDynamicObstructionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  if (mObstructed) {
    ClearObstructed(mgr);
  }
  mAreaUnloadSlot.reset();
  mContainedRegions.clear();
  mClippedRegions.clear();
  mRevertedRegions.clear();
  mPathFindArea = nullptr;
  mRegionRevertedSlot.reset();
  mBeforeThinkSlot.Disconnect();
  CancelSplitRegionRequest(mgr);
}

void CNavigationMeshDynamicObstructionGOC::OnAction_SetObstructed(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    mShouldBeObstructed = true;
    if (!mObstructed) {
      TrySetObstructed(mgr);
    }
  }
}

void CNavigationMeshDynamicObstructionGOC::OnAction_ClearObstructed(CStateManager& mgr, const CScriptMsg&) {
  if (IsReallyActive()) {
    mShouldBeObstructed = false;
    if (mObstructed) {
      ClearObstructed(mgr);
    }
  }
}

void CNavigationMeshDynamicObstructionGOC::OnAction_SetNewRegionOwnerEntity(CStateManager& mgr,
                                                                            const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const TUniqueId before = GetObstructingEntityUniqueId();
  const CGameObjectComponent* const originator = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  mOwnerId = originator != nullptr ? originator->GetEntityUniqueId() : kInvalidUniqueId;
  if (mObstructed) {
    const TUniqueId now = GetObstructingEntityUniqueId();
    for (const int index : mContainedRegions) {
      if (CPFRegion* const region = mPathFindArea->GetRegion(index)) {
        region->TransferObstructedByEntityId(before, now);
      }
    }
    for (const int index : mClippedRegions) {
      if (CPFRegion* const region = mPathFindArea->GetRegion(index)) {
        region->TransferObstructedByEntityId(before, now);
      }
    }
  }
}
