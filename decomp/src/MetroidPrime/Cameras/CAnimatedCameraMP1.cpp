#include "MetroidPrime/Cameras/CAnimatedCameraMP1.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CBallCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCinematicCameraMP1.hpp"
#include "MetroidPrime/Components/CAnimatedCameraMP1GOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NRenderGOC.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptPlayerActorMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/back_insert_iterator.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserve_more.hpp"

namespace rstl {

// What is in the first sorted range but not in the second.
template < typename It, typename Out >
__attribute__((noinline)) void set_difference(It first, It last, It otherFirst, It otherLast, Out out) {
  while (otherFirst != otherLast && first != last) {
    if (*first < *otherFirst) {
      *out = *first;
      ++out;
      ++first;
    } else {
      if (!(*otherFirst < *first)) {
        ++first;
      }
      ++otherFirst;
    }
  }
  for (; first != last; ++first) {
    *out = *first;
    ++out;
  }
}

} // namespace rstl

static const float skLookAtEpsilon = 1.9073486e-06f;
static const float skTooClose = 0.0011920929f; // seen from above, to look at something

typedef rstl::vector< TUniqueId > TIds;
typedef rstl::vector< CAnimatedCameraMP1::SLinearScalingSegment > TSegments;

static inline bool BeforeId(const TUniqueId& a, const TUniqueId& b) { return a < b; }

static inline void Sort(TIds& sorted, const TIds& ids) {
  sorted.reserve(ids.size());
  for (TIds::const_iterator it = ids.begin(), end = ids.end(); it != end; ++it) {
    sorted.insert(rstl::lower_bound(sorted.begin(), sorted.end(), *it, BeforeId), *it);
  }
}

static inline void Assign(TIds& to, const TIds& from) {
  to.clear();
  rstl::reserve_by_doubling(to, ulong(long(from.size())), ulong(long(from.size())));
  to = from;
}

static inline bool Contains(const TIds& ids, TUniqueId id) { return rstl::find(ids.begin(), ids.end(), id) != ids.end(); }

static inline void Add(TIds& ids, TUniqueId id) {
  rstl::reserve_more(ids, 1);
  ids.push_back(id);
}

static inline CVector3f PointInFront(const CTransform4f& xf) { return xf.GetTranslation() + xf.GetColumn(2); }

CAnimatedCameraMP1::CAnimatedCameraMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                       const SLdrAnimatedCameraMP1& data, float nearz, float farz)
: CGameCameraMP1(info, xf, CCameraManagerMP1::GetDefaultThirdPersonVerticalFOV(), nearz, farz,
                 CCameraManagerMP1::GetDefaultAspectRatio(), kInvalidUniqueId, false, 0, data.x2a_)
, mData(data)
, mObjectInfo(NEW NGame::SObjectInfo())
, mWorldRootNode(-1)
, mRootNode(-1)
, mFovValue(-1)
, mPlayTransform(xf)
, mState(kS_Inactive)
, mStateTime(0.f)
, mPlayerEye(CVector3f::skZeroVector)
, mCinematicCameraId(kInvalidUniqueId)
, mAreaInitialized(false)
, mPreviousTransform(CTransform4f::skIdentity)
, mFrame(0)
, mConnectedMoveIn(false)
, mConnectedMoveInDuration(0.f)
, mConnectedMoveOut(false)
, mConnectedMoveOutDuration(0.f)
, mFirstTransform(CTransform4f::skIdentity)
, mSecondTransform(CTransform4f::skIdentity)
, mFirstFov(0.f)
, mSecondFov(0.f)
, mFirstTarget(CVector3f::skZeroVector)
, mSecondTarget(CVector3f::skZeroVector)
, mTotalDuration(0.f)
, mAnimationDuration(0.f)
, mMoveOutPath(false, data.x1c_, CMotionSpline::kST_Bezier)
, mMoveOutTargetPath(false, data.x1c_, CMotionSpline::kST_Bezier)
, mMoveInPath(false, data.x18_, CMotionSpline::kST_Bezier)
, mMoveInTargetPath(false, data.x18_, CMotionSpline::kST_Bezier)
, mStartedActorId(kInvalidUniqueId) {}

CAnimatedCameraMP1::~CAnimatedCameraMP1() { mActivatedSlot.reset(); }

void* CAnimatedCameraMP1::TypesMatch(int type) const {
  return type == kTI_CAnimatedCameraMP1 ? const_cast< CAnimatedCameraMP1* >(this) : CGameCameraMP1::TypesMatch(type);
}

void CAnimatedCameraMP1::Reset(const CTransform4f& xf, CStateManager& mgr) {
  mPlayTransform = xf;
  mState = kS_Inactive;
}

