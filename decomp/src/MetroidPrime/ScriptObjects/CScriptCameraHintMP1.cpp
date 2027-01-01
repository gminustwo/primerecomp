#include "MetroidPrime/ScriptObjects/CScriptCameraHintMP1.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CPathCameraMP1.hpp"
#include "MetroidPrime/Cameras/CSpindleCameraMP1.hpp"
#include "MetroidPrime/GameObjectSmallListsMP1.hpp"
#include "MetroidPrime/NEntityUtilsMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

CCameraOverrideInfoMP1::CCameraOverrideInfoMP1(
    uint overrideFlags, CBallCameraMP1::EBallCameraBehaviour behavior, float minDist, float maxDist,
    float backwardsDist, const CVector3f& lookAtOffset, const CVector3f& chaseLookAtOffset,
    const CVector3f& ballToCam, float fov, float attitudeRange, float azimuthRange, float anglePerSecond,
    float clampVelRange, float clampRotRange, float elevation, float interpolateTime, float clampVelTime,
    float controlInterpDur, bool x)
: mOverrideFlags(overrideFlags)
, mBehavior(behavior)
, mMinDist(minDist)
, mMaxDist(maxDist)
, mBackwardsDist(backwardsDist)
, mLookAtOffset(lookAtOffset)
, mChaseLookAtOffset(chaseLookAtOffset)
, mBallToCam(ballToCam)
, mFov(fov)
, mAttitudeRange(attitudeRange)
, mAzimuthRange(azimuthRange)
, mAnglePerSecond(anglePerSecond)
, mClampVelRange(clampVelRange)
, mClampRotRange(clampRotRange)
, mElevation(elevation)
, mInterpolateTime(interpolateTime)
, mClampVelTime(clampVelTime)
, mControlInterpDur(controlInterpDur)
, x68_(x) {}

CCameraOverrideInfoMP1::~CCameraOverrideInfoMP1() {}

void* CScriptCameraHintMP1::TypesMatch(int type) const {
  return type == kTI_CScriptCameraHintMP1 ? const_cast< CScriptCameraHintMP1* >(this) : CActorMP1::TypesMatch(type);
}

CScriptCameraHintMP1::CScriptCameraHintMP1(
    const CEntityInfoMP1& info, const CTransform4f& xf, int priority, CBallCameraMP1::EBallCameraBehaviour behavior,
    uint overrideFlags, float minDist, float maxDist, float backwardsDist, const CVector3f& lookAtOffset,
    const CVector3f& chaseLookAtOffset, const CVector3f& ballToCam, float fov, float attitudeRange,
    float azimuthRange, float anglePerSecond, float clampVelRange, float clampRotRange, float elevation,
    float interpolateTime, float clampVelTime, float controlInterpDur, bool x258, bool x2bc)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic))
, mPriority(priority)
, mOverrideInfo(overrideFlags, behavior, minDist, maxDist, backwardsDist, lookAtOffset, chaseLookAtOffset,
                ballToCam, fov, attitudeRange, azimuthRange, anglePerSecond, clampVelRange, clampRotRange,
                elevation, interpolateTime, clampVelTime, controlInterpDur, x258)
, mDelegatedCameraId(kInvalidUniqueId)
, mInactive(false)
, mOriginalTransform(xf)
, mSnapLookAt(x2bc) {
  SetRenderActive(false);
  SetCallTouch(false);
  SetUseInSortedLists(false);
}

CScriptCameraHintMP1::~CScriptCameraHintMP1() {}

TUniqueId CScriptCameraHintMP1::GetSenderId() const {
  if (mSenders.size() > 0) {
    return mSenders[0];
  }
  return kInvalidUniqueId;
}

void CScriptCameraHintMP1::ClearSenders() { mSenders.clear(); }

void CScriptCameraHintMP1::AddSender(TUniqueId id) {
  if (rstl::find(mSenders.begin(), mSenders.end(), id) == mSenders.end()) {
    mSenders.push_back(id);
  }
}

