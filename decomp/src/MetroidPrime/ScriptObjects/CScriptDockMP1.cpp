#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"

CScriptDockMP1::CScriptDockMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CVector3f& scale,
                               CGuid dockId, TAreaId area, CObjectId otherArea, int dockNumber,
                               const rstl::vector< CVector3f, SScriptAllocator >& plane, bool a, bool b)
: CPhysicsActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_Trigger, kMT_Immovable, kMT_AIBlock),
                   CAABox(scale * -0.5f, scale * 0.5f), SMoverData(1.f), CActorParametersMP1(), 0.3f, 0.1f)
, mDockNumber(dockNumber)
, mArea(area)
, mDockState(kDS_InNextRoom)
, mDockReferenced(false)
, mAreaPostConstructed(false)
, mDockId(dockId)
, mConnectedArea(otherArea)
, mLoadConnected(a)
, mShouldLoadOther(false)
, mWorksInCinematics(b)
, mReloadConnected(false) {
  if (!plane.empty()) {
    const CTransform4f& areaXf = GetOwnerGOC()->EntityGOC()->GetArea()->GetTransform();
    for (rstl::vector< CVector3f, SScriptAllocator >::const_iterator it = plane.begin(); it != plane.end(); ++it) {
      mPlanePoints.push_back(areaXf * *it);
    }
  }
}

CScriptDockMP1::~CScriptDockMP1() {}

void* CScriptDockMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptDockMP1) {
    return const_cast< CScriptDockMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}

void CScriptDockMP1::Touch(CActorMP1& actor, CStateManager&) {
  if (mDockState != kDS_InNextRoom && TCastToPtr< CPlayerMP1 >(actor) != nullptr) {
    mDockState = kDS_PlayerTouched;
  }
}

rstl::optional_object< CAABox > CScriptDockMP1::GetTouchBounds() const {
  if (mDockState != kDS_InNextRoom) {
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

void CScriptDockMP1::AreaLoaded(CStateManager&) {}

void CScriptDockMP1::AreaUnloaded(CStateManager&) {}

void CScriptDockMP1::SetAreaOcclusionState(CStateManager& mgr, NGameAreaMP1::EOcclusionState state, CGameArea& area) {
  if (!area.IsFullyLoaded()) {
    return;
  }
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area.GameLogicMP1();
  if (logic->GetOcclusionState() == state) {
    return;
  }
  if (state == NGameAreaMP1::kOS_Visible) {
    logic->SetOcclusionState(mgr, NGameAreaMP1::kOS_Visible);
  }
  for (const rstl::ncrc_ptr< CGameArea >& other : mgr.AreaManager()->GetLoadedAreas()) {
    if (other.get() != &area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > otherLogic = other->GameLogicMP1();
      if (otherLogic.get() != nullptr && otherLogic->GetOcclusionState() == NGameAreaMP1::kOS_Visible) {
        otherLogic->OtherAreaOcclusionChanged();
      }
    }
  }
  for (const rstl::ncrc_ptr< CGameArea >& other : mgr.AreaManager()->GetLoadedAreas()) {
    if (other.get() != &area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > otherLogic = other->GameLogicMP1();
      if (otherLogic.get() != nullptr && otherLogic->GetOcclusionState() == NGameAreaMP1::kOS_Occluded) {
        otherLogic->OtherAreaOcclusionChanged();
      }
    }
  }
  if (state == NGameAreaMP1::kOS_Occluded) {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > hidden = area.GameLogicMP1();
    hidden->SetOcclusionState(mgr, NGameAreaMP1::kOS_Occluded);
  }
}

void CScriptDockMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) {
  CPhysicsActorMP1::AcceptScriptMsg(msg, id, mgr);
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Registered:
    mDockReferenced = true;
    break;
  case kSM_Deleted:
    AreaUnloaded(mgr);
    break;
  case kSM_InitializedInArea:
    AreaLoaded(mgr);
    break;
  case kSM_WorldInitialized:
    UpdateAreaActivateFlags(mgr);
    AddMaterial(kMT_AIBlock, mgr);
    break;
  case kSM_SetToZero:
    if (mArea == logic.GetCurrentAreaId()) {
      const TAreaId connectedArea = GetCurrentConnectedAreaId(mgr);
      const rstl::ncrc_ptr< CGameArea > connected = mgr.AreaManager()->Area(connectedArea);
      if (connected) {
        for (TMP1ObjectIterator< TPlatformAndDoorMP1List > it(logic.GameObjectSmallList(kGOL_PlatformAndDoor));
             IMP1EntityBaseGOC* const object = it.Next();) {
          CScriptDoorMP1* const door = TCastToPtr< CScriptDoorMP1 >(*object->EntityMP1());
          if (door != nullptr && door->IsConnectedToArea(mgr, connectedArea)) {
            door->ForceClosed(mgr);
          }
        }
        mReloadConnected = true;
      }
    }
    break;
  case kSM_SetToMax:
    if (mArea == logic.GetCurrentAreaId()) {
      mShouldLoadOther = true;
      mAreaPostConstructed = false;
      if (mReloadConnected) {
        mgr.AreaManager()->ReloadAreaIfStateChanged(mgr, mConnectedArea);
        mReloadConnected = false;
      }
    }
    break;
  case kSM_Increment:
  case kSM_Decrement: {
    const TAreaId current = logic.GetCurrentAreaId();
    TAreaId areaId = mArea;
    const rstl::ncrc_ptr< const CGameArea > currentArea = mgr.AreaManager()->GetArea(current);
    if (current == mArea) {
      if (const rstl::ncrc_ptr< const CGameArea > connected =
              mgr.AreaManager()->GetLoadedOrLoadingAreaByAssetId(mConnectedArea)) {
        areaId = connected->GetId();
      }
    }
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(areaId);
    if (area && area->IsFullyLoaded()) {
      SetAreaOcclusionState(mgr, msg == kSM_Increment ? NGameAreaMP1::kOS_Visible : NGameAreaMP1::kOS_Occluded, *area);
    }
    break;
  }
  default:
    CPhysicsActorMP1::AcceptScriptMsg(msg, id, mgr); // twice, in the game too
    break;
  }
}