void CAnimatedCameraMP1::Think(float dt, CStateManager& mgr) {
  if (!GetActive()) {
    return;
  }
  mPlayerEye = GameLogicMP1(mgr).GetPlayer()->GetEyePosition();
  switch (mState) {
  case kS_MoveOut:
    DoMoveOutState(mgr, dt);
    break;
  case kS_Animating:
    DoAnimatingState(mgr, dt);
    break;
  case kS_MoveIn:
    DoMoveInState(mgr, dt);
    break;
  default:
    break;
  }
  if (!close_enough(dt, 0.f)) {
    ThinkCinematicActors(mgr, mCinematicActorIds, dt);
  }
}

void CAnimatedCameraMP1::DoMoveOutState(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float duration = GetMoveOutDuration() - CGameArchitectureSupport::GetSimulationTimeStep();
  mStateTime += dt;
  float time = duration * mStateTime / GetMoveOutDuration();
  if (time >= duration || close_enough(time, duration)) {
    mState = kS_Animating;
    time = duration;
  }

  if (mMoveOutPath.GetKnotCount() != 0 && mMoveOutTargetPath.GetKnotCount() != 0) {
    const float pathTime = ScaleTime(time, mMoveOutScaling);
    const float targetTime = ScaleTime(time, mMoveOutTargetScaling);
    const CVector3f position = mMoveOutPath.GetInterpolatedSplinePointByTime(pathTime);
    const CVector3f target = mMoveOutTargetPath.GetInterpolatedSplinePointByTime(targetTime);
    const CVector3f up(0.f, 1.f, 0.f);
    if (CVector2f(target.GetX() - position.GetX(), target.GetZ() - position.GetZ()).Magnitude() < skTooClose) {
      SetTranslation(target);
    } else {
      SetTransform(CTransform4f::LookAt(position, target, up, skLookAtEpsilon));
    }
  }

  if (!close_enough(dt, 0.f) && mState == kS_MoveOut) {
    if (mFrame == 1) {
      AdvanceAnimation(dt, mSecondTransform, mSecondFov);
      mSecondTarget = PointInFront(mSecondTransform);
      const CPlayerMP1& player = *logic.GetPlayer();
      const float third = (mFirstTransform.GetTranslation() - player.GetEyePosition()).Magnitude() / 3.f;
      const CVector3f forward = player.GetTransform().GetColumn(2);
      const CVector3f step = mSecondTransform.GetTranslation() - mFirstTransform.GetTranslation();
      const CVector3f direction = step.AsNormalizedOrZero();
      rstl::vector< CVector3f > points;
      points.reserve(4);
      points.push_back(player.GetEyePosition());
      points.push_back(player.GetEyePosition() - third * forward);
      points.push_back(mFirstTransform.GetTranslation() - third * direction);
      points.push_back(mFirstTransform.GetTranslation());
      mMoveOutPath.SetMaxTime(GetMoveOutDuration());
      mMoveOutPath.Initialise(points);

      const CVector3f eye = player.GetEyePosition();
      const CVector3f target = eye + player.GetTransform().GetColumn(2);
      const float targetThird = (mFirstTarget - target).Magnitude() / 3.f;
      const CVector3f targetStep = mSecondTarget - mFirstTarget;
      const CVector3f targetDirection = targetStep.AsNormalizedOrZero();
      rstl::vector< CVector3f > targets;
      targets.reserve(4);
      targets.push_back(target);
      targets.push_back(target - forward * targetThird);
      targets.push_back(mFirstTarget - targetThird * targetDirection);
      targets.push_back(mFirstTarget);
      mMoveOutTargetPath.SetMaxTime(GetMoveOutDuration());
      mMoveOutTargetPath.Initialise(targets);

      const float pathDuration = GetMoveOutDuration();
      CalculateBeginningSplineTimeScaleParameters(mMoveOutPath, pathDuration, step.Magnitude(), mMoveOutScaling);
      const float targetDuration = GetMoveOutDuration();
      CalculateBeginningSplineTimeScaleParameters(mMoveOutTargetPath, targetDuration, targetStep.Magnitude(),
                                                  mMoveOutTargetScaling);
    } else if (mFrame == 0) {
      if (AdvanceAnimation(dt, mFirstTransform, mFirstFov)) {
        mFirstTarget = PointInFront(mFirstTransform);
        InterpolateFOV(logic.GetCameraManager()->GetCurrentCameraFov(), mFirstFov, GetMoveOutDuration(), 0.f);
      }
    }
    ++mFrame;
  }
  if (mState == kS_Animating) {
    mFrame = 0;
  }
  SetPlayerActorAlpha(logic);
}

