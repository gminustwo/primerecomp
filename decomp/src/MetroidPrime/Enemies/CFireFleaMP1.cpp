#include "MetroidPrime/Enemies/CFireFleaMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Components/CDeathCameraEffectMP1RuntimeGOC.hpp"
#include "MetroidPrime/Enemies/CKnockBackMgrMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"

static const CIncludeExcludeCollisionFilterMP1
    skSolidFilter(CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Solid)));

const CColor4f CFireFleaMP1::CDeathCameraEffectMP1::skStartFadeColor(1.f, 1.f, 0.5f, 1.f);
const CColor4f CFireFleaMP1::CDeathCameraEffectMP1::skEndFadeColor(1.f, 0.f, 0.f, 0.f);
CColor4f CFireFleaMP1::CDeathCameraEffectMP1::sCurrentFadeColor(0.f, 0.f, 0.f, 0.f);

CFireFleaMP1::CDeathCameraEffectMP1::CDeathCameraEffectMP1(const CEntityInfoMP1& info)
: CActorMP1(info, CTransform4f::skIdentity, CModelDataMP1(), CMaterialListMP1(),
            CActorParametersMP1(), kInvalidUniqueId)
, mStartFadeTime(13)
, mFadeDuration(5)
, mReverseFadeDuration(60)
, mTotalFadeDuration(190)
, mCurrentTime(0) {}

void CFireFleaMP1::CDeathCameraEffectMP1::PreThink(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  NCameraFilterMP1::CCameraFilterPass& pass =
      logic.CameraFilterPass(CStateManagerGameLogicMP1::kCFS_Five);
  const uint endFadeTime = mStartFadeTime + mFadeDuration;
  const uint reverseFadeStartTime = endFadeTime + mReverseFadeDuration;
  const uint endTransitionTime = reverseFadeStartTime + mTotalFadeDuration;

  if (mCurrentTime >= mStartFadeTime && mCurrentTime <= endFadeTime) {
    sCurrentFadeColor = CColor4f::Add(
        sCurrentFadeColor,
        CColor4f::Lerp(skEndFadeColor, skStartFadeColor,
                       static_cast< float >(mCurrentTime - mStartFadeTime) / mFadeDuration));
    pass.SetFilter(NCameraFilterMP1::CCameraFilterPass::kFT_Blend,
                   NCameraFilterMP1::CCameraFilterPass::kFS_Fullscreen, 0.f, sCurrentFadeColor,
                   rstl::optional_object< CToken >(),
                   rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
  } else if (mCurrentTime >= reverseFadeStartTime && mCurrentTime <= endTransitionTime) {
    sCurrentFadeColor =
        CColor4f::Add(sCurrentFadeColor,
                      CColor4f::Lerp(skStartFadeColor, skEndFadeColor,
                                     static_cast< float >(mCurrentTime - reverseFadeStartTime) /
                                         mTotalFadeDuration));
    pass.SetFilter(NCameraFilterMP1::CCameraFilterPass::kFT_Blend,
                   NCameraFilterMP1::CCameraFilterPass::kFS_Fullscreen, 0.f, sCurrentFadeColor,
                   rstl::optional_object< CToken >(),
                   rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
  } else if (mCurrentTime >= endFadeTime) {
    sCurrentFadeColor = skStartFadeColor;
    pass.SetFilter(NCameraFilterMP1::CCameraFilterPass::kFT_Blend,
                   NCameraFilterMP1::CCameraFilterPass::kFS_Fullscreen, 0.f, sCurrentFadeColor,
                   rstl::optional_object< CToken >(),
                   rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
  }

  if (mCurrentTime == endTransitionTime) {
    pass.DisableFilter(0.f);
    logic.DeleteObjectRequest(GetUniqueId());
    mCurrentTime = 0;
  } else {
    ++mCurrentTime;
  }

  if (logic.GetPlayerState()->GetActiveVisor(mgr) != CPlayerStateMP1::kPV_Thermal) {
    pass.DisableFilter(0.f);
  }
}

void CFireFleaMP1::CDeathCameraEffectMP1::Think(float dt, CStateManager& mgr) {
  sCurrentFadeColor = CColor4f(0.f, 0.f, 0.f, 0.f);
}

CFireFleaMP1::CFireFleaMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                           const CModelDataMP1& mData, const CActorParametersMP1& actParams,
                           const CPatternedInfoMP1& pInfo, float f1)
: CPatternedMP1(kPA_FireFlea, kFT_Zero, info, xf, mData, pInfo, kMT_Flyer, kCT_One,
                CBodyStateInfoMP1::kBT_Flyer, actParams, CKnockBackMgrMP1::kCS_Small)
, x7f0_(1.f)
, x7f4_(f1)
, mFleeDir(CVector3f::skZeroVector)
, mTargetPos(CVector3f::skZeroVector)
, mPathFind(nullptr, 1 | 2, pInfo.GetPathfindingIndex(), 1.f, 1.f) {}

CFireFleaMP1::~CFireFleaMP1() {}

void* CFireFleaMP1::TypesMatch(int type) const {
  if (type == kTI_CFireFleaMP1) {
    return const_cast< CFireFleaMP1* >(this);
  }
  return CPatternedMP1::TypesMatch(type);
}
void CFireFleaMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CPatternedMP1::AcceptScriptMsg(msg, sender, mgr);

  switch (msg) {
  case kSM_Registered: {
    BodyCtrl()->Activate(mgr);
    CMaterialListMP1 exclude = GetMaterialFilter().GetExcludeList();
    exclude.Add(CMaterialListMP1(kMT_Character));
    const CMaterialListMP1 include = GetMaterialFilter().GetIncludeList();
    SetMaterialFilter(mgr, CMaterialFilterMP1::MakeIncludeExclude(include, exclude));
    break;
  }
  case kSM_InitializedInArea: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(GetAreaId());
    if (area) {
      const rstl::ncrc_ptr< CAreaGameLogicMP1 > logic = area->GameLogicMP1();
      mPathFind.SetArea(logic->GetPathArea());
    }
    TrySetupModernPathFindSearch(mgr);
    mPathFind.SetMaxSearchRadiusOutsideRegion(50.f);
    break;
  }
  default:
    break;
  }
}

void CFireFleaMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  CPatternedMP1::Think(dt, mgr);
}

bool CFireFleaMP1::HearShot(CStateManager& mgr, float arg) {
  mNearList.clear();
  CVector3f translation = GetTranslation();
  CAABox box(translation - CVector3f(10.f, 10.f, 10.f), translation + CVector3f(10.f, 10.f, 10.f));
  CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Projectile));
  GameLogicMP1(mgr).BuildNearList(mNearList, box, filter, nullptr);
  return HeardShot();
}

void CFireFleaMP1::Patrol(CStateManager& mgr, EStateMsg msg, float arg) {
  if (!close_enough(GetMoveVector(), CVector3f::skZeroVector, 0.0001f)) {
    MoveVector().Normalize();
  }

  SetMoveVector(AdjustMovementVec(mgr, GetMoveVector()));
  CPatternedMP1::Patrol(mgr, msg, arg);
  if (GetPatrolState() == kPS_Done) {
    GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
  }
}

bool CFireFleaMP1::MoveTooCloseToWater(CStateManager& mgr, const CVector3f& forward) const {
  TEntityList nearList;
  GameLogicMP1(mgr).BuildNearList(nearList, GetTranslation(), forward, 2.f,
                                  CMaterialFilterMP1::skPassEverything, nullptr);

  for (TEntityList::const_iterator iter = nearList.begin(); iter != nearList.end(); ++iter) {
    TUniqueId uid = *iter;
    if (TCastToConstPtr< CScriptWaterMP1 >(GameLogicMP1(mgr).GetObjectById(uid))) {
      return true;
    }
  }

  return false;
}