void CScriptDockMP1::UpdateAreaActivateFlags(CStateManager& mgr) {
  const rstl::ncrc_ptr< CGameArea > connected = mgr.AreaManager()->LoadedAreaByAssetId(mConnectedArea);
  if (connected) {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > areaLogic = connected->GameLogicMP1();
    areaLogic->SetX15(true);
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CObjectId asset = logic.GetCurrentAreaAssetId();
  logic.SetCurrentAreaId(asset, logic.GetCurrentAreaId());
}

TAreaId CScriptDockMP1::GetCurrentConnectedAreaId(const CStateManager& mgr) const {
  const rstl::ncrc_ptr< const CGameArea > area =
      mgr.AreaManager()->GetLoadedOrLoadingAreaByAssetId(mConnectedArea);
  return area ? area->GetId() : TAreaId(uint(-1));
}

const CObjectId& CScriptDockMP1::GetCurrentConnectedAreaAssetId() const { return mConnectedArea; }

void CScriptDockMP1::Think(float, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mDockReferenced) {
    UpdateAreaActivateFlags(mgr);
    mDockReferenced = false;
  }

  if (mLoadConnected || mShouldLoadOther || mAreaPostConstructed) {
    const rstl::ncrc_ptr< const CGameArea > area =
        mgr.AreaManager()->GetLoadedOrLoadingAreaByAssetId(mConnectedArea);
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > areaLogic = area->GameLogicMP1();
      const bool loaded = area->IsFullyLoaded();
      if (mAreaPostConstructed != loaded) {
        mAreaPostConstructed = loaded;
        SendScriptMsgs(loaded ? kSS_MaxReached : kSS_Zero, mgr, kSM_None);
      }
    }
  }

  if (mgr.AreaManager()->GetCurrentArea().get() != CEntityMP1::GetArea()) {
    mDockState = kDS_InNextRoom;
    mShouldLoadOther = false;
    return;
  }
  switch (mDockState) {
  case kDS_InNextRoom:
    mDockState = kDS_InSourceRoom;
    break;
  case kDS_PlayerTouched:
    mDockState = kDS_EnterNextArea;
    break;
  case kDS_EnterNextArea:
    if ((mWorksInCinematics || !logic.GetCameraManager()->IsInCinematicCamera()) &&
        HasPointCrossedDock(logic.GetPlayer()->GetTranslation())) {
      const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetLoadedAreaByAssetId(mConnectedArea);
      if (area) {
        logic.SetCurrentAreaId(mConnectedArea, area->GetId());
      }
    }
    mDockState = kDS_InSourceRoom;
    break;
  default:
    break;
  }
}

bool CScriptDockMP1::HasPointCrossedDock(const CVector3f& point) const {
  const CPlane plane = GetDockPlane();
  return CVector3f::Dot(point, plane.GetNormal()) >= plane.GetConstant();
}

CPlane CScriptDockMP1::GetDockPlane() const { return CPlane(mPlanePoints[0], mPlanePoints[1], mPlanePoints[2]); }

const rstl::reserved_vector< CVector3f, 4 >& CScriptDockMP1::GetDockPlanePoints() const { return mPlanePoints; }