void CAnimatedCameraMP1::DoAnimatingState(CStateManager& mgr, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  SetFov(logic.GetCameraManager()->GetBallCamera()->GetFov());
  if (GetDoMoveOut() && mFrame == 0) {
    mPreviousTransform = GetTransform();
    SetTransform(mFirstTransform);
    SetFov(mFirstFov);
  } else if (GetDoMoveOut() && mFrame == 1) {
    mPreviousTransform = GetTransform();
    SetTransform(mSecondTransform);
    SetFov(mSecondFov);
  } else {
    CTransform4f xf(CTransform4f::skIdentity);
    float fov = 0.f;
    if (AdvanceAnimation(dt, xf, fov)) {
      mPreviousTransform = GetTransform();
      SetTransform(xf);
      SetFov(fov);
      if (mData.x8_->x30_ && !mCharacter->IsAnimTimeRemaining(0.f)) {
        if (GetDoMoveIn()) {
          mState = kS_MoveIn;
          mStateTime = 0.f;

          const CTransform4f& last = GetTransform();
          const CVector3f position = last.GetTranslation();
          const CVector3f target = PointInFront(last);
          const CVector3f step = position - mPreviousTransform.GetTranslation();
          CVector3f direction = step;
          direction.NormalizeOrZero();
          const CVector3f targetStep = target - PointInFront(mPreviousTransform);
          const CVector3f targetDirection = targetStep.AsNormalizedOrZero();

          const CPlayerMP1& player = *logic.GetPlayer();
          CVector3f eye = player.GetEyePosition();
          if (const CScriptPlayerActorMP1* actor = TCastToConstPtr< CScriptPlayerActorMP1 >(logic.GetObjectById(
                  mStartedActorId != kInvalidUniqueId ? mStartedActorId : logic.GetPlayerActorHead()))) {
            eye = actor->GetCameraTargetJointTransform(CScriptPlayerActorMP1::kFBP_No).GetTranslation();
          }

          const float third = (eye - position).Magnitude() / 3.f;
          rstl::vector< CVector3f > points;
          points.reserve(4);
          points.push_back(position);
          points.push_back(position + third * direction);
          points.push_back(eye - third * player.GetTransform().GetColumn(2));
          points.push_back(eye);
          mMoveInPath.SetMaxTime(GetMoveInDuration());
          mMoveInPath.Initialise(points);

          const CVector3f end = eye + player.GetTransform().GetColumn(2);
          const float targetThird = (end - target).Magnitude() / 3.f;
          rstl::vector< CVector3f > targets;
          targets.reserve(4);
          targets.push_back(target);
          targets.push_back(target + targetDirection * targetThird);
          targets.push_back(end - targetThird * player.GetTransform().GetColumn(2));
          targets.push_back(end);
          mMoveInTargetPath.SetMaxTime(GetMoveInDuration());
          mMoveInTargetPath.Initialise(targets);

          const float pathDuration = GetMoveInDuration();
          CalculateEndingSplineTimeScaleParameters(mMoveInPath, pathDuration, step.Magnitude(), mMoveInScaling);
          const float targetDuration = GetMoveInDuration();
          CalculateEndingSplineTimeScaleParameters(mMoveInTargetPath, targetDuration, targetStep.Magnitude(),
                                                   mMoveInTargetScaling);
          InterpolateFOV(GetFov(), CCameraManagerMP1::GetDefaultFirstPersonVerticalFOV(), GetMoveInDuration(), 0.f);
        } else {
          CleanUp(mgr);
        }
      }
    } else if (GetDoMoveIn()) {
      mState = kS_MoveIn;
      mStateTime = 0.f;
    } else {
      CleanUp(mgr);
    }
  }
  if (!close_enough(dt, 0.f)) {
    ++mFrame;
  }
}

void CAnimatedCameraMP1::DoMoveInState(CStateManager& mgr, float dt) {
  SetPlayerActorAlpha(GameLogicMP1(mgr));
  mStateTime += dt;
  const float duration = GetMoveInDuration();
  bool done = false;
  if (mStateTime >= duration || close_enough(mStateTime, duration)) {
    mStateTime = duration;
    mState = kS_Inactive;
    done = true;
  }
  if (mMoveInPath.GetKnotCount() != 0 && mMoveInTargetPath.GetKnotCount() != 0) {
    const float pathTime = ScaleTime(mStateTime, mMoveInScaling);
    const float targetTime = ScaleTime(mStateTime, mMoveInTargetScaling);
    const CVector3f position = mMoveInPath.GetInterpolatedSplinePointByTime(pathTime);
    const CVector3f target = mMoveInTargetPath.GetInterpolatedSplinePointByTime(targetTime);
    const CVector3f up = CVector3f::skUpVector;
    if (CVector2f(target.GetX() - position.GetX(), target.GetZ() - position.GetZ()).Magnitude() < skTooClose) {
      SetTranslation(target);
    } else {
      SetTransform(CTransform4f::LookAt(position, target, up, skLookAtEpsilon));
    }
  }
  if (done) {
    CleanUp(mgr);
  }
}