CVector3f CFireFleaMP1::AdjustMovementVec(CStateManager& mgr, const CVector3f& forward) const {
  CVector3f movement = forward;
  const float magnitude = movement.Magnitude();
  if (magnitude > 0.f) {
    const CVector3f direction = movement.AsNormalized();
    const CRayCastResultMP1 result =
        GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), direction, 1.f, skSolidFilter);
    const bool nearWater = MoveTooCloseToWater(mgr, direction);
    if (result.IsValid() || nearWater) {
      const CVector3f right = CVector3f::Cross(CVector3f::skUpVector, direction).AsNormalized();
      const CRayCastResultMP1 rightResult =
          GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), right, 1.f, skSolidFilter);
      if (rightResult.IsValid()) {
        const CVector3f left = -right;
        const CRayCastResultMP1 leftResult =
            GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), left, 1.f, skSolidFilter);
        if (leftResult.IsValid()) {
          const CVector3f up = CVector3f::Cross(direction, right);
          const CRayCastResultMP1 upResult =
              GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), up, 1.f, skSolidFilter);
          if (upResult.IsValid()) {
            const CVector3f down = -up;
            const CRayCastResultMP1 downResult =
                GameLogicMP1(mgr).RayStaticIntersection(GetTranslation(), down, 1.f, skSolidFilter);
            if (!downResult.IsValid()) {
              movement = magnitude * down;
            } else {
              movement = -movement;
            }
          } else {
            movement = magnitude * up;
          }
        } else {
          movement = magnitude * left;
        }
      } else {
        movement = magnitude * right;
      }
    }
    return movement;
  }
  return CVector3f::skZeroVector;
}

void CFireFleaMP1::Flee(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Lurk);
    break;
  case kStateMsg_Update:
    if (mNearList.size() == 0) {
      mFleeDir = AdjustMovementVec(mgr, mFleeDir);
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(mFleeDir, CVector3f::skZeroVector, 1.f));
    } else {
      for (TEntityList::const_iterator it = mNearList.begin(); it != mNearList.end(); ++it) {
        if (const CActorMP1* actor =
                static_cast< const CActorMP1* >(GameLogicMP1(mgr).GetObjectById(*it))) {
          CVector3f direction = mSteeringBehaviors.Flee(*this, actor->GetTranslation());
          direction = AdjustMovementVec(mgr, direction);
          mFleeDir = direction;
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(direction, CVector3f::skZeroVector, 1.f));
        }
      }
    }
    break;
  case kStateMsg_Deactivate:
    BodyCtrl()->SetLocomotionType(pas::kLT_Relaxed);
    break;
  default:
    break;
  }
}

void CFireFleaMP1::Dead(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Activate:
    if (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Thermal) {
      CDeathCameraEffectMP1RuntimeGOC::CreateDeathCameraEffectGameObject(
          true, mgr, GetOwnerGOC()->EntityGOC()->GetAreaId());
    }
    break;
  case kStateMsg_Update:
  case kStateMsg_Deactivate:
  default:
    break;
  }
}

void CFireFleaMP1::TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) {
  switch (msg) {
  case kStateMsg_Deactivate:
    break;
  case kStateMsg_Activate:
    CPatternedMP1::Patrol(mgr, msg, arg);
    UpdateDest(mgr);
    mTargetPos = mDestPos;
    break;
  case kStateMsg_Update:
    if (GetSearchPath()) {
      if (GetSearchPath()->GetResult() != CPathFindSearchMP1::kR_Success) {
        CVector3f closestPoint = CVector3f::skZeroVector;
        if (GetSearchPath()->FindClosestReachablePoint(GetTranslation(), closestPoint) ==
            CPathFindSearchMP1::kR_Success) {
          CVector3f direction = mSteeringBehaviors.Arrival(*this, mTargetPos, 5.f);
          direction = AdjustMovementVec(mgr, direction);
          BodyCtrl()->CommandMgr().DeliverCmd(
              CBCLocomotionCmdMP1(direction, CVector3f::skZeroVector, 1.f));
        }
      } else {
        CPatternedMP1::PathFind(mgr, msg, arg);
      }
    } else {
      const CVector3f direction = mSteeringBehaviors.Arrival(*this, mTargetPos, 5.f);
      BodyCtrl()->CommandMgr().DeliverCmd(
          CBCLocomotionCmdMP1(direction, CVector3f::skZeroVector, 1.f));
    }
    break;
  default:
    break;
  }
}

bool CFireFleaMP1::InPosition(CStateManager& mgr, float arg) {
  if (GetDestObj() != kInvalidUniqueId) {
    const CVector3f& delta = mTargetPos - GetTranslation();
    return delta.MagSquared() < 25.f;
  }
  return false;
}

CPathFindSearchAdapterMP1* CFireFleaMP1::GetSearchPath() { return &mPathFind; }

bool CFireFleaMP1::Delay(CStateManager& mgr, float arg) {
  return GetStateMachineState().GetTime() > 0.5f;
}
