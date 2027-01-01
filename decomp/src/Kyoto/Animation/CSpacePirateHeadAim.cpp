#include "Kyoto/Animation/CSpacePirateHeadAim.hpp"

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CAnimMath.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CTimeMath.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "libm.h"

namespace {
enum ENode {
  kN_Spine,
  kN_Neck,
  kN_HeadTracking,
  kN_Head,
  kN_Jaw,
  kN_JawEnd,
  kN_Jaw1,
  kN_HeadEnd,
  kN_RightEye,
  kN_LeftEye,
  kN_Max
};
}

static const CStringHashedCase skNodes[kN_Max] = {
    string_hashed_case_l("spine_04_bind"), string_hashed_case_l("neck_bind"), string_hashed_case_l("head_tracking_bind"),
    string_hashed_case_l("Head_1"),        string_hashed_case_l("jaw_bind"),  string_hashed_case_l("jaw_end"),
    string_hashed_case_l("Jaw_1"),         string_hashed_case_l("Head_end"),  string_hashed_case_l("REye_LCTR"),
    string_hashed_case_l("LEye_LCTR"),
};

// Made when they are first needed, as in the game.
static inline CQuaternion MakeQuaternion(float w, float x, float y, float z) { return CQuaternion(w, x, y, z); }

static inline CQuaternion GetConjugate(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.GetVector());
}

const CStringHashedCase CSpacePirateHeadAim::skStaticName = string_hashed_case_l("SpacePirateHeadAim");

// The angle between two directions in degrees.
static inline float GetAngle(const CVector3f& a, const CVector3f& b) {
  return float(acos(CVector3f::Dot(a, b))) * 57.295776f;
}

CSpacePirateHeadAim::SAimNode::SAimNode()
: mBone(-1)
, mAxis(CVector3f::skForwardVector)
, mOffset(CQuaternion::sNoRotation)
, mPrevTarget(CVector3f::skForwardVector)
, mMaxAngle(0.f)
, mLimitAngle(0.f)
, mSpeed(0.f)
, x3c_(0.f) {}

bool CSpacePirateHeadAim::SAimNode::Init(int bone, const CVector3f& axis, const CQuaternion& offset) {
  mBone = bone;
  mAxis = axis;
  mOffset = offset;
  return true;
}

bool CSpacePirateHeadAim::SAimNode::InitLimits(float maxAngle, float maxAngleLost, float limitAngle, float speed,
                                               float p5) {
  if (maxAngle > 160.f || p5 > 1.f) {
    return false;
  }
  mMaxAngle = maxAngle;
  mMaxAngleLost = maxAngleLost;
  mLimitAngle = limitAngle;
  mSpeed = speed;
  x3c_ = p5;
  return true;
}

// The root of the skeleton; SSkelInfo has it for the others.
static inline bool AddRoot(NRagdoll::SSkelInfo& skeleton, const CChar& chr, const CStringHashedCase* name) {
  skeleton.mNodes[0].mName = name;
  skeleton.mNodes[0].mIndex = 0;
  skeleton.mNodes[0].mHash = name->GetHash();
  NRagdoll::SNodeInfo& node = skeleton.mNodes[0];
  int found = 0;
  found += (node.x44_ = chr.GetNodeIdByHash(node.mHash, NAnim::EAttrSpace(0))) != -1;
  found += (node.mRelNode = chr.GetNodeIdByHash(node.mHash, NAnim::EAttrSpace(2))) != -1;
  found += (node.mAbsNode = chr.GetNodeIdByHash(node.mHash, NAnim::EAttrSpace(3))) != -1;
  return found != 0;
}

// SBoneNode::InitRelPrime without the call.
static inline bool InitRelPrime(NRagdoll::SBoneNode& bone, const CChar& chr) {
  const NRagdoll::SNodeInfo* const parent = bone.mInfo->mParent;
  if (bone.mInfo->mRelNode == -1 && parent != nullptr && parent->mRelNode != -1) {
    const CCoords* const parentRel = chr.GetPose().GetCoordsPtr(parent->mRelNode);
    const CTransform4f* const parentAbs = chr.GetPose().GetTransformPtr(parent->mAbsNode);
    const CTransform4f* const abs = chr.GetPose().GetTransformPtr(bone.mInfo->mAbsNode);
    NRagdoll::SBoneNode::SolveRelativeExt(*parentAbs, *abs, bone.mRelPrime, parentRel->mScale);
    return true;
  }
  return false;
}