void CAnimatedCameraMP1::ThinkCinematicActors(CStateManager& mgr, TIds& ids, float dt) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TIds::const_iterator it = ids.begin(), end = ids.end(); it != end; ++it) {
    if (CScriptPlayerActorMP1* actor = TCastToPtr< CScriptPlayerActorMP1 >(logic.ObjectById(*it))) {
      actor->AnimatedCinematicThink(mgr, dt);
    }
  }
}

void CAnimatedCameraMP1::ProcessInput(const CFinalInput& input, CStateManager& mgr) {}

bool CAnimatedCameraMP1::CheckFlag(NCinematicCameraMP1::ECameraFlags flag) const {
  if ((flag & NCinematicCameraMP1::kCF_OutofPlayerEye) != 0) {
    return GetDoMoveOut();
  }
  if ((flag & NCinematicCameraMP1::kCF_IntoPlayerEye) != 0) {
    return GetDoMoveIn();
  }
  return flag == 0;
}

bool CAnimatedCameraMP1::GetDoMoveOut() const { return mConnectedMoveOut || mData.x29_; }

bool CAnimatedCameraMP1::GetDoMoveIn() const { return mConnectedMoveIn || mData.x28_; }

void CAnimatedCameraMP1::SaveTotalDuration() {
  float duration = 0.f;
  if (GetDoMoveOut()) {
    duration += GetMoveOutDuration();
  }
  if (GetDoMoveIn()) {
    duration += GetMoveInDuration();
  }
  if (mCharacter) {
    const rstl::optional_object< float > remaining = mCharacter->GetAnimTimeRemaining(true);
    if (remaining.valid()) {
      duration += *remaining;
      mAnimationDuration = *remaining;
    }
  }
  mTotalDuration = duration;
}

float CAnimatedCameraMP1::GetMoveOutDuration() const {
  return mData.x29_ ? mData.x1c_ : mConnectedMoveOutDuration;
}

float CAnimatedCameraMP1::GetMoveInDuration() const { return mData.x28_ ? mData.x18_ : mConnectedMoveInDuration; }

float CAnimatedCameraMP1::GetDurationRemaining() const {
  if (mState == kS_Inactive) {
    return 0.f;
  }
  float elapsed = 0.f;
  if (GetDoMoveOut()) {
    if (mState == kS_Animating || mState == kS_MoveIn) {
      elapsed += GetMoveOutDuration();
    } else if (mState == kS_MoveOut) {
      elapsed += mStateTime;
    }
  }
  if (mCharacter) {
    if (mState == kS_MoveIn) {
      elapsed += mAnimationDuration;
    } else if (mState == kS_Animating) {
      const rstl::optional_object< float > remaining = mCharacter->GetAnimTimeRemaining(true);
      if (remaining.valid()) {
        elapsed += mAnimationDuration - *remaining;
      }
    }
  }
  if (GetDoMoveIn() && mState == kS_MoveIn) {
    elapsed += mStateTime;
  }
  const float remaining = mTotalDuration - elapsed;
  return remaining >= 0.f ? remaining : 0.f;
}

void CAnimatedCameraMP1::SetCinematicCameraId(CStateManager& mgr, const TUniqueId& id) {
  mCinematicCameraId = id;
  if (mAreaInitialized) {
    ConnectToCinematicCamera(mgr);
  }
}