void CScriptCameraHintMP1::RemoveSender(TUniqueId id, CStateManager& mgr) {
  if (mSenders.empty()) {
    return;
  }
  rstl::reserved_vector< TUniqueId, 8 >::iterator it = rstl::find(mSenders.begin(), mSenders.end(), id);
  if (it == mSenders.end()) {
    it = mSenders.begin();
  }
  mSenders.erase(it, it + 1);
}

// An entity that also sends to a path or spindle camera hands that camera to this hint.
void CScriptCameraHintMP1::CheckLegacyConnections(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const TUniqueId id = GetUniqueId();
  const NScriptMsg::EScriptAction increment = __TranslateScriptMessageToAction_SELF(kSM_Increment, true);
  const NScriptMsg::EScriptAction decrement = __TranslateScriptMessageToAction_SELF(kSM_Decrement, true);
  mDelegatedCameraId = kInvalidUniqueId;
  typedef rstl::intrusive_list< TSmallListAccessor< IMP1EntityBaseGOC, &IMP1EntityBaseGOC::mLinkEntityMP1 > > TList;
  const rstl::ncrc_ptr< CAreaGameLogicMP1 > area = GetOwnerGOC()->EntityGOC()->GetArea()->GameLogicMP1();
  const TEntityMP1List* list = static_cast< const TEntityMP1List* >(area->GetGameObjectSmallList(kGOL_All));
  for (const IMP1EntityBaseGOC* it = list->GetObjects().first(); it != nullptr; it = TList::next(*it)) {
    const SConnectionList& connections = it->GetEntityMP1()->GetConnectionList();
    const SConnection* outer = connections.begin();
    for (; outer != connections.end(); ++outer) {
      if ((outer->mAction == increment || outer->mAction == decrement) &&
          logic.GetIdForScript(outer->GetTarget()) == id) {
        break;
      }
    }
    if (outer == connections.end()) {
      continue;
    }
    for (const SConnection* inner = connections.begin(); inner != connections.end(); ++inner) {
      if (!(inner->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *inner, kSM_Increment, false)) &&
          !(inner->mAction == NEntityUtilsMP1::TranslateScriptMessageToAction(mgr, *inner, kSM_Decrement, false))) {
        continue;
      }
      const TUniqueId target = logic.GetIdForScript(inner->GetTarget());
      const CPathCameraMP1* path = TCastToPtr< CPathCameraMP1 >(logic.ObjectById(target));
      const CSpindleCameraMP1* spindle = TCastToPtr< CSpindleCameraMP1 >(logic.ObjectById(target));
      if (path != nullptr || spindle != nullptr) {
        if (mDelegatedCameraId != target) {
          mDelegatedCameraId = target;
        }
        break;
      }
    }
  }
}

void CScriptCameraHintMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  switch (msg) {
  case kSM_Deactivate:
  case kSM_Deleted:
    logic.GetCameraManager()->ReallyRemoveCameraHint(GetUniqueId(), mgr);
    break;
  case kSM_InitializedInArea:
    CheckLegacyConnections(mgr);
    break;
  default:
    break;
  }

  if (GetActive()) {
    CCameraManagerMP1* cameras = logic.GetCameraManager();
    switch (msg) {
    case kSM_Increment:
      AddSender(sender);
      cameras->AddCameraHint(GetUniqueId(), mgr);
      mInactive = false;
      break;
    case kSM_Decrement:
      RemoveSender(sender, mgr);
      cameras->DeleteCameraHint(GetUniqueId(), mgr);
      break;
    default:
      break;
    }
  }

  if (msg == kSM_Follow) {
    CCameraManagerMP1* cameras = logic.GetCameraManager();
    if (!GetActive()) {
      SetActive(true);
      if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(sender))) {
        CVector3f direction = mOriginalTransform.GetTranslation() - actor->GetTranslation();
        direction.SetY(0.f);
        if (direction.IsNormalizable()) {
          direction.Normalize();
        } else {
          direction = actor->GetTransform().GetColumn(2);
        }
        CVector3f pos = actor->GetTranslation();
        pos.SetY(mOriginalTransform.GetTranslation().GetY());
        SetTransform(CTransform4f::LookAt(pos, pos + direction, CVector3f::skUpVector, 1.9073486e-06f));
      }
    }
    AddSender(sender);
    cameras->AddCameraHint(GetUniqueId(), mgr);
  }
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
}