CSpacePirateHeadAim::CSpacePirateHeadAim()
: CCharSolver(skStaticName)
, mAimAtCamera(true)
, mAimLocation(CVector3f::skZeroVector)
, mSkeleton(kN_Max)
, mBones()
, mNeck()
, mHead()
, mFadeTime(14.f)
, mFadeLeft(0.f)
, xf0_(1.f)
, mStarting(false)
, mStopping(false)
, mLost(false)
, mFirst(false)
, mPrevRotations{CQuaternion::sNoRotation, CQuaternion::sNoRotation, CQuaternion::sNoRotation} {
  SetIsEnabled(false);
}

CSpacePirateHeadAim::~CSpacePirateHeadAim() {}

bool CSpacePirateHeadAim::Init(const CChar* chr) {
  if (chr == nullptr) {
    return false;
  }
  if (!AddRoot(mSkeleton, *chr, &skNodes[kN_Spine]) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_Neck], kN_Neck, kN_Spine) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_HeadTracking], kN_HeadTracking, kN_Neck) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_Head], kN_Head, kN_HeadTracking) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_Jaw], kN_Jaw, kN_Head) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_JawEnd], kN_JawEnd, kN_Jaw) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_Jaw1], kN_Jaw1, kN_Jaw) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_HeadEnd], kN_HeadEnd, kN_Head) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_RightEye], kN_RightEye, kN_Head) ||
      !mSkeleton.InternalAddNode(*chr, &skNodes[kN_LeftEye], kN_LeftEye, kN_Head)) {
    return false;
  }
  mSkeleton.InitNodes(*chr, mBones);

  static const CQuaternion skNeckPrime = MakeQuaternion(0.8222648f, 0.f, 0.f, -0.5691051f);
  static const CQuaternion skHeadTrackingPrime = MakeQuaternion(0.67560333f, 0.20871069f, 0.67560333f, -0.20871069f);
  static const CQuaternion skHeadPrime = MakeQuaternion(0.70710677f, 0.f, -0.70710677f, 0.f);
  static const CQuaternion skNeckOffset = MakeQuaternion(0.98927605f, 0.f, 4.6235216e-09f, -0.14605713f);
  mBones[kN_Neck].mRelPrime.mRotation = skNeckPrime;
  mBones[kN_HeadTracking].mRelPrime.mRotation = skHeadTrackingPrime;
  mBones[kN_Head].mRelPrime.mRotation = skHeadPrime;

  mNeck.Init(kN_Neck, CVector3f::skLeftVector, skNeckOffset);
  mNeck.InitLimits(129.f, 118.f, 63.f, 20.f, 1.f);
  mHead.Init(kN_Head, CVector3f::skLeftVector, CQuaternion::sNoRotation);
  mHead.InitLimits(134.f, 100.f, 22.f, 10.f, 0.f);

  // Those behind the jaw and the head have no place of their own in the animations.
  for (int i = kN_JawEnd; i <= kN_LeftEye; ++i) {
    if (!InitRelPrime(mBones[i], *chr)) {
      return false;
    }
  }
  if (CCharDebugData* const debug = const_cast< CChar* >(chr)->ActorInfo()->DebugData()) {
    debug->x9_ = true;
  }
  return true;
}

CSpacePirateHeadAim::EFadeMode CSpacePirateHeadAim::DetermineFadeMode() {
  return mLost || mStopping ? kFM_Out : IsEnabled() ? kFM_In : kFM_Off;
}

inline void CSpacePirateHeadAim::SetFadeMode(EFadeMode mode) {
  if (mode != mFadeMode) {
    if (mFadeMode == kFM_Off) {
      mFadeLeft = mFadeTime;
      mFirst = true;
    } else {
      mFadeLeft = mFadeTime - mFadeLeft;
    }
    mFadeMode = mode;
  }
}

