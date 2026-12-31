#include "MetroidPrime/ScriptObjects/CScriptDoorMP1.hpp"

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/CRoomPreloaderGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptObjects/CScriptDockMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"

static const int skDoorState = 0x1486faf3;

CScriptDoorMP1::CScriptDoorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                               const CActorParametersMP1& actor, const CVector3f& orbitPos, const CAABox& bounds,
                               bool open, bool projectilesCollide, float animLength, bool ballDoor, bool b)
: CPhysicsActorMP1(info, xf, model,
                   open ? CMaterialListMP1(kMT_Solid, kMT_Immovable, kMT_Orbit)
                        : CMaterialListMP1(kMT_Immovable, kMT_Occluder, kMT_Solid, kMT_Orbit),
                   bounds, SMoverData(1.f), actor, 0.3f, 0.1f)
, mAnimLength(animLength)
, mAnimTime(0.f)
, mAnimation(-1)
, mBounds(GetBoundingBox())
, mPartner1(kInvalidUniqueId)
, mPartner2(kInvalidUniqueId)
, mPrevDoor(kInvalidUniqueId)
, mDockId(kInvalidUniqueId)
, mModelBounds(model.GetBounds(xf.GetRotation()))
, mOrbitOffset(orbitPos)
, mClosing(false)
, mWasOpen(open)
, mIsOpen(open)
, mConditionsMet(false)
, mProjectilesCollide(projectilesCollide)
, mProjectilesCollideClosed(projectilesCollide)
, mBallDoor(ballDoor)
, mDoClose(false)
, mWindDownStarted(false)
, mWindingDown(false)
, mQuietForceClosed(b) {
  SetThermalFlags(kTF_Cold);
  if (open) {
    SetDoorAnimation(GenericAnimated::kDS_Open);
  }
  SetCallTouch(false);
}

void CScriptDoorMP1::SetDoorAnimation(GenericAnimated::EDoorState state) {
  if (HasAnimation()) {
    mAnimation = AnimationData()
                     ->FindFirstPASAnimation(CPASAnimParmData(skDoorState, CPASAnimParm::FromEnum(state)), 100.f)
                     .second;
    AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(mAnimation, CAnimPlaybackParmsMP1::kL_Default, false));
  }
}

