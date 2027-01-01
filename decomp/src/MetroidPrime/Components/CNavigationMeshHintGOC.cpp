#include "MetroidPrime/Components/CNavigationMeshHintGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/IPrimitiveShapeData.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNavigationMeshHint.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSetObstructed = {0x9762754a};
static const NScriptMsg::EScriptAction skClearObstructed = {0x3ddabd9d};
static const NScriptMsg::EScriptLink skOwner = {0x45af78a6};
static const SPathFindObstructionEntityIdSet skNoEntities;

COMPONENT_CASTS_SOURCE(CNavigationMeshHintGOC, 0x4490513e)

COMPONENT_TYPE_SOURCE(CNavigationMeshHintGOC, 0x4490513e)

COMPONENT_INTERFACE_SOURCE(CNavigationMeshHintGOC, 0x4490513e)

void CNavigationMeshHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3ddabd9d:
    OnAction_ClearObstructed(mgr, msg);
    break;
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
  case 0x670bdb48:
    OnAction_SetNewRegionOwnerEntity(mgr, msg);
    break;
  case 0x9762754a:
    OnAction_SetObstructed(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CNavigationMeshHintGOC)
COMPONENT_SIZE(CNavigationMeshHintGOC)

CNavigationMeshHintGOC::CNavigationMeshHintGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mRegionFlags(NPathFind::build_region_flags(Properties< SLdrNavigationMeshHint >().x48_))
, mPathFindArea(nullptr)
, mOwnerId(kInvalidUniqueId)
, mObstructed(false)
, mShouldBeObstructed(Properties< SLdrNavigationMeshHint >().x59_)
, mShapesReplaced(false) {
  const auto& shapes = Properties< SLdrNavigationMeshHint >().x20_;
  mShapes.reserve(ulong(long(shapes.size())));
  for (const auto& data : Properties< SLdrNavigationMeshHint >().x20_) {
    rstl::auto_ptr< IPrimitiveShapeData > made = IPrimitiveShapeData::BuildFromScriptData(data);
    mShapes.push_back(rstl::ncrc_ptr< IPrimitiveShapeData >(made.owns() ? made.release() : nullptr));
  }
}

CNavigationMeshHintGOC::~CNavigationMeshHintGOC() {}

NScriptMsg::EScriptAction CNavigationMeshHintGOC::GetSetObstructedAction() { return skSetObstructed; }

NScriptMsg::EScriptAction CNavigationMeshHintGOC::GetClearObstructedAction() { return skClearObstructed; }

void CNavigationMeshHintGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  mAreaUnloadSlot = mgr.AreaManager()->ConnectPathFindAreaUnloaded(
      TFunctorR< void, CStateManager&, const CPFArea& >(this, &CNavigationMeshHintGOC::OnPathFindAreaUnload));
}

void CNavigationMeshHintGOC::OnPathFindAreaUnload(CStateManager&, const CPFArea& area) {
  if (mPathFindArea != nullptr && mPathFindArea->GetIndex() == area.GetIndex()) {
    if (mObstructed) {
      ClearObstructed();
    }
    mRegions.clear();
    mPathFindArea = nullptr;
  }
}

void CNavigationMeshHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const TUniqueId owner = FindLinkedObject(mgr.ObjectManager(), skOwner);
  if (owner != kInvalidUniqueId) {
    mOwnerId = owner;
  }
  InitializeContainedRegions(mgr);
  if (IsReallyActive() && mShouldBeObstructed && !mObstructed) {
    SetObstructed();
  }
}

static inline NTouchableUtils::SShapeTransformData GetShapeTransform(const CEntityGOC& entity) {
  return NTouchableUtils::SShapeTransformData(entity.Placement().mTransform, entity.Placement().mScale,
                                              CVector3f(0.f, 0.f, 0.f));
}

bool CNavigationMeshHintGOC::IsPointInside(const CVector3f& point) const {
  const CAABox box(CVector3f(point.GetX() - 0.01f, point.GetY() - 0.01f, point.GetZ() - 0.01f),
                   CVector3f(point.GetX() + 0.01f, point.GetY() + 0.01f, point.GetZ() + 0.01f));
  for (const rstl::ncrc_ptr< IPrimitiveShapeData >& shape : mShapes) {
    if (shape.get() != nullptr && NTouchableUtils::DoShapesOverlap(box, shape.get(), GetShapeTransform(*EntityGOC()))) {
      return true;
    }
  }
  return false;
}