void CSpacePirateHeadAim::UpdateFadeMode() { SetFadeMode(DetermineFadeMode()); }

bool CSpacePirateHeadAim::Start() {
  CCharSolver::Start();
  mStarting = true;
  mStopping = false;
  UpdateFadeMode();
  return true;
}

bool CSpacePirateHeadAim::Stop(bool now) {
  if (IsEnabled()) {
    mStarting = false;
    mStopping = true;
    if (mFadeMode != kFM_Out) {
      mFadeLeft = mFadeTime;
      mFadeMode = kFM_Out;
    }
    if (now) {
      mFadeMode = kFM_Off;
      mFadeLeft = 0.f;
      SetIsEnabled(false);
    }
  }
  return true;
}

void CSpacePirateHeadAim::Enable(bool enable) {
  if (IsEnabled() != enable) {
    if (!IsEnabled()) {
      mFirst = true;
    }
    SetIsEnabled(enable);
  }
}

inline void CSpacePirateHeadAim::StorePrevious() {
  mNeck.InitPrevTarget(*this);
  mHead.InitPrevTarget(*this);
  const NRagdoll::SBoneNode* const bones = mBones.data();
  mPrevRotations[0] = bones[kN_Neck].mRel.mRotation;
  mPrevRotations[1] = bones[kN_HeadTracking].mRel.mRotation;
  mPrevRotations[2] = bones[kN_Head].mRel.mRotation;
}

bool CSpacePirateHeadAim::Update(CChar& chr, float dt) {
  if (!IsEnabled()) {
    return false;
  }
  if (mAimAtCamera) {
    const CVector3f camera = CParticleGen::GetCameraTransformById(1).GetTranslation();
    mAimLocation = chr.GetModelToWorld().GetInverse() * camera;
  }
  for (int i = 0; i < mBones.size(); ++i) {
    mBones[i].LoadAbsRel(chr);
  }
  if (mFirst) {
    mFirst = false;
    StorePrevious();
  }
  if (!ProcessLooking(chr, dt)) {
    mLost = true;
    NRagdoll::SBoneNode* const bones = mBones.data();
    bones[kN_Neck].mRel.mRotation = mPrevRotations[0];
    bones[kN_HeadTracking].mRel.mRotation = mPrevRotations[1];
    bones[kN_Head].mRel.mRotation = mPrevRotations[2];
  }
  if (mFadeLeft > 0.f) {
    mFadeLeft = CTimeMath::Round(mFadeLeft - dt);
    if (mFadeLeft <= 0.f) {
      mStarting = false;
      if (mStopping) {
        mFadeMode = kFM_Off;
        mStopping = false;
        SetIsEnabled(false);
        return false;
      }
    }
  }
  UpdateFadeMode();
  ProcessBlends(chr);
  StorePrevious();
  ProcessDeps(chr);
  return true;
}

bool CSpacePirateHeadAim::SAimNode::InitPrevTarget(const CSpacePirateHeadAim& aim) {
  const NRagdoll::SBoneNode& bone = aim.mBones[mBone];
  const CQuaternion turned = CQuaternion::Multiply(
      CQuaternion::Multiply(GetConjugate(bone.mRelPrime.mRotation), bone.mRel.mRotation), mOffset);
  mPrevTarget = mOffset.TransformInv(turned.Transform(mAxis));
  return true;
}

bool CSpacePirateHeadAim::ProcessLooking(CChar& chr, float dt) {
  if (!mNeck.Process(*this, chr, dt)) {
    return false;
  }
  NRagdoll::SBoneNode& tracking = mBones[kN_HeadTracking];
  tracking.mRel.mRotation = tracking.mRelPrime.mRotation;
  tracking.SolveAbsTransformFromRel();
  if (!mHead.Process(*this, chr, dt)) {
    return false;
  }
  mLost = false;
  return true;
}

