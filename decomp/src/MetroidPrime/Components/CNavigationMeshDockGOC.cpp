#include "MetroidPrime/Components/CNavigationMeshDockGOC.hpp"

#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDockGOC.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNavigationMeshDock.hpp"

// The names of the links are unknown.
static const NScriptMsg::EScriptLink kSL_Dock = {0x7a5402};
static const NScriptMsg::EScriptLink kSL_Waypoint = {0xa9185537};
static const SPathFindObstructionEntityIdSet skNoEntities;

COMPONENT_CASTS_SOURCE(CNavigationMeshDockGOC, 0xf190a097)

COMPONENT_TYPE_SOURCE(CNavigationMeshDockGOC, 0xf190a097)

COMPONENT_INTERFACE_SOURCE(CNavigationMeshDockGOC, 0xf190a097)

void CNavigationMeshDockGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x66a440c8:
    OnAction_SetObstructed(mgr, msg);
    break;
  case 0xb1e0e07c:
    OnAction_ClearObstruction(mgr, msg);
    break;
  }
}

COMPONENT_CONSTRUCT(CNavigationMeshDockGOC)
COMPONENT_SIZE(CNavigationMeshDockGOC)

CNavigationMeshDockGOC::CNavigationMeshDockGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mBeforeThinkCallbackSlot(*this, &CNavigationMeshDockGOC::BeforeThinkCallback)
, mDockId(kInvalidUniqueId)
, mWaypointId(kInvalidUniqueId)
, mAreaId(-1)
, mLinkId(-1)
, mObstructed(Properties< SLdrNavigationMeshDock >().x20_ && Properties< SLdrNavigationMeshDock >().x21_)
, mLinked(false) {}

CNavigationMeshDockGOC::~CNavigationMeshDockGOC() {}

void CNavigationMeshDockGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mDockId = FindLinkedComponent(mgr.ObjectManager(), kSL_Dock, EComponentInterfaceType(0xa10baa67));
}

void CNavigationMeshDockGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkCallbackSlot);
  mBeforeThinkCallbackSlot.SetActive(IsReallyActive());
  mAreaUnloadSlot = mgr.AreaManager()->ConnectPathFindAreaUnloaded(TFunctorR< void, CStateManager&, const CPFArea& >(
      this, &CNavigationMeshDockGOC::OnPathFindAreaUnloadCallback));
}

void CNavigationMeshDockGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const uint flags =
      NPathFind::build_region_flags(Properties< SLdrNavigationMeshDock >().mPathFindRegionFlags);
  mSearch.reset(NEW CPathFindSearch(mgr.AreaManager()->PathFindAreaManager(), GetEntityUniqueId(), flags,
                                    TPathFindObstructions(), TPathFindObstructions(), 1.f, 1.f, 2.f, 2.f, 8.f, 0.5f,
                                    3.5f, -3.5f, 5.f, 5.f, 100.f, 10.f, 1, EPathFindBuilderType(0), 0,
                                    CPFRegion::kRP_Unknown0, 0.f, CPFArea::ENearGroundCheckFilter(0), 0.f));
  mWaypointId = FindLinkedObject(mgr.ObjectManager(), kSL_Waypoint);
}

void CNavigationMeshDockGOC::BeforeThinkCallback(CStateManager& mgr, float) {
  if (IsLinkComplete()) {
    return;
  }
  if (mTriedInFrame.valid() && mgr.AreaManager()->GetLastAreaLoadedFrame() == *mTriedInFrame) {
    return;
  }
  if (CNavigationMeshDockGOC* const paired = PairedNavigationMeshDock(mgr)) {
    TryToFindAreaId(mgr);
    paired->TryToFindAreaId(mgr);
    SetupPathFindAreaLinkToDock(mgr, *paired);
  }
  mTriedInFrame = mgr.AreaManager()->GetLastAreaLoadedFrame();
}

void CNavigationMeshDockGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  mTriedInFrame.clear();
  if (!IsReallyActive()) {
    RemovePathFindAreaLink(mgr);
    mAreaId = -1;
  }
  mBeforeThinkCallbackSlot.SetActive(IsReallyActive());
}

void CNavigationMeshDockGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  mObstructed = false;
  RemovePathFindAreaLink(mgr);
  mAreaId = -1;
  mAreaUnloadSlot.reset();
  mBeforeThinkCallbackSlot.Disconnect();
  mAreaUnloadSlot.reset();
}

void CNavigationMeshDockGOC::OnAction_SetObstructed(CStateManager& mgr, const CScriptMsg&) {
  if (!Properties< SLdrNavigationMeshDock >().x20_) {
    return;
  }
  CNavigationMeshDockGOC* const paired = PairedNavigationMeshDock(mgr);
  if (paired == nullptr) {
    return;
  }
  if (!IsLinkComplete() || !paired->IsLinkComplete()) {
    TryToFindAreaId(mgr);
    paired->TryToFindAreaId(mgr);
  }
  SetObstructed(mgr);
  paired->SetObstructed(mgr);
}

void CNavigationMeshDockGOC::OnAction_ClearObstruction(CStateManager& mgr, const CScriptMsg&) {
  CNavigationMeshDockGOC* const paired = PairedNavigationMeshDock(mgr);
  if (paired == nullptr) {
    return;
  }
  const bool complete = IsLinkComplete() && paired->IsLinkComplete();
  if (complete && !mObstructed) {
    return;
  }
  mObstructed = false;
  paired->mObstructed = false;
  if (!complete) {
    TryToFindAreaId(mgr);
    paired->TryToFindAreaId(mgr);
  }
  SetupPathFindAreaLinkToDock(mgr, *paired);
  paired->SetupPathFindAreaLinkToDock(mgr, *this);
}

void CNavigationMeshDockGOC::OnPathFindAreaUnloadCallback(CStateManager& mgr, const CPFArea& area) {
  RemovePathFindAreaLink(mgr, area);
}

void CNavigationMeshDockGOC::RemovePathFindAreaLink(CStateManager& mgr) {
  if (mLinked) {
    if (CPFArea* const area = mgr.AreaManager()->PathFindAreaManager().AreaById(mAreaId)) {
      area->RemoveAreaLink(mLinkId);
    }
    mLinkId = -1;
    mLinked = false;
    mTriedInFrame.clear();
  }
}

void CNavigationMeshDockGOC::RemovePathFindAreaLink(CStateManager& mgr, const CPFArea& area) {
  if (area.GetIndex() == mAreaId) {
    RemovePathFindAreaLink(mgr);
    mAreaId = -1;
    return;
  }
  const CNavigationMeshDockGOC* const paired = GetPairedNavigationMeshDock(mgr);
  if (paired == nullptr || paired->mAreaId == area.GetIndex() || paired->mAreaId == -1) {
    RemovePathFindAreaLink(mgr);
  }
}

CNavigationMeshDockGOC* CNavigationMeshDockGOC::PairedNavigationMeshDock(CStateManager& mgr) {
  return const_cast< CNavigationMeshDockGOC* >(GetPairedNavigationMeshDock(mgr));
}

const CNavigationMeshDockGOC* CNavigationMeshDockGOC::GetPairedNavigationMeshDock(const CStateManager& mgr) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CDockGOC* const dock = static_cast< const CDockGOC* >(objects.GetComponentById(mDockId))) {
    if (const CEntityGOC* const other = dock->GetPairedDockEntity(mgr)) {
      return static_cast< const CNavigationMeshDockGOC* >(objects.GetComponentById(
          other->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xf190a097))));
    }
  }
  return nullptr;
}

void CNavigationMeshDockGOC::TryToFindAreaId(CStateManager& mgr) {
  if (mAreaId == -1) {
    mAreaId = GetPathFindAreaIdAtWaypoint(mgr, mWaypointId);
  }
}