rstl::optional_object< CAABox > CScriptDoorMP1::GetTouchBounds() const {
  if (GetActive() && GetMaterialList().HasMaterial(kMT_Solid)) {
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

rstl::optional_object< CAABox > CScriptDoorMP1::GetProjectileBounds() const {
  if (mProjectilesCollide) {
    return CAABox(mModelBounds.GetMinPoint() + GetTranslation(), mModelBounds.GetMaxPoint() + GetTranslation());
  }
  return rstl::optional_object< CAABox >();
}

CVector3f CScriptDoorMP1::GetOrbitPosition(const CStateManager&) const { return GetTranslation() + mOrbitOffset; }

EWeaponCollisionResponseTypes CScriptDoorMP1::GetCollisionResponseType(CStateManager&, const CVector3f&,
                                                                       const CVector3f&, const CWeaponModeMP1&,
                                                                       int) const {
  return kWCR_Door;
}

CScriptDoorMP1::EDoorOpenCondition CScriptDoorMP1::GetDoorOpenCondition(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CScriptDockMP1* const dock = TCastToPtr< CScriptDockMP1 >(logic.ObjectById(mDockId));
  if (dock == nullptr) {
    return kDOC_Ready;
  }
  if (mAnimTime < 0.05f || mDoClose) {
    return kDOC_Loading;
  }

  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(dock->GetArea());
  if (!area) {
    return kDOC_NotReady;
  }
  if (!area->IsFullyLoaded()) {
    return kDOC_Loading;
  }
  const rstl::ncrc_ptr< CGameArea > connected = mgr.AreaManager()->Area(dock->GetCurrentConnectedAreaId(mgr));
  if (!connected) {
    return kDOC_NotReady;
  }
  if (!connected->IsFullyLoaded()) {
    logic.DeliverScriptMsg(dock, GetUniqueId(), kSM_SetToMax);
    return kDOC_Loading;
  }

  if (const TRoomPreloaderList* const preloaders = static_cast< const TRoomPreloaderList* >(
          static_cast< const CGameArea& >(*connected).GetGameObjectSmallList(NGameObjectList::kSL_RoomPreloaders))) {
    for (const CRoomPreloaderGOC* preloader = preloaders->GetObjects().first(); preloader != nullptr;
         preloader = TRoomPreloaderList::TObjects::next(*preloader)) {
      if (!preloader->IsTargetRoomFullyLoaded(mgr)) {
        return kDOC_Loading;
      }
    }
  }

  const rstl::ncrc_ptr< CAreaGameLogicMP1 > connectedLogic = connected->GameLogicMP1();
  if (connectedLogic->GetPlayerActorsLoading() != 0) {
    return kDOC_Loading;
  }

  for (TMP1ObjectIterator< TPlatformAndDoorMP1List > it(logic.GetGameObjectSmallList(kGOL_PlatformAndDoor));
       IMP1EntityBaseGOC* const object = it.Next();) {
    if (const CScriptDoorMP1* const door = TCastToConstPtr< CScriptDoorMP1 >(*object->GetEntityMP1())) {
      if (door->GetUniqueId() != GetUniqueId() &&
          (door->GetAreaId() == GetAreaId() || door->GetAreaId() == connected->GetId()) && door->mWasOpen &&
          door->mDockId != kInvalidUniqueId) {
        return kDOC_Loading;
      }
    }
  }

  for (const rstl::ncrc_ptr< CGameArea >& loaded : mgr.AreaManager()->GetLoadedAreas()) {
    const rstl::ncrc_ptr< CAreaGameLogicMP1 > loadedLogic = loaded->GameLogicMP1();
    if (loaded->GetId() != connected->GetId() && !loadedLogic->IsFinishedOccluding()) {
      return kDOC_Loading;
    }
  }
  return kDOC_Ready;
}

void CScriptDoorMP1::OpenDoor(TUniqueId id, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.MapWorldInfo()->SetDoorVisited(logic.GetEditorIdForUniqueId(GetUniqueId()), true);
  mWasOpen = true;
  mIsOpen = true;
  mConditionsMet = false;
  mPartner1 = kInvalidUniqueId;
  mPartner2 = kInvalidUniqueId;
  if (const CScriptDoorMP1* const door = TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(id))) {
    mPartner1 = door->GetUniqueId();
  }

  SetDoorAnimation(GenericAnimated::kDS_Open);
  SendScriptMsgs(mPartner1 != kInvalidUniqueId ? kSS_MaxReached : kSS_Open, mgr, kSM_None);

  if (const CScriptDockMP1* const dock = TCastToConstPtr< CScriptDockMP1 >(logic.GetObjectById(mDockId))) {
    for (TMP1ObjectIterator< TPlatformAndDoorMP1List > it(logic.GameObjectSmallList(kGOL_PlatformAndDoor));
         IMP1EntityBaseGOC* const object = it.Next();) {
      CScriptDoorMP1* const door = TCastToPtr< CScriptDoorMP1 >(*object->EntityMP1());
      if (door == nullptr || door->GetUniqueId() == id) {
        continue;
      }
      const CScriptDockMP1* const other = TCastToConstPtr< CScriptDockMP1 >(logic.GetObjectById(door->GetDockId()));
      if (other != nullptr && other->GetArea() == dock->GetCurrentConnectedAreaId(mgr) &&
          other->GetCurrentConnectedAreaId(mgr) == dock->GetArea()) {
        mPartner2 = door->GetUniqueId();
        logic.DeliverScriptMsg(door, GetUniqueId(), kSM_Open);
        break;
      }
    }
  }

  if (mPartner1 == kInvalidUniqueId && mPartner2 == kInvalidUniqueId) {
    for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (!(it->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *it, kSM_Open, false))) {
        continue;
      }
      if (const CScriptDoorMP1* const door =
              TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(logic.GetIdForScript(it->GetTarget())))) {
        mPartner2 = door->GetUniqueId();
        break;
      }
    }
  }
}

void CScriptDoorMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Close:
    if (GetActive()) {
      if (mIsOpen) {
        if (mPartner1 == id || mPartner1 == kInvalidUniqueId) {
          if (mPartner2 != kInvalidUniqueId) {
            static int sDepth = 0;
            if (CEntityMP1* const partner = logic.ObjectById(mPartner2)) {
              ++sDepth;
              logic.DeliverScriptMsg(partner, GetUniqueId(), kSM_Close);
              --sDepth;
            }
          }
          mIsOpen = false;
          SetDoorAnimation(GenericAnimated::kDS_Close);
          logic.GetCameraManager()->GetBallCamera()->CheckDoorStartedClosing(GetUniqueId());
        }
      } else if (mConditionsMet) {
        mConditionsMet = false;
        SendScriptMsgs(kSS_Closed, mgr, kSM_None);
      }
    }
    break;
  case kSM_Action:
    if (mPartner1 != kInvalidUniqueId) {
      if (CScriptDoorMP1* const door = TCastToPtr< CScriptDoorMP1 >(logic.ObjectById(mPartner1))) {
        if (door->mIsOpen) {
          mDoClose = true;
          logic.DeliverScriptMsg(door, GetUniqueId(), kSM_Close);
          door->mDoClose = true;
        }
      }
    } else if (mIsOpen) {
      mDoClose = true;
      if (CScriptDoorMP1* const door = TCastToPtr< CScriptDoorMP1 >(logic.ObjectById(mPartner2))) {
        logic.DeliverScriptMsg(door, GetUniqueId(), kSM_Close);
        door->mDoClose = true;
      }
      mIsOpen = false;
      SetDoorAnimation(GenericAnimated::kDS_Close);
      logic.GetCameraManager()->GetBallCamera()->CheckDoorStartedClosing(GetUniqueId());
    }
    break;
  case kSM_Open:
    if (GetActive() && !mIsOpen) {
      const EDoorOpenCondition condition = TCastToConstPtr< CScriptDoorMP1 >(logic.GetObjectById(id)) != nullptr
                                               ? kDOC_Ready
                                               : GetDoorOpenCondition(mgr);
      switch (condition) {
      case kDOC_Loading:
        mConditionsMet = true;
        mPrevDoor = id;
        break;
      case kDOC_Ready:
        OpenDoor(id, mgr);
        break;
      default:
        mWasOpen = false;
        mClosing = true;
        break;
      }
    }
    break;
  case kSM_InitializedInArea:
    for (SConnectionList::const_iterator it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (!(it->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *it, kSM_Increment, false))) {
        continue;
      }
      if (const CScriptDockMP1* const dock =
              TCastToConstPtr< CScriptDockMP1 >(logic.GetObjectById(logic.GetIdForScript(it->GetTarget())))) {
        mDockId = dock->GetUniqueId();
        break;
      }
    }
    break;
  case kSM_SetToZero:
    mProjectilesCollide = true;
    logic.MapWorldInfo()->SetDoorVisited(logic.GetEditorIdForUniqueId(GetUniqueId()), true);
    break;
  case kSM_SetToMax:
    mProjectilesCollide = false;
    break;
  default:
    CPhysicsActorMP1::AcceptScriptMsg(msg, id, mgr);
    break;
  }
  if (msg == kSM_InitializedInArea) {
    SetMass(mgr, 0.f);
  }
}

void CScriptDoorMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!mIsOpen && mAnimTime < 0.05f) {
    mAnimTime += dt;
  }
  if (mConditionsMet && GetDoorOpenCondition(mgr) == kDOC_Ready) {
    mConditionsMet = false;
    OpenDoor(mPrevDoor, mgr);
  }
  if (mClosing) {
    mWasOpen = false;
    logic.GetCameraManager()->GetBallCamera()->CheckDoorFinishedClosing(GetUniqueId());
    mProjectilesCollide = mProjectilesCollideClosed;
    mClosing = false;
    SendScriptMsgs(kSS_Closed, mgr, kSM_Decrement);
    mAnimTime = 0.f;
    mDoClose = false;
  }

  const bool animating = GetModelData()->IsAnimating();
  if (!animating && mIsOpen) {
    RemoveMaterial(kMT_Solid, kMT_Occluder, kMT_Orbit, kMT_Scannable, mgr);
  } else {
    if (!animating && mWasOpen) {
      mWasOpen = false;
      logic.GetCameraManager()->GetBallCamera()->CheckDoorFinishedClosing(GetUniqueId());
      mProjectilesCollide = mProjectilesCollideClosed;
      mConditionsMet = false;
      SendScriptMsgs(kSS_Closed, mgr, kSM_None);
      mAnimTime = 0.f;
      mDoClose = false;
    }
    if (GetScannableObjectInfo() != nullptr) {
      AddMaterial(kMT_Solid, kMT_Metal, kMT_Occluder, kMT_Orbit, kMT_Scannable, mgr);
    } else {
      AddMaterial(kMT_Solid, kMT_Metal, kMT_Occluder, kMT_Orbit, mgr);
    }
  }

  if (animating) {
    UpdateAnimation(GetModelData()->GetAnimationDuration(mAnimation) / mAnimLength * dt, mgr, true);
    if (mWindDownStarted) {
      mWindDownStarted = false;
      mWindingDown = false;
    }
  } else {
    WindDownFX(dt);
  }
  SetTargetable(logic.GetPlayerState()->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan);
}

void CScriptDoorMP1::WindDownFX(float dt) {
  CAnimDataMP1* const anim = GetModelData()->AnimationData();
  if (anim == nullptr) {
    mWindDownStarted = false;
    return;
  }
  CChar* const character = anim->GetChar();
  if (character == nullptr) {
    mWindDownStarted = false;
    mWindingDown = false;
    return;
  }
  if (!mWindDownStarted) {
    mWindDownStarted = true;
    if (!character->AreEffectsDeletable()) {
      mWindingDown = true;
    }
  }
  if (mWindingDown) {
    anim->AdvanceEffects(dt);
    if (character->AreEffectsDeletable()) {
      mWindingDown = false;
    }
  }
}

bool CScriptDoorMP1::IsConnectedToArea(const CStateManager& mgr, TAreaId area) const {
  const CScriptDockMP1* const dock = TCastToConstPtr< CScriptDockMP1 >(GameLogicMP1(mgr).GetObjectById(mDockId));
  return dock != nullptr && (dock->GetArea() == area || dock->GetCurrentConnectedAreaId(mgr) == area);
}

void CScriptDoorMP1::ForceClosed(CStateManager& mgr) {
  if (mIsOpen) {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    mIsOpen = false;
    logic.GetCameraManager()->GetBallCamera()->CheckDoorStartedClosing(GetUniqueId());
    logic.GetCameraManager()->GetBallCamera()->CheckDoorFinishedClosing(GetUniqueId());
    SetDoorAnimation(GenericAnimated::kDS_Close);
    if (!mQuietForceClosed) {
      mWasOpen = false;
      SendScriptMsgs(kSS_Closed, mgr, kSM_None);
    }
    mAnimTime = 0.f;
    mConditionsMet = false;
    mDoClose = false;
  } else if (mConditionsMet) {
    mConditionsMet = false;
    mDoClose = false;
    SendScriptMsgs(kSS_Closed, mgr, kSM_None);
  }
}

void CScriptDoorMP1::Render(const CStateManager&) const {}

void CScriptDoorMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager& mgr) const {
  if (!GetPreRenderClipped()) {
    CPhysicsActorMP1::Render(mgr);
  }
}

void* CScriptDoorMP1::TypesMatch(int type) const {
  return type == kTI_CScriptDoorMP1 ? const_cast< CScriptDoorMP1* >(this) : CPhysicsActorMP1::TypesMatch(type);
}