bool CSpacePirateHeadAim::ProcessBlends(CChar& chr) {
  const float left = mFadeLeft / mFadeTime;
  const float t = CMath::Clamp(0.f, mFadeMode == kFM_Out ? left : 1.f - left, 1.f);
  if (t != 1.f) {
    NRagdoll::SBoneNode* const bones = mBones.data();
    bones[kN_Neck].SlerpRel(chr, t);
    bones[kN_HeadTracking].SlerpRel(chr, t);
    bones[kN_Head].SlerpRel(chr, t);
  }
  return true;
}

bool CSpacePirateHeadAim::ProcessDeps(CChar& chr) {
  for (int i = kN_Neck; i <= kN_Head; ++i) {
    NRagdoll::SBoneNode& bone = mBones[i];
    bone.SolveAbsTransformFromRel();
    bone.Commit(chr);
    bone.CommitAbs(chr);
  }
  for (int i = kN_Jaw; i < mBones.size(); ++i) {
    NRagdoll::SBoneNode& bone = mBones[i];
    bone.SolveAbsTransformFromRel();
    bone.CommitAbs(chr);
  }
  return true;
}

bool CSpacePirateHeadAim::Process(CChar& chr) { return Update(chr, 1.f); }

bool CSpacePirateHeadAim::SAimNode::Process(CSpacePirateHeadAim& aim, CChar&, float dt) {
  NRagdoll::SBoneNode& bone = aim.mBones[mBone];
  bone.mRel.mRotation = bone.mRelPrime.mRotation;
  bone.SolveAbsTransformFromRel();
  const CTransform4f abs = bone.mAbs;
  const CVector3f local = abs.GetInverse() * aim.mAimLocation;
  const CVector3f& scale = bone.mRel.mScale;
  CVector3f target(local.GetX() * scale.GetX(), local.GetY() * scale.GetY(), local.GetZ() * scale.GetZ());
  if (!target.IsNormalizable()) {
    target = mAxis;
  }
  const CVector3f direction = mOffset.TransformInv(target).AsNormalized();
  const float angle = GetAngle(mAxis, direction);
  if (angle > (aim.mLost ? mMaxAngleLost : mMaxAngle)) {
    return false;
  }
  CVector3f aimed = direction;
  if (angle > mLimitAngle) {
    aimed = CVector3f::Lerp(mAxis, direction, mLimitAngle / angle);
    aimed.Normalize();
  }
  const float change = GetAngle(mPrevTarget, aimed);
  const float step = mSpeed * dt;
  if (change > step) {
    aimed = CVector3f::Lerp(mPrevTarget, aimed, step / change);
    aimed.Normalize();
  }
  CQuaternion turn;
  if (!CAnimMath::ShortestArc_SafePreNorm(turn, mAxis, aimed)) {
    turn = CQuaternion::sNoRotation;
  }
  const CQuaternion rotation = 
      CQuaternion::Multiply(CQuaternion::Multiply(mOffset, turn), GetConjugate(mOffset)).BuildNormalized();
  bone.mRel.mRotation = CQuaternion::Multiply(bone.mRelPrime.mRotation, rotation).BuildNormalized();
  bone.SolveAbsTransformFromRel();
  return true;
}

void CSpacePirateHeadAim::SetAimLocationLocal(const CVector3f& location) {
  mAimLocation = location;
  mAimAtCamera = false;
}

void CSpacePirateHeadAim::SetAimLocationWorld(const CChar& chr, const CVector3f& location) {
  mAimLocation = chr.GetModelToWorld().GetInverse() * location;
  mAimAtCamera = false;
}

rstl::intrusive_ptr< CCharSolver > CSpacePirateHeadAim::Create(const CChar* chr) {
  void* const memory = CMemoryPooled::AllocPooled(sizeof(CSpacePirateHeadAim), true, IAllocator::ECategory(10), nullptr);
  rstl::intrusive_ptr< CCharSolver > solver(new (memory) CSpacePirateHeadAim());
  if (!static_cast< CSpacePirateHeadAim* >(solver.get())->Init(chr)) {
    return rstl::intrusive_ptr< CCharSolver >();
  }
  return solver;
}