void CAnimatedCameraMP1::ConnectToCinematicCamera(CStateManager& mgr) {
  if (mCinematicCameraId == kInvalidUniqueId) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CCinematicCameraMP1* first = TCastToPtr< CCinematicCameraMP1 >(logic.ObjectById(mCinematicCameraId));
  if (first == nullptr) {
    return;
  }
  mActivatedSlot = first->ConnectActivatedSignal(
      TFunctorR< void, CStateManager& >(this, &CAnimatedCameraMP1::OnActivatedSignal));

  TUniqueId outId = kInvalidUniqueId;
  int outCount = -1;
  float outDuration = 0.f;
  if ((first->GetFlags() & CCinematicCameraMP1::kF_OutofPlayerEye) != 0) {
    outCount = first->GetNumFollowWaypoints(mgr);
    outDuration = first->GetDuration();
    outId = first->GetUniqueId();
  }
  TUniqueId inId = kInvalidUniqueId;
  int inCount = -1;
  float inDuration = 0.f;

  TIds visited;
  visited.reserve(8);
  TIds open;
  open.reserve(8);
  open.push_back(mCinematicCameraId);
  mConnectedPlayerActorIds.clear();
  mConnectedPlayerActorIds.reserve(8);
  do {
    const TUniqueId id = open.back();
    open.pop_back();
    Add(visited, id);
    CCinematicCameraMP1* const camera = TCastToPtr< CCinematicCameraMP1 >(logic.ObjectById(id));
    if (camera == nullptr) {
      continue;
    }
    if ((camera->GetFlags() & CCinematicCameraMP1::kF_IntoPlayerEye) != 0) {
      inCount = camera->GetNumFollowWaypoints(mgr);
      inDuration = camera->GetDuration();
      inId = camera->GetUniqueId();
    } else {
      inCount = -1;
      inDuration = 0.f;
      inId = kInvalidUniqueId;
    }
    const SConnectionList& connections = camera->GetConnectionList();
    for (SConnectionList::const_iterator it = connections.begin(); it != connections.end(); ++it) {
      const TUniqueId target = logic.GetIdForScript(it->GetTarget());
      const CScriptActorMP1* const actor = TCastToConstPtr< CScriptActorMP1 >(logic.GetObjectById(target));
      if (actor != nullptr && actor->IsPlayerActor() && !Contains(mConnectedPlayerActorIds, target)) {
        Add(mConnectedPlayerActorIds, target);
      }
      if (TCastToConstPtr< CCinematicCameraMP1 >(logic.GetObjectById(target)) != nullptr &&
          camera->IsMP1Connection(mgr, *it, kSS_Inactive, kSM_Activate, true) && !Contains(visited, target) &&
          !Contains(open, target)) {
        Add(open, target);
      }
    }
  } while (open.size() != 0);

  // A camera that does both has two more ways between its waypoints.
  if (inCount > 0) {
    mConnectedMoveIn = true;
    mConnectedMoveInDuration = inDuration * (2.f / float((inId == outId && outCount > 0 ? 3 : 1) + inCount));
  }
  if (outCount > 0) {
    mConnectedMoveOut = true;
    mConnectedMoveOutDuration = outDuration * (2.f / float((inCount > 0 && inId == outId ? 3 : 1) + outCount));
  }
}

void CAnimatedCameraMP1::SetPreventRenderIds(CStateManager& mgr, const TIds& ids) {
  if (mState != kS_Inactive) {
    TIds before;
    Sort(before, mPreventRenderIds);
    TIds now;
    Sort(now, ids);
    TIds gone;
    gone.reserve(before.size() > now.size() ? before.size() : now.size());
    rstl::set_difference(before.begin(), before.end(), now.begin(), now.end(), rstl::back_inserter(gone));
    AllowRenderOfObjects(mgr, gone);
    TIds added;
    gone.reserve(before.size() > now.size() ? before.size() : now.size()); // the game's mistake
    rstl::set_difference(now.begin(), now.end(), before.begin(), before.end(), rstl::back_inserter(added));
    PreventRenderOfObjects(mgr, added);
  }
  Assign(mPreventRenderIds, ids);
}

void CAnimatedCameraMP1::AllowRenderOfObjects(CStateManager& mgr, TIds& ids) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TIds::const_iterator it = ids.begin(), end = ids.end(); it != end; ++it) {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(*it))) {
      actor->RemovePreventRenderRequest();
    }
  }
}

void CAnimatedCameraMP1::PreventRenderOfObjects(CStateManager& mgr, TIds& ids) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TIds::const_iterator it = ids.begin(), end = ids.end(); it != end; ++it) {
    if (CActorMP1* actor = TCastToPtr< CActorMP1 >(logic.ObjectById(*it))) {
      actor->AddPreventRenderRequest();
    }
  }
}

void CAnimatedCameraMP1::SetCinematicActorIds(CStateManager& mgr, const TIds& ids) {
  if (mState != kS_Inactive) {
    TIds before;
    Sort(before, mCinematicActorIds);
    TIds now;
    Sort(now, ids);
    TIds gone;
    gone.reserve(before.size() > now.size() ? before.size() : now.size());
    rstl::set_difference(before.begin(), before.end(), now.begin(), now.end(), rstl::back_inserter(gone));
    StopCinematicActors(mgr, gone);
    TIds added;
    gone.reserve(before.size() > now.size() ? before.size() : now.size()); // the game's mistake
    rstl::set_difference(now.begin(), now.end(), before.begin(), before.end(), rstl::back_inserter(added));
    StartCinematicActors(mgr, added);
  }
  Assign(mCinematicActorIds, ids);
}

void CAnimatedCameraMP1::StopCinematicActors(CStateManager& mgr, TIds& ids) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TIds::const_iterator it = ids.begin(), end = ids.end(); it != end; ++it) {
    if (CScriptPlayerActorMP1* actor = TCastToPtr< CScriptPlayerActorMP1 >(logic.ObjectById(*it))) {
      actor->SetInAnimatedCinematic(false);
      actor->AcceptScriptMsg(kSM_Deactivate, GetUniqueId(), mgr);
    } else if (CActorMP1* object = TCastToPtr< CActorMP1 >(logic.ObjectById(*it))) {
      object->AcceptScriptMsg(kSM_Deactivate, GetUniqueId(), mgr);
    }
  }
}