int CNavigationMeshDockGOC::GetPathFindAreaIdAtWaypoint(CStateManager& mgr, TUniqueId waypoint) {
  const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(waypoint);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    const CEntityGOC& entity = *component->EntityGOC();
    const CVector3f point = entity.Placement().mTranslation;
    const CPFArea* area = NPathFind::CPFAreaFromGameArea(*entity.GetArea());
    if (area == nullptr) {
      area = mSearch->CPFAreaFromPointWR(point, CPathFindSearch::AreaSearchMode(0));
    }
    if (area != nullptr) {
      return area->GetIndex();
    }
  }
  return -1;
}

void CNavigationMeshDockGOC::SetupPathFindAreaLinkToDock(CStateManager& mgr, const CNavigationMeshDockGOC& dock) {
  if (mObstructed || mLinked) {
    return;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const from = objects.GetComponentById(mWaypointId);
  const CEntityGOC* const fromEntity = from != nullptr ? from->EntityGOC() : nullptr;
  const CGameObjectComponent* const to = objects.GetComponentById(dock.mWaypointId);
  const CEntityGOC* const toEntity = to != nullptr ? to->EntityGOC() : nullptr;
  if (fromEntity == nullptr || toEntity == nullptr) {
    return;
  }
  CPFAreaManager& areas = mgr.AreaManager()->PathFindAreaManager();
  CPFArea* const fromArea = areas.AreaById(mAreaId);
  CPFArea* const toArea = areas.AreaById(dock.mAreaId);
  if (fromArea == toArea || fromArea == nullptr || toArea == nullptr) {
    return;
  }
  const SLdrNavigationMeshDock& data = Properties< SLdrNavigationMeshDock >();
  const uint flags = NPathFind::build_region_flags(data.mPathFindRegionFlags);
  const CVector3f kHalfUp(0.f, 0.5f, 0.f);
  CVector3f fromPoint = fromEntity->Placement().mTranslation + kHalfUp * data.x18_;
  CVector3f toPoint =
      toEntity->Placement().mTranslation + kHalfUp * dock.Properties< SLdrNavigationMeshDock >().x18_;
  const bool flies = (flags & 2) != 0; // a guess
  const CPFRegion* const fromRegion = fromArea->FindClosestRegionWR(
      fromPoint, flags, 0xffffffff, flies, 5.f, TPathFindObstructions(0xff), skNoEntities,
      CPFArea::ENearGroundCheckFilter(1), CPFArea::EDynamicRegionBehavior(0));
  const CPFRegion* const toRegion = toArea->FindClosestRegionWR(
      toPoint, flags, 0xffffffff, flies, 5.f, TPathFindObstructions(0xff), skNoEntities,
      CPFArea::ENearGroundCheckFilter(1), CPFArea::EDynamicRegionBehavior(0));
  if (fromRegion == nullptr || toRegion == nullptr) {
    return;
  }
  CVector3f fromGround = fromArea->TransformToAR(fromPoint);
  fromRegion->DropToGround(fromGround);
  CVector3f toGround = toArea->TransformToAR(toPoint);
  toRegion->DropToGround(toGround);
  fromPoint = fromArea->TransformToWR(fromGround);
  toPoint = toArea->TransformToWR(toGround);
  mLinkId = areas.AllocateAreaLinkId();
  fromArea->AddAreaLink(CPFAreaLink(mLinkId, CStringCRC32(uint(ushort(GetUniqueId().Value()))), fromArea->GetIndex(),
                                    toArea->GetIndex(), fromArea->TransformToAR(fromPoint),
                                    toArea->TransformToAR(toPoint), fromRegion->GetIndex(), toRegion->GetIndex(),
                                    data.x14_, data.x18_, data.x1c_, 0.f, false, false, false, false));
  mLinked = true;
}

void CNavigationMeshDockGOC::SetObstructed(CStateManager& mgr) {
  if (!mObstructed) {
    RemovePathFindAreaLink(mgr);
    mObstructed = true;
  }
}