void CNavigationMeshHintGOC::InitializeContainedRegions(CStateManager& mgr) {
  mRegions.clear();
  if (!Properties< SLdrNavigationMeshHint >().x58_ || mShapes.size() < 1) {
    return;
  }
  const CAABox bounds =
      NTouchableUtils::CalculatePrimitiveShapesBoundingBox(mShapes, GetShapeTransform(*EntityGOC()));
  if (bounds.Invalid()) {
    return;
  }
  CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
  const CPathFindSearch search(areas, GetEntityUniqueId(), 0xffffffff, TPathFindObstructions(), TPathFindObstructions(),
                               0.f, 0.f, 0.f, 2.f, 8.f, 0.5f, 3.5f, -3.5f, 5.f, 5.f, 100.f, 10.f, 1,
                               EPathFindBuilderType(0), 0, CPFRegion::kRP_Unknown0, 0.f,
                               CPFArea::ENearGroundCheckFilter(0), 0.f);
  CPFArea* area = nullptr;
  if (areas.GetAreas().size() >= 2) {
    area = search.CPFAreaFromPointWR(EntityGOC()->Placement().mTranslation, CPathFindSearch::AreaSearchMode(1));
  }
  if (area == nullptr) {
    area = NPathFind::CPFAreaFromGameArea(*EntityGOC()->GetArea());
  }
  mPathFindArea = area;
  if (area == nullptr) {
    return;
  }
  CPFArea::TRegions regions;
  area->FindRegionsWR(regions, bounds, mRegionFlags, 0xffff, (mRegionFlags & 2) != 0, TPathFindObstructions(0xff),
                      skNoEntities, CPFArea::ENearGroundCheckFilter(0), CPFArea::EDynamicRegionBehavior(0));
  for (const CPFRegion* const region : regions) {
    bool inside = IsPointInside(mPathFindArea->GetTransform() * region->GetCentroid());
    // One with four sides and two ways out may be the place of a door: a side within the shapes is enough.
    if (!inside && region->GetNumOffMeshNodes() == 4 && region->GetNumNodes() == 4 && region->GetNumLinks() == 2) {
      for (int i = 0; i < region->GetNumOffMeshNodes() && !inside; ++i) {
        inside = IsPointInside(mPathFindArea->GetTransform() * region->GetOffMeshNode(i).GetPos());
      }
    }
    if (inside) {
      mRegions.reserve_by_double_for_push_back_if_overflowed();
      mRegions.push_back(region->GetIndex());
    }
  }
}

TUniqueId CNavigationMeshHintGOC::GetObstructingEntityUniqueId() const {
  return mOwnerId != kInvalidUniqueId ? mOwnerId : GetEntityUniqueId();
}

void CNavigationMeshHintGOC::ModifyObstructionCount(signed char delta) {
  if (delta == 0 || mRegions.size() == 0 || mPathFindArea == nullptr) {
    return;
  }
  for (const int index : mRegions) {
    CPFRegion* const region = mPathFindArea->GetRegion(index);
    if (region == nullptr) {
      continue;
    }
    region->ModifyObstructionCount(
        *mPathFindArea, EPathFindObstructions(Properties< SLdrNavigationMeshHint >().mPathFindObstructionType), delta);
    mObstructed = delta > 0;
    if (delta > 0) {
      region->TransferObstructedByEntityId(kInvalidPFGameUniqueId, GetObstructingEntityUniqueId());
    } else {
      region->TransferObstructedByEntityId(GetObstructingEntityUniqueId(), kInvalidPFGameUniqueId);
    }
  }
}

void CNavigationMeshHintGOC::SetObstructed() {
  if (mPathFindArea != nullptr && !mObstructed) {
    ModifyObstructionCount(1);
  }
}

void CNavigationMeshHintGOC::ClearObstructed() {
  if (mPathFindArea != nullptr && mObstructed) {
    ModifyObstructionCount(-1);
  }
}

void CNavigationMeshHintGOC::OnActivationStateChange(CStateManager&, const CScriptMsg&) {
  if (IsReallyActive()) {
    if (mShouldBeObstructed && !mObstructed) {
      SetObstructed();
    }
  } else if (mObstructed) {
    ClearObstructed();
  }
}

void CNavigationMeshHintGOC::OnAction_Delete(CStateManager&, const CScriptMsg&) {
  if (mObstructed) {
    ClearObstructed();
  }
  mAreaUnloadSlot.reset();
  mRegions.clear();
  mPathFindArea = nullptr;
}

void CNavigationMeshHintGOC::OnAction_SetObstructed(CStateManager&, const CScriptMsg&) {
  if (IsReallyActive() && Properties< SLdrNavigationMeshHint >().x58_) {
    mShouldBeObstructed = true;
    if (!mObstructed) {
      SetObstructed();
    }
  }
}

void CNavigationMeshHintGOC::OnAction_ClearObstructed(CStateManager&, const CScriptMsg&) {
  if (IsReallyActive()) {
    mShouldBeObstructed = false;
    if (mObstructed) {
      ClearObstructed();
    }
  }
}

void CNavigationMeshHintGOC::OnAction_SetNewRegionOwnerEntity(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const TUniqueId before = GetObstructingEntityUniqueId();
  const CGameObjectComponent* const originator = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  mOwnerId = originator != nullptr ? originator->GetEntityUniqueId() : kInvalidUniqueId;
  if (mObstructed) {
    const TUniqueId now = GetObstructingEntityUniqueId();
    for (const int index : mRegions) {
      if (CPFRegion* const region = mPathFindArea->GetRegion(index)) {
        region->TransferObstructedByEntityId(before, now);
      }
    }
  }
}

void CNavigationMeshHintGOC::SetPrimitiveShapeList(const TPrimitiveShapeList& shapes) {
  mShapes = shapes;
  mShapesReplaced = true;
}