void CAnimatedCameraMP1::StartCinematicActors(CStateManager& mgr, TIds& ids) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  for (TIds::const_iterator it = ids.begin(), end = ids.end(); it != end; ++it) {
    if (CScriptPlayerActorMP1* actor = TCastToPtr< CScriptPlayerActorMP1 >(logic.ObjectById(*it))) {
      actor->SetInAnimatedCinematic(true);
      actor->QueueSettingCinematicRoot();
      actor->SetSetsTransformDirectly(true);
      actor->AcceptScriptMsg(kSM_Activate, GetUniqueId(), mgr);
      mStartedActorId = *it;
    } else if (CScriptActorMP1* object = TCastToPtr< CScriptActorMP1 >(logic.ObjectById(*it))) {
      object->ApplyCinematicRoot();
      object->SetSetsTransformDirectly(true);
      object->AcceptScriptMsg(kSM_Activate, GetUniqueId(), mgr);
    }
  }
}

void CAnimatedCameraMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CGameCameraMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate:
    if (mCinematicCameraId == kInvalidUniqueId) {
      Activate(mgr);
    }
    break;
  case kSM_Deactivate:
    CleanUp(mgr);
    break;
  case kSM_Registered:
    SetupCharacter(mgr);
    ConnectScriptEventSignals(mgr);
    break;
  case kSM_Deleted:
    mActivatedSlot.reset();
    break;
  case kSM_InitializedInArea:
    mAreaInitialized = true;
    ConnectToCinematicCamera(mgr);
    break;
  default:
    break;
  }
}

void CAnimatedCameraMP1::SetupCharacter(CStateManager& mgr) {
  const CObjectId& character = mData.x8_->x8_;
  if (character == CObjectId::Invalid()) {
    return;
  }
  const TLockedToken< CCharInfo > info(
      gpResourceStore->GetObj(CObjectTag('CHPR', character, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), nullptr)));
  CCharConstruct construct(info, GetOwnerGOC()->GetEntityUniqueId().GetRaw());
  construct.mSubChar = 0;
  construct.mStateManagerType = mgr.GetType();
  construct.mScene = NGOCUtils::get_render_scene(mgr, *GetOwnerGOC(), NRenderGOC::kRTS_World);
  construct.mStoreId = gpResourceStore->GetStoreId();
  construct.mObjectInfo = mObjectInfo;
  mCharacter = construct.NewRC(rstl::optional_object< CObjectId >());
  mWorldRootNode = mCharacter->GetNodeId(rstl::string_l("world_root"), NAnim::EAttrSpace(3));
  mRootNode = mCharacter->GetNodeId(rstl::string_l("root"), NAnim::EAttrSpace(3));
  mFovValue = mCharacter->GetRealId(rstl::string_l("rsFOV"));
}

void CAnimatedCameraMP1::ConnectScriptEventSignals(CStateManager& mgr) {
  if (mCharacter && mCharacter->HasScriptEvents()) {
    mCharacter->ConnectScriptSignal(&CAnimatedCameraMP1::OnScriptEvent, this);
    if (SSharedNotifyData* shared = mCharacter->UseSharedNotifyData()) {
      shared->mStateManager = &mgr;
    }
  }
}

void CAnimatedCameraMP1::Activate(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mPlayerEye = logic.GetPlayer()->GetEyePosition();
  if (GetDoMoveOut()) {
    mState = kS_MoveOut;
    // What is left over of whole steps comes first.
    const int steps = int(GetMoveOutDuration() / CGameArchitectureSupport::GetSimulationTimeStep());
    const float duration = GetMoveOutDuration();
    const float whole = CGameArchitectureSupport::GetSimulationTimeStep() * float(steps);
    mStateTime = close_enough(duration, whole)
                     ? 0.f
                     : (duration - whole) - CGameArchitectureSupport::GetSimulationTimeStep();
    mFrame = 0;
  } else {
    mState = kS_Animating;
  }
  PlayAnimation();
  logic.GetCameraManager()->AddAnimatedCamera(GetUniqueId(), mgr);
  PreventRenderOfObjects(mgr, mPreventRenderIds);
  StartCinematicActors(mgr, mCinematicActorIds);
  Think(0.f, mgr);
}

void CAnimatedCameraMP1::WasDeactivated(CStateManager& mgr) { CleanUp(mgr); }

void CAnimatedCameraMP1::CleanUp(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  logic.GetCameraManager()->RemoveAnimatedCamera(GetUniqueId(), mgr);
  logic.GetPlayer()->MorphBall()->SetMorphBallType(mgr);
  mState = kS_Inactive;
  AllowRenderOfObjects(mgr, mPreventRenderIds);
  StopCinematicActors(mgr, mCinematicActorIds);
}

float CAnimatedCameraMP1::ScaleTime(float time, const TSegments& segments) const {
  float scaled = 0.f;
  for (TSegments::const_iterator it = segments.begin(); it != segments.end(); ++it) {
    if (it->mStart < time && it->mEnd > it->mStart) {
      const float elapsed = (time - it->mEnd >= 0.f ? it->mEnd : time) - it->mStart;
      const float t = elapsed / (it->mEnd - it->mStart);
      const float scale = it->mStartScale + t * (it->mEndScale - it->mStartScale);
      scaled = scaled + elapsed * it->mStartScale + elapsed * (scale - it->mStartScale) * 0.5f;
    }
  }
  return scaled;
}

bool CAnimatedCameraMP1::AdvanceAnimation(float dt, CTransform4f& xf, float& fov) {
  xf = GetTransform();
  fov = GetFov();
  if (!mCharacter || !mCharacter->AdvanceAnim(dt, nullptr)) {
    return false;
  }
  if (const CCoordsNoScale* movement = static_cast< const CChar* >(mCharacter.get())->GetAdvanceMovement()) {
    mObjectInfo->mTransform =
        mObjectInfo->mTransform * movement->GetRotation().BuildTransform4f(movement->GetTranslation());
    mObjectInfo->mTransform.Orthonormalize();
    xf = mObjectInfo->mTransform;
  }
  mCharacter->BuildPose();
  float value = 0.f;
  if (mCharacter->GetReal32Value(mFovValue, value) && value > 1.f) {
    fov = value;
  }
  return true;
}

void CAnimatedCameraMP1::CalculateBeginningSplineTimeScaleParameters(const CMotionSpline& spline, float duration,
                                                                     float distance, TSegments& segments) {
  segments.clear();
  if (close_enough(duration, 0.f)) {
    segments.reserve(1);
    segments.push_back(SLinearScalingSegment(0.f, duration, 1.f, 1.f));
    return;
  }
  const CVector3f end = spline.GetInterpolatedSplinePointByTime(duration);
  const CVector3f before =
      spline.GetInterpolatedSplinePointByTime(duration - CGameArchitectureSupport::GetSimulationTimeStep());
  const float moved = (end - before).Magnitude();
  if (moved > distance) {
    segments.reserve(1);
    const float scale = moved > 0.f ? distance / moved : 0.f;
    segments.push_back(SLinearScalingSegment(0.f, duration, 1.f - scale + 1.f, scale));
    return;
  }
  const float scale = moved > 0.f ? distance / moved : 0.f;
  if (scale < 1.9f) {
    segments.reserve(1);
    segments.push_back(SLinearScalingSegment(0.f, duration, 2.f - scale, scale));
    return;
  }
  if (duration > 0.f) {
    const float half = duration * 0.5f;
    const float middle = (1.f - scale * 0.25f - scale * 0.25f) * duration / half;
    if (middle >= 0.25f) {
      segments.reserve(2);
      segments.push_back(SLinearScalingSegment(0.f, half, scale, middle));
      segments.push_back(SLinearScalingSegment(half, duration, middle, scale));
      return;
    }
  }
  segments.reserve(4);
  float value1;
  float time1;
  SolveFourSegmentValue1Time1(scale, 0.25f, duration, value1, time1);
  const float half = duration * 0.5f;
  segments.push_back(SLinearScalingSegment(0.f, time1, scale, value1));
  segments.push_back(SLinearScalingSegment(time1, half, value1, 0.25f));
  segments.push_back(SLinearScalingSegment(half, duration - time1, 0.25f, value1));
  segments.push_back(SLinearScalingSegment(duration - time1, duration, value1, scale));
}

void CAnimatedCameraMP1::SetPlayerActorAlpha(CStateManagerGameLogicMP1& logic) {
  if (mCinematicActorIds.size() == 0) {
    return;
  }
  const float alpha = GetMoveOutofIntoAlpha();
  for (TIds::const_iterator it = mCinematicActorIds.begin(), end = mCinematicActorIds.end(); it != end; ++it) {
    if (CScriptPlayerActorMP1* actor = TCastToPtr< CScriptPlayerActorMP1 >(logic.ObjectById(*it))) {
      actor->SetFadeAlpha(alpha);
    } else {
      CScriptActorMP1* const object = TCastToPtr< CScriptActorMP1 >(logic.ObjectById(*it));
      if (object != nullptr && object->IsPlayerActor()) {
        object->SetModelFlags(CModelFlagsMPT::AlphaBlended(alpha));
      }
    }
  }
}

void CAnimatedCameraMP1::CalculateEndingSplineTimeScaleParameters(const CMotionSpline& spline, float duration,
                                                                  float distance, TSegments& segments) {
  segments.clear();
  if (close_enough(duration, 0.f)) { // and the game goes on, unlike the other one
    segments.reserve(1);
    segments.push_back(SLinearScalingSegment(0.f, duration, 1.f, 1.f));
  }
  const CVector3f start = spline.GetInterpolatedSplinePointByTime(0.f);
  const CVector3f after = spline.GetInterpolatedSplinePointByTime(CGameArchitectureSupport::GetSimulationTimeStep());
  const float moved = (after - start).Magnitude();
  if (moved > distance) {
    segments.reserve(1);
    const float scale = moved > 0.f ? distance / moved : 0.f;
    segments.push_back(SLinearScalingSegment(0.f, duration, scale, 1.f - scale + 1.f));
    return;
  }
  const float scale = moved > 0.f ? distance / moved : 0.f;
  if (scale < 1.9f) {
    segments.reserve(1);
    segments.push_back(SLinearScalingSegment(0.f, duration, scale, 1.f - scale + 1.f));
    return;
  }
  if (duration > 0.f) {
    const float half = duration * 0.5f;
    const float middle = (1.f - scale * 0.25f - scale * 0.25f) * duration / half;
    if (middle >= 0.25f) {
      segments.reserve(2);
      segments.push_back(SLinearScalingSegment(0.f, half, scale, middle));
      segments.push_back(SLinearScalingSegment(half, duration, middle, scale));
      return;
    }
  }
  segments.reserve(4);
  float value1;
  float time1;
  SolveFourSegmentValue1Time1(scale, 0.25f, duration, value1, time1);
  const float half = duration * 0.5f;
  segments.push_back(SLinearScalingSegment(0.f, time1, scale, value1));
  segments.push_back(SLinearScalingSegment(time1, half, value1, 0.25f));
  segments.push_back(SLinearScalingSegment(half, duration - time1, 0.25f, value1));
  segments.push_back(SLinearScalingSegment(duration - time1, duration, value1, scale));
}

void CAnimatedCameraMP1::PlayAnimation() {
  if (!mCharacter) {
    return;
  }
  const rstl::optional_object< int > anim =
      mCharacter->GetInfo()->GetAnimIdByNameHash(CStringHashedCase(mData.x8_->x18_).GetHash());
  if (!anim.valid()) {
    return;
  }
  mObjectInfo->mTransform = mData.x8_->x31_ ? mPlayTransform : GetOwnerGOC()->EntityGOC()->GetTransform();
  mCharacter->Reset();
  mCharacter->SetActiveAnchor(mWorldRootNode);
  CAnimPlaybackParms parms(uint(*anim), mData.x8_->x32_);
  parms.SetSnap(true);
  mCharacter->PlayAnimation(parms);
  SaveTotalDuration();
  mCharacter->BuildPose();
  mObjectInfo->mTransform = mCharacter->GetTransform(mRootNode);
  mObjectInfo->mTransform.Orthonormalize();
  mCharacter->SetActiveAnchor(mRootNode);
  SetTransform(mObjectInfo->mTransform);
  mPreviousTransform = mObjectInfo->mTransform;
  float fov = 0.f;
  if (mCharacter->GetReal32Value(mFovValue, fov) && fov > 1.f) {
    SetFov(fov);
  }
}

float CAnimatedCameraMP1::GetMoveOutofIntoAlpha() const {
  const float start = GetNearClipDistance() + mData.x20_;
  const float end = start + mData.x24_;
  const float distance = (GetTranslation() - mPlayerEye).Magnitude();
  if (distance >= start && distance <= end && !(__builtin_fabsf(start - end) < 0.00001f)) {
    return (distance - start) / (end - start);
  }
  return distance > end ? 1.f : 0.f;
}

void CAnimatedCameraMP1::OnActivatedSignal(CStateManager& mgr) {
  if (GetActive()) {
    Activate(mgr);
  }
}

// Of the four stretches the first goes from scale to 1 and the second from there to value2, and back again.
void CAnimatedCameraMP1::SolveFourSegmentValue1Time1(float scale, float value2, float duration, float& value1,
                                                     float& time1) const {
  time1 = (0.5f - value2 * 0.5f) * duration / ((scale - value2) * 0.5f) * 0.5f;
  value1 = 1.f;
}

void CAnimatedCameraMP1::OnScriptEvent(void* data, const CAnimScriptNotify& notify) {
  if (notify.GetType() != 0) {
    return;
  }
  CStateManager& mgr = *notify.GetStateManager();
  const CAnimatedCameraMP1& camera = *static_cast< const CAnimatedCameraMP1* >(data);
  const TUniqueId id =
      camera.GetOwnerGOC()->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xcb3b5bea));
  if (id != kInvalidUniqueId) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id)) {
      static_cast< CAnimatedCameraMP1GOC* >(component)->SendAnimationScriptEvent(mgr, notify.GetValue());
    }
  }
}
